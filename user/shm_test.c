#include "kernel/types.h"
#include "user/user.h"

int main() {
  int id = shmget(1234); 
  char *ptr = (char *)shmat(id); 

  if(fork() == 0) {
    // Child writes "IIT"
    ptr[0] = 'I'; ptr[1] = 'I'; ptr[2] = 'T'; ptr[3] = '\0';
    printf("Child wrote: %s\n", ptr);
    exit(0);
  } else {
    wait(0);
    // Parent reads
    printf("Parent reads: %s\n", ptr);
    exit(0);
  }
}
