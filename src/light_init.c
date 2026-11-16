/* light_init 0x127f50: byte for byte the original's (match_check.py: MATCH, 2026-11-12, the original returns
 * nothing and ends in a sibling call: light_init is void with a bare return before each trigger test, so the two
 * return paths share an epilogue the tail call sits in front of).
 * A light actor starting up. An ambient light (0x59)
 * with the world flag only prints an error; a light with the world flag on
 * a visible actor makes its RenderWare light; if both its triggers are set
 * it switches itself on (message 1). */
#include "light.h"

void light_init(Actor *actor)
{
    LightData *d = (LightData *)(ACTOR_DATA(actor));

    if (actor->type == LIGHT_TYPE_AMBIENT && (d->flags & LIGHT_FLAG_WORLD))
        debug_printf("ERROR!! Filter light set to light surroundings!");
    if ((actor->flags & 2) && (d->flags & LIGHT_FLAG_WORLD))   /* flag 2 is set in the original's test (inferred: visible) */
        light_make_world_light(actor);
    if (!trigger_get(d->flag_a))
        return;
    if (!trigger_get(d->flag_b))
        return;
    actor_send_message(actor, actor, MSG_START, 0, 0);
}
