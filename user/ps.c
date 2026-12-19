#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"
#include "kernel/procinfo.h"

#define ST_UNUSED   0
#define ST_USED     1
#define ST_SLEEPING 2
#define ST_RUNNABLE 3
#define ST_RUNNING  4
#define ST_ZOMBIE   5

int
main(void)
{
  int cap = 1;
  struct procinfo *buf;
  int n;

  while (1) {
    buf = malloc(cap * sizeof(struct procinfo));
    if (buf == 0) { printf("ps: out of memory\n"); exit(1); }
    n = ps_listinfo(buf, cap);
    if (n < 0) { printf("ps: failed\n"); free(buf); exit(1); }
    if (n <= cap) break;
    free(buf);
    cap = n + 4;
  }

  printf("pid\tname\t\tstate\t\tppid\n");
  for (int i = 0; i < n; i++) {
    printf("%d\t%s\t\t", buf[i].pid, buf[i].name);
    switch (buf[i].state) {
      case ST_UNUSED:   printf("UNUSED\t\t");   break;
      case ST_USED:     printf("USED\t\t");     break;
      case ST_SLEEPING: printf("SLEEPING\t");   break;
      case ST_RUNNABLE: printf("RUNNABLE\t");   break;
      case ST_RUNNING:  printf("RUNNING\t\t");  break;
      case ST_ZOMBIE:   printf("ZOMBIE\t\t");   break;
      default:          printf("?\t\t");        break;
    }
    printf("%d\n", buf[i].ppid);
  }

  free(buf);
  exit(0);
}
