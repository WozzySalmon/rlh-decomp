/* light_animate 0x127910: UNCHECKED (match_check.py: NO MATCH, 18 words differ, ours 271 words, original 271; in
 * the final colour mix the second colour's x, y and z go to $f4, $f5 and $f3 where the original has $f3, $f4 and
 * $f5, and one multiply moves (separate locals for them in either order don't change it); 2026-11-20: was a forced
 * match, its two register pins dropped by the owner's rule of 2026-11-19). The forced match's notes: the ambient
 * lerp keeps its differences and its result in local RwV3d structs (the dead stores to the stack) and the packed
 * colour's type is read into a local first, which puts it in $a1 before the store, and a two-register nudge lands
 * amb_b's x and y in $f3 and $f4.
 * One step of an animated light (data word +0x38 is
 * its phase): the phase clock runs 1/30 s a step; at a phase's end the next
 * phase starts (sounds, the one-shot switch-off, the start effect); then the
 * colour of the current phase is worked out, given to the world light, and
 * for an ambient light set as the room ambient. */
#include "light.h"
#include "item.h"
#include "rand.h"

void light_animate(Actor *actor)
{
    LightData *d = (LightData *)(ACTOR_DATA(actor));
    RwV3d cur, full, dim, out, amb_a, amb_b, diff;
    float duration, intensity, t, k, mix;
    int old_phase, advance, type;
    Actor *linked;
    char *cont;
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
            actor_send_message(actor, actor, MSG_STOP, 0, 0);
            if (d->link < 0)
                return;
            linked = actor_by_decl_index(d->link);
            if (!linked)
                return;
            actor_send_message(linked, actor, MSG_START, 0, 0);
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
                        cont = ACTOR_DATA(effect_container);
                        pos = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
                        effect_start(actor, *(int *)(cont + 0x2c), 0.0f, pos, 0, 0);   /* the container's light_on_effect (item.h) */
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
    type = actor->type;
    d->packed_colour = ((int)(cur.x * 255.0f) & 0xff) + (((int)(cur.y * 255.0f) & 0xff) << 8)
        + (((int)(cur.z * 255.0f) & 0xff) << 16);

    if (type != LIGHT_TYPE_AMBIENT || !d->on)
        return;
    light_current_colour(&amb_a, d->colour, 1.0f);
    light_current_colour(&amb_b, d->colour2, 1.0f);
    k = d->min_brightness;
    mix = 1.0f - k;
    diff.x = amb_a.x - amb_b.x;
    diff.y = amb_a.y - amb_b.y;
    diff.z = amb_a.z - amb_b.z;
    mix = mix * intensity;
    k = k + mix;
    out.x = (amb_b.x + diff.x * intensity) * k;
    out.y = (amb_b.y + diff.y * intensity) * k;
    out.z = (amb_b.z + diff.z * intensity) * k;
    set_ambient_colour(0, out.x, out.y, out.z);
}
