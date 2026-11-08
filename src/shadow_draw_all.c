/* shadow_draw_all 0x1549b0: draws every shadow in the table (slots 0 to 99): drops casters that are hidden, dead or (spawned slots) re-used, skips ones whose section is not drawn, and draws kind 1 shadows as blobs and kind 3 as projected shadows (the controlled actor's only unless it plays clip 206). The first run makes the shadow targets and camera. */
#include "shadow.h"
#include "world.h"
#include "gameplay.h"

void shadow_draw_all(void)
{
    int saved_state;
    int i;

    RwRenderStateGet(8, &saved_state);
    RwRenderStateSet(8, saved_state);
    shadow_count_reset = 0;
    shadow_drawing = 1;
    if (!shadow_initialised) {
        shadow_im2d_vertices_init();
        shadow_initialised = 1;
        shadow_create_render_targets();
        shadow_camera_create();
    }
    for (i = 0; i < SHADOW_SLOTS; i++) {
        ShadowSlot *slot = &shadow_slots[i];
        Actor *actor = slot->actor;
        int mode = slot->shadow;
        AnimState *anim;

        if (actor == 0)
            continue;
        if (!(world_sections[ACTOR_WORLD_SECTION(actor)].flags & SECTION_DRAWN))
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
        if (mode == 1) {
            anim = actor->anim;
            if (anim == 0)
                continue;
            if (anim->clip >= 142 && anim->clip <= 148)
                continue;
            shadow_draw_blob(actor);
        } else if (mode == 3) {
            if (actor == controlled_actor) {
                if (actor->anim->clip == 206)
                    continue;
                shadow_draw_projected(actor, i);
            } else {
                anim = actor->anim;
                if (anim == 0)
                    continue;
                if (anim->clip >= 142 && anim->clip <= 148)
                    continue;
                shadow_draw_blob(actor);
            }
        }
    }
    RwRenderStateSet(8, saved_state);
    shadow_drawing = 0;
}
