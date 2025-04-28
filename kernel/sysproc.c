#include "types.h"
#include "riscv.h"
#include "param.h"
#include "defs.h"
#include "date.h"
#include "memlayout.h"
#include "spinlock.h"
#include "proc.h"

uint64
sys_exit(void)
{
  int n;
  if(argint(0, &n) < 0)
    return -1;
  exit(n);
  return 0;  // not reached
}

uint64
sys_getpid(void)
{
  return myproc()->pid;
}

uint64
sys_fork(void)
{
  return fork();
}

uint64
sys_wait(void)
{
  uint64 p;
  if(argaddr(0, &p) < 0)
    return -1;
  return wait(p);
}

uint64
sys_sbrk(void)
{
  int addr;
  int n;

  if(argint(0, &n) < 0)
    return -1;
  addr = myproc()->sz;
  if(growproc(n) < 0)
    return -1;
  return addr;
}

uint64
sys_sleep(void)
{
  int n;
  uint ticks0;

  if(argint(0, &n) < 0)
    return -1;
  acquire(&tickslock);
  ticks0 = ticks;
  while(ticks - ticks0 < n){
    if(myproc()->killed){
      release(&tickslock);
      return -1;
    }
    sleep(&ticks, &tickslock);
  }
  release(&tickslock);

  backtrace();
  return 0;
}

uint64
sys_kill(void)
{
  int pid;

  if(argint(0, &pid) < 0)
    return -1;
  return kill(pid);
}

// return how many clock tick interrupts have occurred
// since start.
uint64
sys_uptime(void)
{
  uint xticks;

  acquire(&tickslock);
  xticks = ticks;
  release(&tickslock);
  return xticks;
}

// Set the Tracing Mask
uint64
sys_trace(void)
{
  int n;

  if(argint(0, &n) < 0)
    return -1;
  return trace(n);
}

// return a struct sysinfo
uint64
sys_sysinfo(void)
{
  uint64 p;

  if(argaddr(0, &p) < 0)
    return -1;
  return sysinfo(p);
}

// 
uint64
sys_pgaccess(void)
{
  uint64 va;
  int n;
  uint64 buf;

  if(argaddr(0, &va) < 0 || argint(1, &n) < 0 || argaddr(2, &buf))
    return -1;
  return pgaccess(va, n, buf);
}

// adjust the alarm settings for the current process
uint64
sys_sigalarm(void)
{
  int n;
  uint64 fun;

  if(argint(0, &n) < 0 || argaddr(1, &fun) < 0)
    return -1;

  return sigalarm(n, fun);
}

// Return from the signal/alarm
// and restore the previous state of the process
uint64
sys_sigreturn(void)
{
  struct proc *p = myproc();
  if(p->a_state == RINGING) {
    *(p->trapframe) = *(p->a_frame);
    // Alarms are deactivated by calling sigalarm(0,0).
    //  This resets the alarm to it's "default"
    p->a_state = ACTIVE;
  }
  return 0;
}
