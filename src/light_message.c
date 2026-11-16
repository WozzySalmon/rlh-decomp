/* light_message 0x128350: byte for byte the original's (match_check.py: MATCH, 2026-11-14, since the on flag is
 * kept in a local (the world light's flags use it, not a reload) and the 0x5d case is one nested if with a shared
 * return 1).
 * Messages 1 and 2 switch the light on and off (the
 * world light's flag, the looping sound, and for an ambient light the room
 * ambient and a hand-over to its linked light); 0x5d makes the world light
 * if the light is in that section and 0x5e releases it. */
#include "light.h"

int light_message(Actor *actor, Actor *sender, int message, int *data, int data2)
{
    LightData *d = (LightData *)(ACTOR_DATA(actor));
    RwV3d colour;
    Actor *linked;
    int packed;
    int on;

    if ((unsigned int)(message - 1) < 2) {
        on = message == MSG_START;
        d->on = on;
        if (d->world_light)
            ((RwObject *)d->world_light)->flags = on << 1;
        if (message == MSG_STOP && d->sound_handle) {
            actor_sound_stop(d->sound_handle, 0.5f);
            d->sound_handle = 0;
        }
        if (actor->type == LIGHT_TYPE_AMBIENT) {
            if (d->on) {
                if (d->flag_a == 0xff)
                    d->flag_a = 0;
                light_current_colour(&colour, d->colour, d->intensity);
                set_ambient_colour(0, colour.x, colour.y, colour.z);
            } else {
                if (d->flag_a == 0)
                    d->flag_a = 0xff;
                if (d->link >= 0) {
                    linked = actor_by_decl_index(d->link);
                    if (linked) {
                        packed = ((int)(room_ambient_colour[0] * 255.0f) & 0xff)
                            + (((int)(room_ambient_colour[1] * 255.0f) & 0xff) << 8)
                            + (((int)(room_ambient_colour[2] * 255.0f) & 0xff) << 16);
                        ((LightData *)(ACTOR_DATA(linked)))->colour2 = packed;
                        actor_send_message(linked, actor, MSG_START, 0, 0);
                    }
                }
            }
        }
        if (d->anim)
            light_animate(actor);
        return 1;
    }
    if (message == 0x5d) {
        if (d->flags & LIGHT_FLAG_WORLD) {
            if (d->section == -1 || d->section == data[0]) {
                if (light_make_world_light(actor) && d->on)
                    light_message(actor, 0, 1, data, data2);
            }
        }
        return 1;
    }
    if (message == 0x5e) {
        if ((d->flags & LIGHT_FLAG_WORLD) && d->section == data[0])
            light_release(actor);
        return 1;
    }
    return 0;
}
