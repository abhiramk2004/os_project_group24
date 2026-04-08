#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"
#include "kernel/signal.h"
#include "kernel/spinlock.h"
void
handle_sigusr1(int sig)
{
  printf("\n[HANDLER] Caught signal %d! Hijack successful.\n", sig);
  sigreturn(); 
}

int
main(int argc, char *argv[])
{
  int parent_pid = getpid();
  
  printf("Signal Test Started (PID: %d)\n", parent_pid);
  int retv;
  void (*ptr)(int) = &handle_sigusr1;
  if((retv=signal(SIGUSR1, ptr)) < 0){
    printf("Signal registration failed!\n");
    exit(1);
  }
  int pid = fork();
  if(pid < 0) exit(1);

  if(pid == 0){
    // CHILD PROCESS
    printf("[CHILD] Sending SIGUSR1 (10) to parent (PID %d)...\n", parent_pid);
    skill(parent_pid, SIGUSR1); 
    exit(0);
  } else {
    // PARENT PROCESS
    printf("[PARENT] Waiting for signal hijacking...\n");
    unsigned int counter = 0;
    while(counter < 50000000) {
      if(counter % 10000000 == 0) {
        printf("Parent working... (Iteration %d)\n", counter / 10000000);
       }
      counter++;
    }
    wait(0); 
  }

  printf("Test finished naturally.\n");
  exit(0);
}
