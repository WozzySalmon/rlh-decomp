/* actor_draw_pass 0x18e618: one pass of the actors' draw over the pool's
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
#define KIND_DATA_INSTANCE 0x4u

#define KIND_PLAYER 5       /* the controlled actor is left out of pass 1 (verified: the kind test there) */
#define KIND_DOOR 9         /* doors and door-like actors also test their other sections (verified: the kind tests) */
#define KIND_DOOR_LIKE 0x36
#define KIND_GIB 0x3b       /* its first material gets the stored material's texture before the draw (verified) */

/* A world section's flags that make it visible: needed or drawn (world.h). */
#define SECTION_VISIBLE_FLAGS (SECTION_NEEDED | SECTION_DRAWN)

static int section_visible(int section)
{
    return (world_sections[section].flags & SECTION_VISIBLE_FLAGS) != 0;
}

void actor_draw_pass(int pass)
{
    Pool *pool = &actor_pool;
    Actor **p;
    Actor *a;
    char *d;
    int camera;
    float fade;

    RwRenderStateSet(rwRENDERSTATESRCBLEND, rwBLENDSRCALPHA);
    RwRenderStateSet(rwRENDERSTATEDESTBLEND, rwBLENDINVSRCALPHA);
    if (pass == 0)
        sections_prepare_draw();
    if (pass == 2)
        capture_begin(game_view);
    camera = camera_section(&game_camera);

    p = (Actor **)POOL_ITEMS(&actor_pool);
    while (p < (Actor **)POOL_ITEMS(pool) + *actor_list_count) {
        a = *p;
        d = ACTOR_DATA(a);                 /* the kind data's base, built once (the original: addiu r,actor,0x168) */
        if ((*(unsigned int *)(d + 8) & KIND_DATA_INSTANCE) != 0 && a->anim != 0) {
            mem_layer_push(9, 0);
            if (a->anim->clump != 0)
                RpClumpForAllAtomics(a->anim->clump, actor_atomic_preinstance_cb, 0);
            *(unsigned int *)(d + 8) &= ~KIND_DATA_INSTANCE;
            mem_layer_pop(9);
        }
        fade = ACTOR_TINT_AMOUNT(a);
        if (pass == 2) {
            if (fade > 0.0f || a->fx_mode == 2)
                goto draw;
        } else if (pass == 3) {
            if (fade > 0.0f && fade < 1.0f && a->fx_mode != 2)
                goto draw;
        } else if (pass == 0) {
            if ((a->class_flags & ACTOR_CLASS_KEEP_BLEND) != 0) {
                a->flags |= ACTOR_FLAG_NEAR_CAMERA;
            } else if (actor_near_camera(a) != 0) {
                a->flags |= ACTOR_FLAG_NEAR_CAMERA;
            } else if (fade <= 0.0f) {
                goto draw;
            }
        } else {
            /* pass 1 (and any other pass): the actor marked near-camera, or one with an attached
             * child, while it is not fading (verified: the words at +0x218 test first_child as well) */
            if (a->kind != KIND_PLAYER
                && ((a->flags & ACTOR_FLAG_NEAR_CAMERA) != 0 || a->first_child != 0)
                && fade <= 0.0f)
                goto draw;
        }
        goto next;

    draw:
        if (a->attach != 0)
            goto next;
        if (a->anim == 0 || a->anim->clump == 0)
            goto next;
        if ((a->flags & ACTOR_FLAG_HIDDEN) != 0)
            goto next;
        if ((a->flags & ACTOR_FLAG_HIDDEN_BOTH) == ACTOR_FLAG_HIDDEN_BOTH)
            goto next;
        if (a->kind == KIND_PLAYER && scope_view_active != 0)
            goto next;
        if (camera != -1) {
            if (ACTOR_WORLD_SECTION(a) == -1)
                goto next;
            if (section_visible(ACTOR_WORLD_SECTION(a)))
                goto visible;
            if (a->kind == KIND_DOOR || a->kind == KIND_DOOR_LIKE) {
                /* the door's own section (actor +0x1a0) and its two other section indices (open: +0x1bc, +0x1c0) */
                if (section_visible(*(int *)(d + 0x38)))
                    goto visible;
                if (*(int *)(d + 0x54) != -1 && section_visible(*(int *)(d + 0x54)))
                    goto visible;
                if (*(int *)(d + 0x58) != -1 && section_visible(*(int *)(d + 0x58)))
                    goto visible;
            }
            goto next;
        }

    visible:
        if (pass == 1 && (a->class_flags & ACTOR_CLASS_KEEP_BLEND) == 0) {
            RwRenderStateSet(rwRENDERSTATESRCBLEND, rwBLENDONE);
            RwRenderStateSet(rwRENDERSTATEDESTBLEND, rwBLENDONE);
            RwRenderStateSet(rwRENDERSTATECULLMODE, rwCULLMODECULLBACK);
            RwRenderStateSet(rwRENDERSTATEZWRITEENABLE, 0);
        }
        if (pass == 3)
            gs_reg_set(2, ((unsigned int)(fade * 128.1f) << 24) | 0x21);
        if (a->kind == KIND_GIB)
            RpMaterialSetTexture(model_first_material(a->anim->clump), *(void **)GIB_DATA(a)->material);
        actor_draw(a, pass);
        if (pass == 3 || (pass == 1 && (a->class_flags & ACTOR_CLASS_KEEP_BLEND) == 0)) {
            RwRenderStateSet(rwRENDERSTATESRCBLEND, rwBLENDSRCALPHA);
            RwRenderStateSet(rwRENDERSTATEDESTBLEND, rwBLENDINVSRCALPHA);
            RwRenderStateSet(rwRENDERSTATECULLMODE, rwCULLMODECULLNONE);
            RwRenderStateSet(rwRENDERSTATEZWRITEENABLE, 1);
        }

    next:
        p++;
    }
    if (pass == 2) {
        wave_draw_all();
        shield_flash_animate();
        capture_end();
    }
}
