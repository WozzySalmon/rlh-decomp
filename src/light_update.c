/* light_update 0x128010: byte for byte the original's (match_check.py: MATCH, 2026-11-14, since the position test
 * is a static inline returning the && chain, called with its ternary inline (the original's a0 flag), the
 * translate block gives its ternary its own local, the world-light colour goes through moved (the translate
 * vector's slot) and the packed colour reads x + (y << 8) + (z << 16)).
 * One update of a light. Switches itself on or off
 * (messages 1 and 2) as its two triggers change; a moved light drags its
 * RenderWare light along, changing section when it crosses one (and
 * deleting the actor if it leaves them all); an ambient light (0x59) that is
 * on and steady sets the room ambient; a steady lit world light gets its
 * colour refreshed; an animated one runs light_animate. */
#include "light.h"

static inline int light_pos_same(RwV3d *a, RwV3d *b)
{
    return a->x == b->x && a->y == b->y && a->z == b->z;
}

void light_update(Actor *actor)
{
    LightData *d = (LightData *)(ACTOR_DATA(actor));
    int should_be_on = 0;
    RwV3d *pos;
    RwV3d moved, colour;
    int section;

    if (trigger_get(d->flag_a))
        should_be_on = trigger_get(d->flag_b) != 0;
    if (should_be_on) {
        if (!d->on)
            actor_send_message(actor, actor, MSG_START, 0, 0);
    } else if (d->on) {
        actor_send_message(actor, actor, MSG_STOP, 0, 0);
    }

    if (d->world_light) {
        if (!light_pos_same(actor->attach ? actor_target_position(actor->attach) : &actor->pos,
                           &actor->last_pos)) {
            RwV3d *at = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
            moved.x = at->x;
            moved.y = at->y;
            moved.z = at->z;
            RwFrameTranslate(((RwObject *)d->world_light)->parent, &moved, 0);
            pos = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
            section = world_section_at_fn(pos, d->section);
            if (section == -1) {
                actor_delete(actor);
            } else if (section != d->section) {
                RpWorldRemoveLight(world_sections[d->section].world, d->world_light);
                RpWorldAddLight(world_sections[section].world, d->world_light);
                d->section = section;
            }
        }
    }

    if (actor->type == LIGHT_TYPE_AMBIENT && !d->anim && d->on) {
        light_current_colour(&colour, d->colour, d->intensity);
        set_ambient_colour(0, colour.x, colour.y, colour.z);
    }
    if (d->on && d->world_light && (d->flags & LIGHT_FLAG_WORLD)
        && (light_refresh_flag || !d->refresh_only_global)) {
        if (!d->anim) {
            light_current_colour(&moved, d->colour, d->intensity);
            if (d->exclude_word37 != 0x30) {
                moved.x *= room_ambient_colour[0];
                moved.y *= room_ambient_colour[1];
                moved.z *= room_ambient_colour[2];
            }
            RpLightSetColor(d->world_light, &moved);
            d->packed_colour = ((int)(moved.x * 255.0f) & 0xff)
                + (((int)(moved.y * 255.0f) & 0xff) << 8)
                + (((int)(moved.z * 255.0f) & 0xff) << 16);
        }
    }
    if (d->anim)
        light_animate(actor);
}
