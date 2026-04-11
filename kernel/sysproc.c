#include "types.h"
#include "riscv.h"
#include "defs.h"
#include "param.h"
#include "memlayout.h"
#include "spinlock.h"
#include "proc.h"
#include "vm.h"

//ADDED THIS
struct shm_slot {
  uint64 pa;
  int key;
  int ref_count;
};

struct shm_slot shm_table[8] = {0};
//OVER

uint64
sys_exit(void)
{
  int n;
  argint(0, &n);
  kexit(n);
  return 0;  // not reached
}

uint64
sys_getpid(void)
{
  return myproc()->pid;
}

uint64
sys_fork(void)
{
  return kfork();
}

uint64
sys_wait(void)
{
  uint64 p;
  argaddr(0, &p);
  return kwait(p);
}

uint64
sys_sbrk(void)
{
  uint64 addr;
  int t;
  int n;

  argint(0, &n);
  argint(1, &t);
  addr = myproc()->sz;

  if(t == SBRK_EAGER || n < 0) {
    if(growproc(n) < 0) {
      return -1;
    }
  } else {
    // Lazily allocate memory for this process: increase its memory
    // size but don't allocate memory. If the processes uses the
    // memory, vmfault() will allocate it.
    if(addr + n < addr)
      return -1;
    if(addr + n > TRAPFRAME)
      return -1;
    myproc()->sz += n;
  }
  return addr;
}

uint64
sys_pause(void)
{
  int n;
  uint ticks0;

  argint(0, &n);
  if(n < 0)
    n = 0;
  acquire(&tickslock);
  ticks0 = ticks;
  while(ticks - ticks0 < n){
    if(killed(myproc())){
      release(&tickslock);
      return -1;
    }
    sleep(&ticks, &tickslock);
  }
  release(&tickslock);
  return 0;
}
uint64
sys_kill(void)
{
  int pid;

  argint(0, &pid);
  return kkill(pid);
}

// return how many clock tick interrupts have occurred
// since start.
uint64
sys_uptime(void)
{
  uint xticks;

  acquire(&tickslock);
  xticks = ticks;
  release(&tickslock);
  return xticks;
}
//ADDED THIS
// 1. shmget: Find or create the shared memory slot
uint64
sys_shmget(void)
{
  int key;
  argint(0, &key); // Get key from user

  for(int i = 0; i < 8; i++) {
    if(shm_table[i].key == key) return i; // Found it, return the index
    if(shm_table[i].key == 0) {           // Not found, create it
      shm_table[i].key = key;
      uint64 mem = (uint64)kalloc(); // Allocate 4096 bytes of RAM
      if(mem==0) return -1;
      shm_table[i].pa = mem;
      memset((void*)shm_table[i].pa, 0, 4096);
      shm_table[i].ref_count = 0;
      return i;
    }
  }
  return -1;
}

// 2. shmat: Attach the shared RAM to the process address space
uint64
sys_shmat(void)
{
  int id;
  argint(0, &id); // Get the index from shmget
  
  struct proc *p = myproc();
  uint64 va = PGROUNDUP(p->sz); // Put it at the current end of process memory
  uint64 pa = shm_table[id].pa;

  // MODIFICATION: Using the public mappages to link VA to PA
  if(mappages(p->pagetable, va, 4096, pa, PTE_W|PTE_U|PTE_R) < 0)
    return -1;

  shm_table[id].ref_count++;
  p->sz += 4096; // Increase process size to include the new page
  return va;     // Return the virtual address (pointer) to the user
}

// 3. Simple stubs for the remaining required calls
uint64 sys_shmdt(void) { return 0; }
uint64 sys_shmctl(void) { return 0; }
