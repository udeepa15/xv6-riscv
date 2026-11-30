#ifndef _PSTAT_H_
#define _PSTAT_H_

#include "kernel/types.h"

struct proc_info {
  int pid;
  int ppid;
  int state;
  uint64 sz;
  int fds;
  int killed;
  char name[16];
};

#endif