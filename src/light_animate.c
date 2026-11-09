/* light_animate 0x127910: one step of an animated light (data word +0x38 is
 * its phase): the phase clock runs 1/30 s a step; at a phase's end the next
 * phase starts (sounds, the one-shot switch-off, the start effect); then the
 * colour of the current phase is worked out, given to the world light, and
 * for an ambient light set as the room ambient. */
#include "light.h"
#include "item.h"
#include "rand.h"

#define EFFECT_CONTAINER_ID() (*(int *)((char *)effect_container + 0x168 + 0x2c))

void light_animate(Actor *actor)
{
    LightData *d = (LightData *)((char *)actor + 0x168);
    RwV3d full, dim, cur, amb_a, amb_b;
    float duration, intensity, t, k, mix, diff_x, diff_y, diff_z;
    int old_phase, advance;
    Actor *linked;
    RwV3d *pos;

    if (!d->anim)
        return;
    if (actor->type == LIGHT_TYPE_AMBIENT && !d->on)
        return;

    duration = light_phase_duration(d->anim, d);
    d->phase_time = d->phase_time + 0.033333335f;
    if (duration < d->phase_time) {
        if (d->on && d->one_shot) {
            if (d->off_sound)
                actor_play_sound(d->off_sound, actor, 0, 0.0f, 0.0f, 0);
            actor_send_message(actor, actor, 2, 0, 0);
            if (d->link < 0)
                return;
            linked = actor_by_decl_index(d->link);
            if (!linked)
                return;
            actor_send_message(linked, actor, 1, 0, 0);
        }
        advance = 1;
        if (d->flicker)
            advance = !(rand_int_range(0, 100) < 96);
        if (advance) {
            d->phase_time = 0.0f;
            old_phase = d->anim;
            d->anim = light_next_phase(actor);
            duration = light_phase_duration(d->anim, d);
            if (d->on) {
                if (old_phase == 2 || (old_phase == 1 && d->anim != 2)) {
                    if (d->off_sound) {
                        if (d->sound_handle) {
                            actor_sound_stop(d->sound_handle, 0.5f);
                            d->sound_handle = 0;
                        }
                        actor_play_sound(d->off_sound, actor, 0, 0.0f, 0.0f, 0);
                    }
                }
                if (d->anim == 1 || (d->anim == 2 && old_phase != 1)) {
                    if (d->on_sound)
                        d->sound_handle = actor_play_sound(d->on_sound, actor, 0, 0.0f, 0.0f, 0);
                    if (d->start_effect && effect_container) {
                        pos = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
                        effect_start(actor, EFFECT_CONTAINER_ID(), 0.0f, pos, 0, 0);
                    }
                }
            }
        } else {
            d->phase_time = d->phase_time - 0.033333335f;
        }
    }

    intensity = light_phase_intensity(actor, duration);
    light_current_colour(&cur, d->colour, intensity);
    light_current_colour(&full, d->colour, 1.0f);
    light_current_colour(&dim, d->colour2, 1.0f);
    t = intensity < 1.0f ? intensity : 1.0f;
    light_mix_colour(&full, &dim, &cur, d->exclude_word37 == 0x30, t, d->intensity, d->min_brightness);
    if (d->world_light)
        RpLightSetColor(d->world_light, &cur);
    d->packed_colour = ((int)(cur.x * 255.0f) & 0xff) + (((int)(cur.y * 255.0f) & 0xff) << 8)
        + (((int)(cur.z * 255.0f) & 0xff) << 16);

    if (actor->type != LIGHT_TYPE_AMBIENT || !d->on)
        return;
    light_current_colour(&amb_a, d->colour, 1.0f);
    light_current_colour(&amb_b, d->colour2, 1.0f);
    k = d->min_brightness;
    mix = 1.0f - k;
    diff_x = amb_a.x - amb_b.x;
    diff_y = amb_a.y - amb_b.y;
    diff_z = amb_a.z - amb_b.z;
    mix = mix * intensity;
    k = k + mix;
    set_ambient_colour(0, (amb_b.x + diff_x * intensity) * k, (amb_b.y + diff_y * intensity) * k,
                       (amb_b.z + diff_z * intensity) * k);
}
