/* actor_draw 0x18eb30: draws one actor for one pass of actor_draw_pass.
 * Hidden actors and the trigger and node-line kinds return at once, and so
 * does one whose flags2 word says it is never drawn. In pass 0 an actor
 * whose flags2 bit 0x80 asks for it gets the red lock marker (its alpha the
 * health fraction) unless a scope view is up. The pass gate follows: pass 0
 * draws the actors NOT marked near the camera, pass 1 the marked ones, and
 * passes 2 and 3 every actor. A per-frame debug cube (flag 0x200, or the
 * debug global) is drawn in a colour made from the kind's bits, then the
 * flag is cleared. The draw then needs an animation, a clump and the pass
 * gate. An actor with flag 8 gives its clump's frame the matrix (the model
 * group's axis matrix times the actor's world matrix, or the joint's when
 * it is attached) and draws nothing here. Every other actor's draw needs its
 * box centre in view: the sphere test runs unless the kind data's bit 1 says
 * always, and a dead type-4 actor passes the kind's type; game state 23's
 * type 4 takes a fixed point instead of the transformed box centre. The
 * drawn flag 0x400 is then set and the actor's ambience applied, the clump
 * is drawn at the same matrix turned by the model group's axis matrix and
 * scaled by the model scale, after its lights are chosen; kinds 26 and 54
 * set the GS ALPHA register around it and kind data bit 0 sets render state
 * 20 to 2 around it. Last, if the drawn flag is set the children are walked:
 * each takes the actor's tint, has its near-camera mark set or cleared for
 * this pass, and is drawn recursively. The order, the constants and the
 * offsets are the words' (verified); the roles are inferred. */

#include "actor.h"
#include "actor_kind.h"
#include "actor_update.h"
#include "attach.h"
#include "camera.h"
#include "hud.h"
#include "joint_pose.h"
#include "level.h"
#include "light.h"
#include "maths.h"
#include "model.h"
#include "npc.h"
#include "player.h"
#include "renderware.h"
#include "screen.h"
#include "system.h"
#include "weapon.h"

/* the original reaches these gp-relative: this file's own data (OWN; scripts/own_fix.py, 2026-11-21) */
OWN(0x410118, int actor_draw_debug_cubes);


/* Actor flags (+0x08) this function reads and writes. */
#define ACTOR_FLAG_MODEL_FRAME 0x8u   /* give the clump's frame the matrix instead of drawing (inferred: the branch) */
#define ACTOR_FLAG_DEBUG_BOX 0x200u   /* draw the kind-coloured target cube this frame, then clear it (inferred: the only use) */
#define ACTOR_FLAG_DRAWN 0x400u       /* passed the visibility test this frame; the children are drawn only while it is set (inferred: actor_tick clears it each update) */
#define ACTOR_FLAG_NEAR 0x4000000u    /* marked near the camera (actor_draw_pass; verified there) */

/* Actor flags2 (+0x0c) this function reads and writes. */
#define ACTOR2_NEVER_DRAWN 0x1u              /* not drawn at all (inferred: the first test) */
#define ACTOR2_LOCK_MARKER 0x80u             /* pass 0 draws the red lock marker (inferred: the test) */
#define ACTOR2_CHILDREN_DRAWN 0x80000000u    /* the children were drawn on the last draw (inferred: set and cleared here) */

/* The actor class flag (+0x104) that keeps the normal blend (actor_draw_pass; verified there). */
#define ACTOR_CLASS_KEEP_BLEND 0x40u

/* The kind data's word at +8: bit 0 sets render state 20 to 2 around the
 * draw and bit 1 makes the camera test unnecessary (inferred from their
 * only uses here). */
#define KIND_DATA_STATE_20 0x1u
#define KIND_DATA_NO_CULL 0x2u

/* A kind's own record, from actor +0x168 on. */
#define KIND_DATA(actor) ACTOR_DATA(actor)

/* The lock marker's alpha when there is no armour or no maximum. */
#define HEALTH_ALPHA_FULL 255

/* RenderWare's RwMatrixMultiply as the original writes it out (verified: each
 * row of the product is a row of `left` dotted with the right matrix's right,
 * up and at rows; the position row adds the right matrix's position; the
 * fourth word of each row is left alone). */
