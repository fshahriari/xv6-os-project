#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

int
main(int argc, char *argv[])
{
  struct pinfo buf[64];
  int pid1, pid2, n, i;
  int mypid = getpid();
  int found1 = 0, found2 = 0;

  pid1 = fork();
  if (pid1 == 0) {
    pause(50);
    exit(0);
  }

  pid2 = fork();
  if (pid2 == 0) {
    volatile int x = 0;
    for (int k = 0; k < 5000000; k++)
      x += k;
    (void)x;
    exit(0);
  }

  pause(2);

  n = getprocs(buf, 64);
  printf("getprocs(64) returned %d\n", n);
  for (i = 0; i < n; i++) {
    if (buf[i].pid == pid1 && buf[i].ppid == mypid)
      found1 = 1;
    if (buf[i].pid == pid2 && buf[i].ppid == mypid)
      found2 = 1;
  }
  printf("pid1=%d found=%d, pid2=%d found=%d\n", pid1, found1, pid2, found2);

  n = getprocs(buf, 2);
  printf("getprocs(2) returned %d\n", n);

  n = getprocs(buf, 0);
  printf("getprocs(0) returned %d\n", n);

  n = getprocs((struct pinfo *)0, 10);
  printf("getprocs(NULL) returned %d\n", n);

  wait(0);
  wait(0);
  exit(0);
}
