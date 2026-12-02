/* Wires the tracer into the runtime. CMakeLists.txt passes this file as LF_EXTENSION_CONFIG_HEADER
 * when TRACER is ON. For a program with modes, CMake also puts micromode's headers on the include
 * path, and this file then wires micromode too: a hook can be defined only once, so where both use
 * one, micromode runs first, as in ulfc's lf_extensions.h, then the tracer. */
#include "tracer.h"

#if __has_include("micromode/hooks.h")
#include "micromode/hooks.h"

#define LF_EXTENSION_ON_TAG_START(Context, Env, Tag, Shutdown)                                                  \
  (((Context) != NULL ? lf_micromode_on_tag_start((Context), (Env), (Tag), (Shutdown)) : (void)0),             \
   tracer_tag_start((Env), (Tag), (Shutdown)))
#define LF_EXTENSION_ON_TAG_COMPLETE(Context, Env, Tag, Shutdown)                                               \
  (((Context) != NULL ? lf_micromode_on_tag_complete((Context), (Env), (Tag), (Shutdown)) : (void)0),          \
   tracer_tag_complete((Env), (Tag), (Shutdown)))
#define LF_EXTENSION_ON_NEXT_TAG(Context, Env, Tag)                                                             \
  ((Context) != NULL ? lf_micromode_on_next_tag((Context), (Env), (Tag)) : FOREVER_TAG)
#define LF_EXTENSION_ON_SHUTDOWN(Context, Env) ((Context) != NULL ? lf_micromode_on_shutdown((Context), (Env)) : (void)0)
#else
#define LF_EXTENSION_ON_TAG_START(Context, Env, Tag, Shutdown) tracer_tag_start((Env), (Tag), (Shutdown))
#define LF_EXTENSION_ON_TAG_COMPLETE(Context, Env, Tag, Shutdown) tracer_tag_complete((Env), (Tag), (Shutdown))
#endif

#define LF_EXTENSION_ON_REACTION_START(Context, Env, Reaction, Tag) tracer_reaction_start((Env), (Reaction), (Tag))
#define LF_EXTENSION_ON_WAIT_START(Context, Env, Target) tracer_wait_start((Env), (Target))