static void actor_draw_matrix_multiply(RwMatrix *dst, const RwMatrix *left, const RwMatrix *right)
{
    dst->right.x = left->right.x * right->right.x + left->right.y * right->up.x + left->right.z * right->at.x;
    dst->right.y = left->right.x * right->right.y + left->right.y * right->up.y + left->right.z * right->at.y;
    dst->right.z = left->right.x * right->right.z + left->right.y * right->up.z + left->right.z * right->at.z;
    dst->up.x = left->up.x * right->right.x + left->up.y * right->up.x + left->up.z * right->at.x;
    dst->up.y = left->up.x * right->right.y + left->up.y * right->up.y + left->up.z * right->at.y;
    dst->up.z = left->up.x * right->right.z + left->up.y * right->up.z + left->up.z * right->at.z;
    dst->at.x = left->at.x * right->right.x + left->at.y * right->up.x + left->at.z * right->at.x;
    dst->at.y = left->at.x * right->right.y + left->at.y * right->up.y + left->at.z * right->at.y;
    dst->at.z = left->at.x * right->right.z + left->at.y * right->up.z + left->at.z * right->at.z;
    dst->pos.x = left->pos.x * right->right.x + left->pos.y * right->up.x + left->pos.z * right->at.x + right->pos.x;
    dst->pos.y = left->pos.x * right->right.y + left->pos.y * right->up.y + left->pos.z * right->at.y + right->pos.y;
    dst->pos.z = left->pos.x * right->right.z + left->pos.y * right->up.z + left->pos.z * right->at.z + right->pos.z;
}

/* The matrix the actor is drawn at: the matrix of the joint it is attached
 * to, else its own (verified: the words take actor+0x60 in the else arm). */
static RwMatrix *actor_draw_matrix(Actor *actor)
{
    return actor->attach != 0 ? path_point_position(actor->attach) : (RwMatrix *)&actor->right;
}

/* The model group's axis matrix scaled by the actor's model scale (see
 * actor.h and npc.h for the record). */
static void actor_draw_model_scale(RwMatrix *m, float scale)
{
    RwV3d axis;

    axis.x = scale;
    axis.y = scale;
    axis.z = scale;
    RwMatrixScale(m, &axis, 1);
}

