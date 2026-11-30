#include "kernel/types.h"
#include "kernel/stat.h"
#include "kernel/param.h"
#include "kernel/pstat.h"
#include "user/user.h"

static char *states[] = {
  [0] "UNUSED",
  [1] "USED",
  [2] "SLEEP ",
  [3] "RUNBLE",
  [4] "RUN   ",
  [5] "ZOMBIE"
};

int
main(void)
{
  struct proc_info procs[NPROC];
  int count = getprocs(procs, NPROC);

  if(count < 0){
    fprintf(2, "ps: getprocs failed\n");
    exit(1);
  }

  printf("PID\tPPID\tSTATE\tMEM(B)\tFDS\tKILLED\tNAME\n");

  for(int i = 0; i < count; i++){
    char *st = (procs[i].state >= 0 && procs[i].state <= 5) ? states[procs[i].state] : "???";
    printf("%d\t%d\t%s\t%d\t%d\t%d\t%s\n",
           procs[i].pid,
           procs[i].ppid,
           st,
           (int)procs[i].sz,
           procs[i].fds,
           procs[i].killed,
           procs[i].name);
  }

  exit(0);
}