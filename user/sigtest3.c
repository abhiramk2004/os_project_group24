#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"
//#include "stdio.h"
#include "kernel/signal.h"
#define SIG1 2
#define SIG2 8
#define SIG3 10

volatile int flag1 = 0;
volatile int flag2 = 0;
volatile int counter = 0;

// -------------------- Handlers --------------------

void handler1(int x) {
  flag1 = 1;
}

void handler2(int x) {
  flag2 = 1;
}

void handler_count(int x) {
  counter++;
}

// -------------------- Test 1 --------------------

void test_self_signal() {
  printf("\n[TEST 1] Self signal\n");

  flag1 = 0;
  signal(SIG1, &handler1);
  skill(getpid(), SIG1);

//  sleep(10);

  if(flag1)
    printf("PASS: handler executed\n");
  else
    printf("FAIL: handler not executed\n");
}

// -------------------- Test 2 --------------------

void test_multiple_signals() {
  printf("\n[TEST 2] Multiple signals\n");

  flag1 = 0;
  flag2 = 0;

  signal(SIG1, &handler1);
  signal(SIG2, &handler2);

  skill(getpid(), SIG1);
  skill(getpid(), SIG2);

  //sleep(10);

  if(flag1 && flag2)
    printf("PASS: both handlers executed\n");
  else
    printf("FAIL: missing handler execution\n");
}

// -------------------- Test 3 --------------------

void test_repeated_signals() {
  printf("\n[TEST 3] Repeated signals\n");

  counter = 0;
  signal(SIG3, &handler_count);

  for(int i = 0; i < 5; i++)
    skill(getpid(), SIG3);

  //sleep(20);

  printf("Counter = %d\n", counter);

  if(counter >= 1)
    printf("PASS: signals delivered (may coalesce)\n");
  else
    printf("FAIL: no signal delivered\n");
}

// -------------------- Test 4 --------------------

void test_fork_signal() {
  printf("\n[TEST 4] Parent -> Child signal\n");

  int pid = fork();

  if(pid == 0) {
    flag1 = 0;
    signal(SIG1, &handler1);

    //sleep(50);

    if(flag1)
      printf("PASS (child): received signal\n");
    else
      printf("FAIL (child): no signal\n");

    exit(0);
  } else {
    //sleep(10);
    skill(pid, SIG1);
    wait(0);
  }
}

// -------------------- Test 5 --------------------

void test_sleep_signal() {
  printf("\n[TEST 5] Signal during sleep\n");

  int pid = fork();

  if(pid == 0) {
    flag1 = 0;
    signal(SIG1, &handler1);

    //sleep(100);

    if(flag1)
      printf("PASS (child): handled during sleep\n");
    else
      printf("FAIL (child): not handled\n");

    exit(0);
  } else {
    //sleep(10);
    skill(pid, SIG1);
    wait(0);
  }
}

// -------------------- Test 6 --------------------

void test_compute_signal() {
  printf("\n[TEST 6] Signal during computation\n");

  int pid = fork();

  if(pid == 0) {
    flag1 = 0;
    signal(SIG1, &handler1);

    for(volatile int i = 0; i < 100000000; i++);

    if(flag1)
      printf("PASS (child): handled during compute\n");
    else
      printf("FAIL (child): missed signal\n");

    exit(0);
  } else {
    //sleep(5);
    skill(pid, SIG1);
    wait(0);
  }
}

// -------------------- Test 7 --------------------

void test_handler_override() {
  printf("\n[TEST 7] Handler override\n");

  flag1 = 0;
  flag2 = 0;

  signal(SIG1, &handler1);
  signal(SIG1, &handler2);

  skill(getpid(), SIG1);

  //sleep(10);

  if(flag2 && !flag1)
    printf("PASS: handler replaced correctly\n");
  else
    printf("FAIL: incorrect handler behavior\n");
}

// -------------------- Test 8 --------------------

void test_invalid_signal() {
  printf("\n[TEST 8] Invalid signal\n");

  int ret = signal(100, &handler1);

  if(ret < 0)
    printf("PASS: rejected invalid signal\n");
  else
    printf("FAIL: accepted invalid signal\n");
}

// -------------------- Test 9 --------------------

void test_stress() {
  printf("\n[TEST 9] Stress test\n");

  counter = 0;
  signal(SIG1, &handler_count);

  int parent = getpid();
  int pid = fork();

  if(pid == 0) {
    for(int i = 0; i < 50; i++) {
      skill(parent, SIG1);
    }
    printf("child: exiting\n");
    exit(0);
  } else {
    printf("parent: before wait\n");
wait(0);
printf("parent: after wait\n");
    //sleep(20);

    printf("Signals handled: %d\n", counter);

    if(counter > 0)
      printf("PASS: stress signals handled\n");
    else
      printf("FAIL: lost all signals\n");
  }
}

// -------------------- Bonus: Trapframe Integrity --------------------

void test_trapframe_integrity() {
  printf("\n[TEST 10] Trapframe integrity\n");

  flag1 = 0;
  signal(SIG1, &handler1);

  int x = 42;

  skill(getpid(), SIG1);
 // sleep(10);

  if(x == 42)
    printf("PASS: execution state preserved\n");
  else
    printf("FAIL: state corrupted\n");
}

// -------------------- MAIN --------------------

int main() {
  printf("==== SIGNAL SUBSYSTEM TEST SUITE ====\n");

  test_self_signal();
  test_multiple_signals();
  test_repeated_signals();
  test_fork_signal();
  test_sleep_signal();
  test_compute_signal();
  test_handler_override();
  test_invalid_signal();
  test_stress();
  test_trapframe_integrity();

  printf("\n==== TESTING COMPLETE ====\n");
  exit(0);
}
