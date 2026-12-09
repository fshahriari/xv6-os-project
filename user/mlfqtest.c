#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

static void
print_proc_queue(int pid, char *label)
{
  struct pinfo buf[64];
  int n = getprocs(buf, 64);
  for (int i = 0; i < n; i++) {
    if (buf[i].pid == pid) {
      printf("%s: pid=%d name=%s queue=%d wait=%d burst=%d conf=%d\n", label,
             buf[i].pid, buf[i].name, buf[i].queue, buf[i].wait_time,
             buf[i].burst_time, buf[i].confidence);
      return;
    }
  }
}

int
main(int argc, char *argv[])
{
  struct pinfo buf[64];
  int n = getprocs(buf, 64);
  for (int i = 0; i < n; i++) {
    if (buf[i].pid == 1 || buf[i].pid == 2) {
      printf("init/sh: pid=%d name=%s queue=%d\n", buf[i].pid, buf[i].name,
             buf[i].queue);
    }
  }

  print_proc_queue(getpid(), "mlfqtest initial");

  int pid = fork();
  if (pid == 0) {
    volatile int x = 0;
    for (int i = 0; i < 200000000; i++)
      x += i;
    exit(0);
  }

  int hog = fork();
  if (hog == 0) {
    volatile int y = 0;
    for (int i = 0; i < 200000000; i++)
      y += i;
    exit(0);
  }

  print_proc_queue(pid, "child start");
  pause(850);
  print_proc_queue(pid, "child after 850 ticks");

  kill(pid);
  kill(hog);
  wait(0);
  wait(0);

  int s1 = fork();
  if (s1 == 0) {
    pause(5);
    volatile int z = 0;
    for (int i = 0; i < 50000000; i++)
      z += i;
    printf("short burst child finished\n");
    exit(0);
  }
  int s2 = fork();
  if (s2 == 0) {
    pause(5);
    volatile int z = 0;
    for (int i = 0; i < 50000000; i++)
      z += i;
    printf("long burst child finished\n");
    exit(0);
  }
  setsjf(s1, 1, 90);
  setsjf(s2, 10, 90);
  wait(0);
  wait(0);

  exit(0);
}
