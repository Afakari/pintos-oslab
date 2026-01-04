#include <stdio.h>
#include <string.h>
#include "tests/threads/tests.h"
#include "threads/init.h"
#include "threads/malloc.h"
#include "threads/synch.h"
#include "threads/thread.h"
#include "devices/timer.h"

static thread_func sim_thread;

void
test_new_alarm_simultaneous (void)
{
  int i;
  for (i = 1; i <= 3; i++)
    {
      char name[16];
      snprintf (name, sizeof name, "thread %d", i);
      thread_create (name, PRI_DEFAULT, sim_thread, NULL);
    }
  timer_sleep (50);
}

static void
sim_thread (void *aux UNUSED)
{
  msg ("Thread %s sleeping for 30 ticks", thread_name ());
  timer_sleep (30);
  msg ("Thread %s woke up", thread_name ());
}
