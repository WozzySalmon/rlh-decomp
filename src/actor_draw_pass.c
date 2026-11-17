/* actor_draw_pass 0x18e618: byte for byte the original's (match_check.py: MATCH, 2026-11-17, the section-visible block rebuilt with a shared final test, a pinned zero for the dead move, and volatile reads at the door-section tests; since v50 in build/pass2/r1383).
 * One pass of the actors' draw over the pool's
 * actor list. It sets the default blend (source alpha / inverse source
 * alpha), prepares the section draw on pass 0 and starts a capture on pass 2,
 * then walks the list. An actor whose kind data word at +8 asks for it has
 * its atomics instanced first. A per-pass gate decides whether the actor is
 * drawn now: pass 0 marks the near-camera actors and draws the others while
 * they do not fade, pass 1 draws the marked ones and any actor with an
 * attached child while they do not fade, pass 2 the fading or
 * special-pipeline ones, pass 3 the cross-faded ones. The draw then needs no
 * attach, a model, flags bit 1 clear, not both bits 0xc, the player outside
 * the scope view and a visible world section (for a door, any of up to three
 * sections). Pass 1's unmarked actors take ONE/ONE blending, cull back and no
 * z-write; pass 3 writes the GS ALPHA register from the fade; a gib's first
 * material takes its stored material's texture; actor_draw draws it; pass 3
 * (and pass 1's ONE/ONE actors) put the states back. Pass 2 ends with the
 * ring waves, the shield flash and the capture. The order, the states and the
 * offsets are the words' (verified); the flag roles are inferred from the
 * two uses here. */

#include "actor.h"
#include "actor_kind.h"
#include "actor_create.h"
#include "anim.h"
#include "bolt.h"
#include "camera.h"
#include "gib.h"
#include "hud.h"
#include "level.h"
#include "mem.h"
#include "model.h"
#include "pool.h"
#include "renderware.h"
#include "save.h"
#include "shield.h"
#include "weapon.h"
#include "world.h"

/* Actor flags (+0x08) this pass reads and writes. */
#define ACTOR_FLAG_NEAR_CAMERA 0x4000000u   /* marked by pass 0, drawn by pass 1 as the additive near-camera ghost (inferred: the two uses here) */
#define ACTOR_FLAG_HIDDEN 0x1u              /* hidden: not drawn (inferred) */
#define ACTOR_FLAG_HIDDEN_BOTH 0xcu         /* both bits set: not drawn (inferred) */

/* The actor class flag (+0x104) that keeps the normal blend in pass 1 (verified: both tests). */
#define ACTOR_CLASS_KEEP_BLEND 0x40u

/* The kind data's word at +8: bit 2 asks for the atomics to be instanced before the draw (inferred from its clear here). */
#define KIND_DATA_INSTANCE 4


/* A world section's flags that make it visible: needed or drawn (world.h). */
#define SECTION_VISIBLE_FLAGS (SECTION_NEEDED | SECTION_DRAWN)

static __inline__ int section_visible(int section)
{
    return (world_sections[section].flags & SECTION_VISIBLE_FLAGS) != 0;
}

