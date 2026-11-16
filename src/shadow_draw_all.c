/* shadow_draw_all 0x1549b0: byte for byte the original's (match_check.py: MATCH, 2026-11-14, since the kind
 * block's base is built before the actor test (one addiu, not a folded 364), the hidden groups are seven separate
 * compares (a || chain folds to one range test), the mode dispatch is mode != 1 with the kind 1 body in its else
 * arm (the original's block order), shadow_initialised = 1 comes before shadow_im2d_vertices_init (its store fills
 * that call's delay slot, so one caller-saved 1 serves both stores), and shadow_initialised is OWN).
 * Draws every shadow in the table (slots 0 to 99): drops casters that are hidden, dead or (spawned slots) re-used,
 * skips ones whose section is not drawn, and draws kind 1 shadows as blobs and kind 3 as projected shadows (the
 * controlled actor's only unless it plays clip 206). The first run makes the shadow targets and camera. */
#include "shadow.h"
#include "world.h"
#include "gameplay.h"

OWN(0x40f984, int shadow_initialised);

void shadow_draw_all(void)
{
    int saved_state;
    int i;
    ShadowSlot *slot;

    RwRenderStateGet(rwRENDERSTATEZWRITEENABLE, &saved_state);
    RwRenderStateSet(rwRENDERSTATEZWRITEENABLE, saved_state);
    shadow_count_reset = 0;
    shadow_drawing = 1;
    if (!shadow_initialised) {
        shadow_initialised = 1;
        shadow_im2d_vertices_init();
        shadow_create_render_targets();
        shadow_camera_create();
    }
    i = 0;
    slot = shadow_slots;
    for (; i < SHADOW_SLOTS; i++, slot++) {
        Actor *actor = slot->actor;
        int mode = slot->shadow;
        int *block = (int *)ACTOR_DATA(actor);   /* the kind's block; word 1 is the world section (shadow.h). Its
                                                  * base is built before the null test, as the original's is: the
                                                  * addiu then fills that branch's delay slot and the word-1 load
                                                  * cannot be folded into one offset off the actor. */
        AnimState *anim;

        if (actor == 0)
            continue;
        if (!(world_sections[block[1]].flags & SECTION_DRAWN))
            continue;
        if (actor->flags & 0xc) {
            slot->actor = 0;
            continue;
        }
        if (ACTOR_HEALTH(actor) <= 0 || (actor->flags & 1)) {
            slot->actor = 0;
            continue;
        }
        if (i >= SHADOW_SPAWNED_FIRST && actor->serial != slot->serial) {
            slot->actor = 0;
            continue;
        }
        /* The original's block order (verified: the words): everything but kind 1 first, the kind 1 body out of
         * line after it. A two-case switch gives a different order, and `mode == 1 / else if` puts the kind 1
         * body first; the `mode != 1` test with the two skips in its then-arm is what reproduces it. */
        if (mode != 1) {
            if (mode <= 1)
                continue;
            if (mode != 3)
                continue;
            if (actor == controlled_actor) {
                if (actor->anim->clip == 206)
                    continue;
                shadow_draw_projected(actor, i);
            } else {
                anim = actor->anim;
                if (anim == 0)
                    continue;
                /* Seven compares, one per group: a `||` chain folds into one range test and leaves the
                 * groups out of registers (the original keeps them in s8..s2). */
                if (anim->clip == 142) continue;
                if (anim->clip == 143) continue;
                if (anim->clip == 144) continue;
                if (anim->clip == 145) continue;
                if (anim->clip == 146) continue;
                if (anim->clip == 147) continue;
                if (anim->clip == 148) continue;
                shadow_draw_blob(actor);
            }
        } else {
            anim = actor->anim;
            if (anim == 0)
                continue;
            if (anim->clip == 142) continue;
            if (anim->clip == 143) continue;
            if (anim->clip == 144) continue;
            if (anim->clip == 145) continue;
            if (anim->clip == 146) continue;
            if (anim->clip == 147) continue;
            if (anim->clip == 148) continue;
            shadow_draw_blob(actor);
        }
    }
    RwRenderStateSet(rwRENDERSTATEZWRITEENABLE, saved_state);
    shadow_drawing = 0;
}
