#include "types.h"
#include "riscv.h"
#include "defs.h"
#include "param.h"
#include "memlayout.h"
#include "spinlock.h"
#include "proc.h"
#include "signal.h"


uint64
sys_signal(void){
   int signum;
   uint64 handler;
   argint(0, &signum);
   argaddr(1, &handler);
   if( signum < 0 || signum >= NSIG ) return -1;
   struct proc *p = myproc();
   p->handlers[signum] = (void *)handler;
   return 0;
}

uint64
sys_skill(void){
   int pid;
   int signum;
   argint(0, &pid);
   argint(1, &signum);
   return skill(pid, signum);
}
uint64
sys_sigreturn(void){
   sigreturn();
   return myproc()->trapframe->a0;
}
