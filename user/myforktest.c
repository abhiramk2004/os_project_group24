#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

int
main(void)
{
  int pid;

  printf("=== My Fork Test ===\n");

  pid = fork();

  if(pid < 0){
    printf("Fork failed\n");
    exit(1);
  }

  if(pid == 0){
    printf("Child: PID = %d\n", getpid());
  } else {
    printf("Parent: PID = %d, Child PID = %d\n", getpid(), pid);
    wait(0);
  }

  printf("Process %d exiting\n", getpid());
  exit(0);
}