void actor_draw_pass(int pass)
{
    struct { Pool *pool; Actor **cursor; } it;
    volatile int drawn;                 /* nudge: the original keeps a dead store of 4 at sp+0x10 */
    char *d;
    int camera;
    int pass3;
    float fade;

    RwRenderStateSet(rwRENDERSTATESRCBLEND, rwBLENDSRCALPHA);
    RwRenderStateSet(rwRENDERSTATEDESTBLEND, rwBLENDINVSRCALPHA);
    if (pass == 0)
        sections_prepare_draw();
    if (pass == 2)
        capture_begin(game_view);
    camera = camera_section(&game_camera);

    it.pool = &actor_pool;
    it.cursor = (Actor **)POOL_ITEMS(&actor_pool);
    if (it.cursor < (Actor **)POOL_ITEMS(it.pool) + *actor_list_count) do {
        pass3 = 3;
        d = ACTOR_DATA(*it.cursor);
        if ((*(int *)(d + 8) & KIND_DATA_INSTANCE) != 0 && (*it.cursor)->anim != 0) {
            mem_layer_push(9, 0);
            if ((*it.cursor)->anim->clump != 0)
                RpClumpForAllAtomics((*it.cursor)->anim->clump, actor_atomic_preinstance_cb, 0);
            *(int *)(d + 8) &= ~KIND_DATA_INSTANCE;
            mem_layer_pop(9);
        }
        if (pass == 2) {
            if (!(ACTOR_TINT_AMOUNT(*it.cursor) <= 0.0f) || (*it.cursor)->fx_mode == 2) {
                drawn = 4;
                goto draw;
            }
            goto next;
        }
        if (pass == pass3) {
            if (ACTOR_TINT_AMOUNT(*it.cursor) <= 0.0f)
                goto next;
            if (ACTOR_TINT_AMOUNT(*it.cursor) >= 1.0f)
                goto next;
            if ((*it.cursor)->fx_mode == 2)
                goto next;
            goto draw;
        }
        if (pass == 0) {
            if (((*it.cursor)->class_flags & ACTOR_CLASS_KEEP_BLEND) != 0
                || actor_near_camera(*it.cursor) != 0) {
                (*it.cursor)->flags |= ACTOR_FLAG_NEAR_CAMERA;
                goto next;
            }
            fade = ACTOR_TINT_AMOUNT(*it.cursor);
            goto fade_check;
        }
        if ((*it.cursor)->kind == KIND_PLAYER)
            goto next;
        if (((*it.cursor)->flags & ACTOR_FLAG_NEAR_CAMERA) == 0
            && (*it.cursor)->first_child == 0)
            goto next;
        fade = ACTOR_TINT_AMOUNT(*it.cursor);
    fade_check:
        if (fade > 0.0f)
            goto next;

    draw:
        if ((*it.cursor)->attach != 0)
            goto next;
        if ((*it.cursor)->anim == 0 || (*it.cursor)->anim->clump == 0)
            goto next;
        if (((*it.cursor)->flags & ACTOR_FLAG_HIDDEN) != 0)
            goto next;
        if (((*it.cursor)->flags & ACTOR_FLAG_HIDDEN_BOTH) == ACTOR_FLAG_HIDDEN_BOTH)
            goto next;
        if ((*it.cursor)->kind == KIND_PLAYER && scope_view_active != 0)
            goto next;
        if (camera != -1) {
            int section = *(int *)(d + 4);
            int visible = 0;
            register int dead asm("$3");

            if (section != -1) {
                dead = 0;
                asm volatile("" : : "r"(dead));
                visible = world_sections[section].flags & SECTION_VISIBLE_FLAGS;
                if (visible == 0 && ((*it.cursor)->kind == KIND_DOOR || (*it.cursor)->kind == KIND_IRIS_DOOR)) {
                    char *door = ACTOR_DATA(*it.cursor);

                    visible = world_sections[*(int *)(door + 0x38)].flags & SECTION_VISIBLE_FLAGS;
                    if (visible == 0 && *(volatile int *)(door + 0x54) != -1)
                        visible = world_sections[*(int *)(door + 0x54)].flags & SECTION_VISIBLE_FLAGS;
                    if (visible == 0 && *(volatile int *)(door + 0x58) != -1)
                        visible = world_sections[*(int *)(door + 0x58)].flags & SECTION_VISIBLE_FLAGS;
                }
            }
            if (visible == 0)
                goto next;
        }

    visible:
        if (pass == 1 && ((*it.cursor)->class_flags & ACTOR_CLASS_KEEP_BLEND) == 0) {
            RwRenderStateSet(rwRENDERSTATESRCBLEND, rwBLENDONE);
            RwRenderStateSet(rwRENDERSTATEDESTBLEND, rwBLENDONE);
            RwRenderStateSet(rwRENDERSTATECULLMODE, rwCULLMODECULLBACK);
            RwRenderStateSet(rwRENDERSTATEZWRITEENABLE, 0);
            goto fade_done;
        }
        if (pass == pass3)
            gs_reg_set(2, ((unsigned int)(ACTOR_TINT_AMOUNT(*it.cursor) * 128.1f) << 24) | 0x21);
    fade_done:
        if ((*it.cursor)->kind == KIND_SHRAPNEL) {
            GibData *gib = GIB_DATA(*it.cursor);
            RpMaterialSetTexture(model_first_material((*it.cursor)->anim->clump), *(void **)gib->material);
        }
        actor_draw(*it.cursor, pass);
        if (pass == pass3 || (pass == 1 && ((*it.cursor)->class_flags & ACTOR_CLASS_KEEP_BLEND) == 0)) {
            RwRenderStateSet(rwRENDERSTATESRCBLEND, rwBLENDSRCALPHA);
            RwRenderStateSet(rwRENDERSTATEDESTBLEND, rwBLENDINVSRCALPHA);
            RwRenderStateSet(rwRENDERSTATECULLMODE, rwCULLMODECULLNONE);
            RwRenderStateSet(rwRENDERSTATEZWRITEENABLE, 1);
        }

    next:
        it.cursor = it.cursor + 1;
        asm("" : : "g"(*actor_list_count));  /* nudge: keep the count load below the cursor step */
    } while (it.cursor < (Actor **)POOL_ITEMS(it.pool) + *actor_list_count);
    if (pass == 2) {
        wave_draw_all();
        shield_flash_animate();
        capture_end();
    }
}
