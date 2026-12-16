#include "types.h"
#include "proc.c"
#include "defs.h"

void
scheduler(void)
{
  struct proc *p, *best;
  struct cpu *c = mycpu();
  c->proc = 0;

  for(;;){
    sti();
    acquire(&ptable.lock);

    best = 0;
    for(p = ptable.proc; p < &ptable.proc[NPROC]; p++){
      if(p->state != RUNNABLE || p->queue != 0)
        continue;
      if(best == 0 || p->priority < best->priority)
        best = p;
    }
    if(best == 0){
      for(p = ptable.proc; p < &ptable.proc[NPROC]; p++){
        if(p->state == RUNNABLE && (p->queue == 1 || p->queue == 2)){
          best = p;
          break;
        }
      }
    }
    if(best == 0)
      best = q3_pick();

    if(best){
      p = best;
      sched_log(p->pid, SCHED_EVENT_DISPATCH, p->queue, p->queue);
      c->proc = p;
      switchuvm(p);
      p->state = RUNNING;
      swtch(&(c->scheduler), p->context);
      switchkvm();
      c->proc = 0;
    }
    release(&ptable.lock);
  }
}
