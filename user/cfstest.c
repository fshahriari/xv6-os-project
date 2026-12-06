#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

int
main(int argc, char *argv[])
{
  int p1[2], p2[2];
  pipe(p1);
  pipe(p2);

  int pid1 = fork();
  if (pid1 == 0) {
    close(p1[0]);
    int start = uptime();
    uint64 cnt = 0;
    while (uptime() - start < 100) {
      cnt++;
    }
    write(p1[1], &cnt, sizeof(cnt));
    close(p1[1]);
    exit(0);
  }

  int pid2 = fork();
  if (pid2 == 0) {
    close(p2[0]);
    int start = uptime();
    uint64 cnt = 0;
    while (uptime() - start < 100) {
      cnt++;
    }
    write(p2[1], &cnt, sizeof(cnt));
    close(p2[1]);
    exit(0);
  }

  setnice(pid1, 0);
  setnice(pid2, 5);

  close(p1[1]);
  close(p2[1]);
  uint64 c1 = 0, c2 = 0;
  read(p1[0], &c1, sizeof(c1));
  read(p2[0], &c2, sizeof(c2));
  close(p1[0]);
  close(p2[0]);

  wait(0);
  wait(0);

  printf("nice=0 (pid %d) count=%lu\n", pid1, c1);
  printf("nice=5 (pid %d) count=%lu\n", pid2, c2);
  if (c2 > 0)
    printf("ratio=%lu\n", c1 / c2);

  exit(0);
}
