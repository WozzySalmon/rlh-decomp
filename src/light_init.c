/* light_init 0x127f50: a light actor starting up. An ambient light (0x59)
 * with the world flag only prints an error; a light with the world flag on
 * a visible actor makes its RenderWare light; if both its triggers are set
 * it switches itself on (message 1). */
#include "light.h"

int light_init(Actor *actor)
{
    LightData *d = (LightData *)((char *)actor + 0x168);

    if (actor->type == LIGHT_TYPE_AMBIENT && (d->flags & LIGHT_FLAG_WORLD))
        debug_printf("ERROR!! Filter light set to light surroundings!");
    if ((actor->flags & 2) && (d->flags & LIGHT_FLAG_WORLD))   /* flag 2 is set in the original's test (inferred: visible) */
        light_make_world_light(actor);
    if (!trigger_get(d->flag_a) || !trigger_get(d->flag_b))
        return 0;
    return actor_send_message(actor, actor, 1, 0, 0);
}
