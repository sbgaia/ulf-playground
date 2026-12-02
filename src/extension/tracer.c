/* The tracer's hook functions. Here the runtime types are complete. */
#include "reactor-uc/reactor-uc.h"
#include <stdio.h>

/* Milliseconds since the program started. */
static long long ms(const Environment* env, instant_t time) {
  return (long long)((time - env->scheduler->start_time) / MSEC(1));
}

void tracer_reaction_start(const Environment* env, const Reaction* reaction, tag_t tag) {
  printf("[trace]   (%lld ms, %u) run %s.reaction_%zu\n", ms(env, tag.time), (unsigned)tag.microstep,
         reaction->parent->name, reaction->index);
}

void tracer_tag_start(const Environment* env, tag_t tag, bool shutdown) {
  printf("[trace] tag start    (%lld ms, %u)%s\n", ms(env, tag.time), (unsigned)tag.microstep,
         shutdown ? "  shutdown" : "");
}

void tracer_tag_complete(const Environment* env, tag_t tag, bool shutdown) {
  printf("[trace] tag complete (%lld ms, %u)%s\n", ms(env, tag.time), (unsigned)tag.microstep,
         shutdown ? "  shutdown" : "");
}

void tracer_wait_start(const Environment* env, instant_t target) {
  printf("[trace] sleep until  %lld ms\n", ms(env, target));
}
