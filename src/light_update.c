/* light_update 0x128010: one update of a light. Switches itself on or off
 * (messages 1 and 2) as its two triggers change; a moved light drags its
 * RenderWare light along, changing section when it crosses one (and
 * deleting the actor if it leaves them all); an ambient light (0x59) that is
 * on and steady sets the room ambient; a steady lit world light gets its
 * colour refreshed; an animated one runs light_animate. */
#include "light.h"

void light_update(Actor *actor)
{
    LightData *d = (LightData *)((char *)actor + 0x168);
    int should_be_on = 0;
    RwV3d *pos;
    RwV3d moved, colour;
    int section;

    if (trigger_get(d->flag_a))
        should_be_on = trigger_get(d->flag_b) != 0;
    if (should_be_on) {
        if (!d->on)
            actor_send_message(actor, actor, 1, 0, 0);
    } else if (d->on) {
        actor_send_message(actor, actor, 2, 0, 0);
    }

    if (d->world_light) {
        pos = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
        if (!(pos->x == actor->last_pos.x && pos->y == actor->last_pos.y && pos->z == actor->last_pos.z)) {
            pos = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
            moved.x = pos->x;
            moved.y = pos->y;
            moved.z = pos->z;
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
            light_current_colour(&colour, d->colour, d->intensity);
            if (d->exclude_word37 != 0x30) {
                colour.x *= room_ambient_colour[0];
                colour.y *= room_ambient_colour[1];
                colour.z *= room_ambient_colour[2];
            }
            RpLightSetColor(d->world_light, &colour);
            d->packed_colour = ((int)(colour.y * 255.0f) & 0xff) * 0x100
                + ((int)(colour.x * 255.0f) & 0xff)
                + (((int)(colour.z * 255.0f) & 0xff) << 16);
        }
    }
    if (d->anim)
        light_animate(actor);
}