void actor_draw(Actor *actor, int pass)
{
    char *kind_data = KIND_DATA(actor);
    unsigned char colour[4];
    unsigned char cube_colour[4];
    RwMatrix src;
    RwMatrix dst;
    RwV3d centre;
    RwMatrix *m;
    Actor *child;
    void *clump;
    void *pipeline_word;
    int ghost;
    int draw_gate;
    int dead_type_4;
    int i;

    if ((actor->flags & 0x1u) != 0)
        return;
    if (actor->kind == KIND_CAMERA || actor->kind == KIND_AREA)
        return;   /* the node-line and trigger kinds are not drawn */
    if ((actor->flags2 & ACTOR2_NEVER_DRAWN) != 0)
        return;

    /* The lock marker: pass 0 only, on request, and not while a scope view is up. */
    if (pass == 0 && (actor->flags2 & ACTOR2_LOCK_MARKER) != 0) {
        colour[0] = 255;
        colour[1] = 0;
        colour[2] = 0;
        if (ACTOR_ARMOR(actor) == 0 || ACTOR_ARMOR(actor)->max_health == 0) {
            colour[3] = HEALTH_ALPHA_FULL;
        } else {
            colour[3] = (unsigned char)(int)((float)ACTOR_HEALTH(actor) * 255.0f
                                             / (float)ACTOR_ARMOR(actor)->max_health);
        }
        lock_marker_set(actor, colour,
                        scope_view_active == 0 && player_scope_pending_end == 0,
                        actor->bounding_radius, 30.0f);
    }

    /* The pass gate. */
    if (pass == 0)
        draw_gate = (actor->flags & ACTOR_FLAG_NEAR) == 0;
    else if (pass == 1)
        draw_gate = (actor->flags & ACTOR_FLAG_NEAR) != 0;
    else
        draw_gate = 1;

    /* Pass 1's additive ghost: marked near and not keeping the blend. */
    ghost = pass == 1 && draw_gate && (actor->class_flags & ACTOR_CLASS_KEEP_BLEND) == 0;

    /* The debug cube: on request, or for every actor when the debug global is set. */
    if ((actor->flags & ACTOR_FLAG_DEBUG_BOX) != 0 || actor_draw_debug_cubes != 0) {
        cube_colour[0] = 0;
        cube_colour[1] = 0;
        cube_colour[2] = 0;
        cube_colour[3] = 255;
        cube_colour[0] = (unsigned char)-(actor->kind & 1);
        cube_colour[1] = (unsigned char)-(actor->kind & 2);
        cube_colour[2] = (unsigned char)-(actor->kind & 4);
        if ((actor->kind & 8) != 0)
            cube_colour[2] >>= 1;
        if ((actor->kind & 0x10) != 0)
            cube_colour[1] >>= 1;
        if ((actor->kind & 0x20) != 0)
            cube_colour[0] >>= 1;
        for (i = 0; i < 4; i++)
            colour[i] = cube_colour[i];
        debug_draw_cube(actor->attach != 0 ? actor_target_position(actor->attach) : &actor->pos,
                        colour, 1.0f);
        actor->flags &= ~ACTOR_FLAG_DEBUG_BOX;
    }

    if (actor->anim == 0)
        goto tail;
    if (draw_gate == 0)
        goto tail;
    if (actor->anim->clump == 0)
        goto tail;

    if ((actor->flags & ACTOR_FLAG_MODEL_FRAME) != 0) {
        /* The clump's frame takes the matrix; nothing is drawn in this pass. */
        matrix_copy(&src, actor_draw_matrix(actor));
        if (actor->model != 0) {
            actor_draw_matrix_multiply(&dst, &held_frames[actor->model].matrix, &src);
            RwMatrixUpdate(&dst);
        } else {
            frame_copy_matrix(&dst, &src);
        }
        if (actor->model_scale > 0.000001)
            actor_draw_model_scale(&dst, actor->model_scale);
        RwFrameTransform(((RpClump *)actor->anim->clump)->frame, &dst, 0);
        goto tail;
    }

    /* The box centre in world space, or the fixed point of game state 23's type 4. */
    if (game_state == 23 && actor->type == 4) {
        centre.x = 258.53f;
        centre.y = 256.0f;
        centre.z = 301.67f;
    } else {
        float bx = actor->box_centre_x;
        float by = actor->field_124;
        float bz = actor->box_centre_z;

        m = actor_draw_matrix(actor);
        centre.x = bx * m->right.x + by * m->up.x + bz * m->at.x + m->pos.x;
        centre.y = bx * m->right.y + by * m->up.y + bz * m->at.y + m->pos.y;
        centre.z = bx * m->right.z + by * m->up.z + bz * m->at.z + m->pos.z;
    }

    dead_type_4 = ACTOR_HEALTH(actor) <= 0 && actor->type == 4;
    if ((*(unsigned int *)(kind_data + 8) & KIND_DATA_NO_CULL) == 0
        && camera_sphere_visible(&game_camera, &centre, dead_type_4 ? actor->type : 0,
                                 actor->bounding_radius) == 0)
        goto tail;

    actor->flags |= ACTOR_FLAG_DRAWN;
    actor_apply_ambience(actor);

    /* The model group's axis matrix times the actor's world matrix; the
     * actor's own matrix when it has no model group. */
    matrix_copy(&src, actor_draw_matrix(actor));
    if (actor->model != 0) {
        actor_draw_matrix_multiply(&dst, &held_frames[actor->model].matrix, &src);
        RwMatrixUpdate(&dst);
    } else {
        frame_copy_matrix(&dst, &src);
    }

    actor_select_lights(actor);
    RwRenderStateSet(rwRENDERSTATECULLMODE, rwCULLMODECULLNONE);
    /* the Muzzle Flash and Iris Door draws bracket the GS ALPHA register and the cull mode */
    if (actor->kind == KIND_MUZZLE_FLASH || actor->kind == KIND_IRIS_DOOR) {
        RwRenderStateSet(rwRENDERSTATECULLMODE, rwCULLMODECULLBACK);
        gs_reg_set(1, 0);
    }
    if ((*(unsigned int *)(kind_data + 8) & KIND_DATA_STATE_20) != 0)
        RwRenderStateSet(rwRENDERSTATECULLMODE, rwCULLMODECULLBACK);

    clump = actor->anim->clump;
    if (pass == 2 && actor->fx_mode != pass) {
        pipeline_word = actor_fx_pipeline_save(clump);
        actor_fx_pipeline_set(clump, ACTOR_FIELD(actor, float, 0x2ac),
                              ACTOR_FIELD(actor, int, 0x2a8));
    }
    if (actor->model_scale > 0.000001)
        actor_draw_model_scale(&dst, actor->model_scale);
    model_render(&dst, clump, 1);
    if (pass == 2 && actor->fx_mode != pass)
        actor_fx_pipeline_restore(clump, pipeline_word);
    if ((*(unsigned int *)(kind_data + 8) & KIND_DATA_STATE_20) != 0)
        RwRenderStateSet(rwRENDERSTATECULLMODE, rwCULLMODECULLNONE);
    if (actor->kind == KIND_MUZZLE_FLASH || actor->kind == KIND_IRIS_DOOR) {
        gs_reg_set(1, 1);
        RwRenderStateSet(rwRENDERSTATECULLMODE, rwCULLMODECULLNONE);
    }

tail:
    if ((actor->flags & ACTOR_FLAG_DRAWN) == 0) {
        actor->flags2 &= ~ACTOR2_CHILDREN_DRAWN;
        return;
    }
    actor->flags2 |= ACTOR2_CHILDREN_DRAWN;
    for (child = actor->first_child; child != 0; child = child->next_child) {
        child->tint = actor->tint;
        if (actor->kind == KIND_PLAYER) {
            child->flags &= ~ACTOR_FLAG_NEAR;
        } else if (ghost) {
            child->flags |= ACTOR_FLAG_NEAR;
        } else if ((child->class_flags & ACTOR_CLASS_KEEP_BLEND) != 0) {
            child->flags |= ACTOR_FLAG_NEAR;
        }
        actor_draw(child, pass);
        if (pass == 1)
            child->flags &= ~ACTOR_FLAG_NEAR;
    }
}
