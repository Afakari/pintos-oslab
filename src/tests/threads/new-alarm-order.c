#include <stdio.h>
#include <string.h>
#include "tests/threads/tests.h"
#include "threads/init.h"
#include "threads/malloc.h"
#include "threads/synch.h"
#include "threads/thread.h"
#include "devices/timer.h"

static thread_func order_thread;

void
test_new_alarm_order (void)
{
  int i;
  for (i = 1; i <= 5; i++)
    {
      char name[16];
      snprintf (name, sizeof name, "thread %d", i);
      thread_create (name, PRI_DEFAULT, order_thread, (void *) (intptr_t) i);
      thread_yield();
    }
  timer_sleep (200);
}

static void
order_thread (void *aux)
{
  int sleep_time = (intptr_t) aux * 20;
  msg ("Thread %s sleeping for %d ticks", thread_name (), sleep_time);
  timer_sleep (sleep_time);
  msg ("Thread %s woke up", thread_name ());
}
