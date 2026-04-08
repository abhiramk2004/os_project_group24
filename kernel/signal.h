#ifndef _SIGNAL_H_
#define _SIGNAL_H_

#define NSIG     32

// Signal Numbers
#define SIG_DFL  15
#define SIG_IGN  1
#define SIGINT   2
#define SIGILL   4
#define SIGFPE   8
#define SIGKILL  9
#define SIGUSR1  10
#define SIGSTOP  17

typedef void (*sighandler_t)(int);

#endif
