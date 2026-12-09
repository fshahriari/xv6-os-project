#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

static char *
state_str(int s)
{
  switch (s) {
  case 1: return "USED";
  case 2: return "SLEEPING";
  case 3: return "RUNNABLE";
  case 4: return "RUNNING";
  case 5: return "ZOMBIE";
  default: return "UNKNOWN";
  }
}

int
main(int argc, char *argv[])
{
  struct pinfo buf[64];
  int n, i;

  n = getprocs(buf, 64);
  if (n < 0) {
    printf("ps: getprocs failed\n");
    exit(1);
  }

  printf("PID\tPPID\tSTATE\t\tSIZE\tNAME\tQUEUE\tWAIT\tBURST\tCONF\n");
  for (i = 0; i < n; i++) {
    printf("%d\t%d\t%s\t%lu\t%s\t%d\t%d\t%d\t%d\n",
      buf[i].pid,
      buf[i].ppid,
      state_str(buf[i].state),
      buf[i].sz,
      buf[i].name,
      buf[i].queue,
      buf[i].wait_time,
      buf[i].burst_time,
      buf[i].confidence);
  }

  exit(0);
}
