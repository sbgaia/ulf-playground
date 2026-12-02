/* The tracer: a small runtime extension that prints what the scheduler does.
 *
 * The runtime includes this header itself, through the config header tracer_extensions.h, while
 * its types are still incomplete. So it only declares. */
#ifndef TRACER_H
#define TRACER_H

#include <stdbool.h>

void tracer_reaction_start(const Environment* env, const Reaction* reaction, tag_t tag);
void tracer_tag_start(const Environment* env, tag_t tag, bool shutdown);
void tracer_tag_complete(const Environment* env, tag_t tag, bool shutdown);
void tracer_wait_start(const Environment* env, instant_t target);

#endif
