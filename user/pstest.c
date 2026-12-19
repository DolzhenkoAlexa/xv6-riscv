#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"
#include "kernel/procinfo.h"

int main(void) {
  struct procinfo buf[16];
  int r;

  r = ps_listinfo(buf, 0);   printf("lim=0:     r=%d\n", r);  // >= 0, writes nothing
  r = ps_listinfo(buf, 1);   printf("lim=1:     r=%d\n", r);  // >= 0, writes only 1 entry
  r = ps_listinfo(buf, 3);   printf("lim=3:     r=%d\n", r);  // if there are 3 procs, r == 3
  r = ps_listinfo(buf, 4);   printf("lim=4:     r=%d\n", r);  // 3 (all of them fit)
  r = ps_listinfo(buf, 1000000); printf("lim=1e6:   r=%d\n", r);

  // Check that with lim=1 exactly one entry is written (buf[1] stays untouched)
  memset(buf, 0xAA, sizeof(buf));
  r = ps_listinfo(buf, 1);
  printf("after lim=1: buf[0].pid=%d, buf[1].pid=%d (should be garbage 0xAAAAAAAA)\n",
         buf[0].pid, buf[1].pid);

  exit(0);
}
