#include "types.h"
#include "param.h"
#include "memlayout.h"
#include "riscv.h"
#include "spinlock.h"
#include "proc.h"
#include "defs.h"
#include "signal.h"

extern struct proc proc[NPROC];
int skill(int pid, int signum){
    struct proc *p;
    if( signum < 0 || signum >= NSIG )return -1;
    // searching in process table
    for( p = proc; p < &proc[NPROC]; p++ ){
	//locking
        acquire(&p->lock);
        if( p->pid == pid ){
	    // setting signumth bit of pending_signals
            if( signum == 9 ) p->killed = 1;
            else p->pending_signals |= (1 << signum);
      //  if(p->state == SLEEPING){
	    // if process is sleeping, wake it up to handle signal
          //  p->state = RUNNING;
        //}
	release(&p->lock);
	return 0;
	}
	release(&p->lock);
    }
    return -1;
}
void check_signals(void){
    struct proc *p=myproc();
    //if p is in kernel
    if(p==0 ||(p->killed) || p->pending_signals==0 )return;
    // lower the signum, higher priority
    for(int i=0;i<NSIG;i++){
	if(p->pending_signals&(1<<i)){
	     // direct exit for kill
	     if(i==SIGKILL)kexit(-1);
             // if theres custom handler
	     if(p->handlers[i]!=(void*)SIG_DFL && p->handlers[i]!=(void*)SIG_IGN){
	          setup_handler(i); //they call it hijacking
		  p->pending_signals &= ~(1<<i); // saying its done
		  return;
	     }
	     // assuming default is to kill
	     if(p->handlers[i]==(void*)SIG_DFL){
		  kexit(-1);
             }
	     //saying its done
	     p->pending_signals &= ~(1<<i);
	}
    }
}
void setup_handler(int signum){
    struct proc *p=myproc();
    // saving current state to signal_tf
    memmove(p->signal_tf, p->trapframe, sizeof(struct trapframe));
    // hijacked to go to handler address
    p->trapframe->epc=(uint64)p->handlers[signum];
    //setting the handler params
    p->trapframe->a0=signum;
    //we need a way to get back
}
void sigreturn(void){
   struct proc *p=myproc();
   // restoring the state
   memmove(p->trapframe,p->signal_tf,sizeof(struct trapframe));
}
