/* actor_draw 0x18eb30: byte for byte the original's (match_check.py: MATCH, 2026-12-23, since its colours and
 * matrices sit in blocks of their own, the armour test puts the health fraction first, and the child loop reads the
 * actor's kind before it sets the tint, and it is built as C++).
 * Draws one actor for one pass of actor_draw_pass. Hidden actors and the trigger and node-line kinds return at once,
 * and so does one whose flags2 word says it is never drawn. In pass 0 an actor whose flags2 bit 0x80 asks for it
 * gets the red lock marker (its alpha the health fraction) unless a scope view is up. The pass gate follows: pass 0
 * draws the actors NOT marked near the camera, pass 1 the marked ones, and passes 2 and 3 every actor. A per-frame
 * debug cube (flag 0x200, or the debug global) is drawn in a colour made from the kind's bits, then the flag is
 * cleared. The draw then needs an animation, a clump and the pass gate. An actor with flag 8 gives its clump's frame
 * the matrix (the model group's axis matrix times the actor's world matrix, or the joint's when it is attached) and
 * draws nothing here. Every other actor's draw needs its box centre in view: the sphere test runs unless the kind
 * data's bit 1 says always, and a dead type-4 actor passes the kind's type; game state 23's type 4 takes a fixed
 * point instead of the transformed box centre. The drawn flag 0x400 is then set and the actor's ambience applied,
 * the clump is drawn at the same matrix turned by the model group's axis matrix and scaled by the model scale, after
 * its lights are chosen; kinds 26 and 54 set the GS ALPHA register around it and kind data bit 0 sets render state
 * 20 to 2 around it. Last, if the drawn flag is set the children are walked: each takes the actor's tint, has its
 * near-camera mark set or cleared for this pass, and is drawn recursively. The order, the constants and the offsets
 * are the words' (verified); the roles are inferred. */
#define BUILT_AS_CXX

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

typedef struct { RwV3d v; float unused; } __attribute__((aligned(16))) PaddedVec;

static __inline__ void v3_copy(RwV3d *o, RwV3d *v)
{
    o->x = v->x;
    o->y = v->y;
    o->z = v->z;
}

static __inline__ void v3_scale(RwV3d *o, RwV3d *v, float k)
{
    float x = k * v->x, y = k * v->y, z = k * v->z;

    o->x = x;
    o->y = y;
    o->z = z;
}

static __inline__ void v3_add(RwV3d *o, RwV3d *a, RwV3d *b)
{
    float x = a->x + b->x, y = a->y + b->y, z = a->z + b->z;

    o->x = x;
    o->y = y;
    o->z = z;
}

/* o = v turned by m: x times the right row of m plus y times its up row plus z times its at row. */
static __inline__ void v3_rotate(RwV3d *o, RwV3d *v, RwMatrix *m)
{
    RwV3d sum2, sum1, a, b, c;

    v3_scale(&a, &m->right, v->x);
    v3_scale(&b, &m->up, v->y);
    v3_add(&sum1, &a, &b);
    v3_scale(&c, &m->at, v->z);
    v3_add(&sum2, &sum1, &c);
    v3_copy(o, &sum2);
}

/* o = v turned by m, plus the position of m. */
static __inline__ void v3_transform(RwV3d *o, RwV3d *v, RwMatrix *m)
{
    RwV3d sum3, sum2, sum1, a, b, c;

    v3_scale(&a, &m->right, v->x);
    v3_scale(&b, &m->up, v->y);
    v3_add(&sum1, &a, &b);
    v3_scale(&c, &m->at, v->z);
    v3_add(&sum2, &sum1, &c);
    v3_add(&sum3, &sum2, &m->pos);
    v3_copy(o, &sum3);
}

/* r = the rows of a through b: three turned rows and the moved position row. */
static __inline__ void pose_compose(RwMatrix *r, RwMatrix *a, RwMatrix *b)
{
    { v3_rotate(&r->right, &a->right, b); }
    { v3_rotate(&r->up, &a->up, b); }
    { v3_rotate(&r->at, &a->at, b); }
    { v3_transform(&r->pos, &a->pos, b); }
}

/* The same, then RenderWare's update of the matrix's flags. */
static __inline__ void compose_and_update(RwMatrix *r, RwMatrix *a, RwMatrix *b)
{
    pose_compose(r, a, b);
    RwMatrixUpdate(r);
}

/* A matrix copied 64 bits at a time (verified: the copy's ld and sd). */
typedef struct { long words[8]; } __attribute__((aligned(16))) AlignedMatrix;

/* The actor's model scale on all three axes. */
static __inline__ RwV3d scale_of(Actor *actor)
{
    RwV3d r = {0.0f, 0.0f, 0.0f};

    r.x = actor->model_scale;
    r.y = actor->model_scale;
    r.z = actor->model_scale;
    return r;
}

/* The kind's data block at actor +0x168, only the word this function reads. */
typedef struct DrawData {
    int unknown_00[2];           /* +0x00 the block's model and world section words; actor_draw does not read them here
                                  * (verified) */
    unsigned int draw_flags;     /* +0x08 KIND_DATA_ words */
} DrawData;

#define POSITION(a) ((a)->attach ? actor_target_position((a)->attach) : &(a)->pos)
#define MATRIX(a) ((a)->attach ? path_point_position((a)->attach) : (void *)&(a)->right)

void actor_draw(Actor *actor, int pass)
{
    DrawData *data = (DrawData *)ACTOR_DATA(actor);

    if (actor->flags & 1)
        return;
    if (actor->kind == KIND_CAMERA)
        return;
    if (actor->kind == KIND_AREA)
        return;
    if (actor->flags2 & ACTOR2_NEVER_DRAWN)
        return;
    {
        int gate;
        int ghost;

        if (pass == 0 && (actor->flags2 & ACTOR2_LOCK_MARKER)) {
            RwRGBA colour __attribute__((aligned(16)));

            colour.red = 255;
            colour.blue = 0;
            colour.green = 0;
            if (ACTOR_ARMOR(actor) && ACTOR_ARMOR(actor)->max_health)
                colour.alpha = (int)((float)ACTOR_HEALTH(actor) * 255.0f / (float)ACTOR_ARMOR(actor)->max_health);
            else
                colour.alpha = 255;
            lock_marker_set(actor, (unsigned char *)&colour, !(scope_view_active | player_scope_pending_end), actor->bounding_radius, 30.0f);
        }
        switch (pass) {
        case 0:
            gate = !(actor->flags & ACTOR_FLAG_NEAR);
            break;
        case 1:
            gate = actor->flags & ACTOR_FLAG_NEAR;
            break;
        default:
            gate = 1;
            break;
        }
        ghost = pass == 1 && gate && !(actor->class_flags & ACTOR_CLASS_KEEP_BLEND);
        if ((actor->flags & ACTOR_FLAG_DEBUG_BOX) || actor_draw_debug_cubes) {
            RwRGBA colour __attribute__((aligned(16)));
            RwRGBA bits __attribute__((aligned(16)));
            int kind;

            memset(&bits, 0, 4);
            kind = actor->kind;
            bits.alpha = 255;
            bits.red = -(kind & 1);
            bits.green = -(kind & 2);
            bits.blue = -(kind & 4);
            colour = bits;
            if (kind & 8)
                colour.blue >>= 1;
            if (kind & 0x10)
                colour.green >>= 1;
            if (kind & 0x20)
                colour.red >>= 1;
            debug_draw_cube(POSITION(actor), (unsigned char *)&colour, 1.0f);
            actor->flags &= 0xfffffdff;
        }
        if (actor->anim && gate && actor->anim->clump) {
            if (!(actor->flags & ACTOR_FLAG_MODEL_FRAME)) {
                PaddedVec centre;

                if (game_state == 23 && actor->type == 4)
                    {
                    centre.v.x = 258.53f;
                    centre.v.y = 256.0f;
                    centre.v.z = 301.67f;
                } else {
                    { v3_transform(&centre.v, (RwV3d *)&actor->box_centre_x, (RwMatrix *)MATRIX(actor)); }
                }
                {
                    int dead = ACTOR_HEALTH(actor) <= 0 && actor->type == 4;

                    if ((data->draw_flags & KIND_DATA_NO_CULL)
                        || camera_sphere_visible(&game_camera, &centre.v, dead ? actor->type : 0, actor->bounding_radius)) {
                        AlignedMatrix place;
                        RwMatrix turned;
                        RwMatrix pose;
                        void *clump;
                        void *saved;

                        actor->flags |= ACTOR_FLAG_DRAWN;
                        actor_apply_ambience(actor);
                        place = *(AlignedMatrix *)MATRIX(actor);
                        matrix_copy(&turned, (RwMatrix *)&place);
                        if (actor->model != 0) {
                            compose_and_update(&pose, (RwMatrix *)(model_records + actor->model)->frame, &turned);
                        } else {
                            frame_copy_matrix(&pose, &turned);
                        }
                        actor_select_lights(actor);
                        RwRenderStateSet(rwRENDERSTATECULLMODE, rwCULLMODECULLNONE);
                        if (actor->kind == KIND_MUZZLE_FLASH || actor->kind == KIND_IRIS_DOOR) {
                            RwRenderStateSet(rwRENDERSTATECULLMODE, rwCULLMODECULLBACK);
                            gs_reg_set(1, 0);
                        }
                        if (data->draw_flags & KIND_DATA_STATE_20)
                            RwRenderStateSet(rwRENDERSTATECULLMODE, rwCULLMODECULLBACK);
                        clump = actor->anim->clump;
                        if (pass == 2 && actor->fx_mode != pass) {
                            saved = actor_fx_pipeline_save(clump);
                            actor_fx_pipeline_set(clump, ACTOR_FIELD(actor, float, 0x2ac), ACTOR_FIELD(actor, int, 0x2a8));
                        }
                        if ((double)actor->model_scale > 1e-6) {
                            RwV3d scale = scale_of(actor);

                            RwMatrixScale(&pose, &scale, 1);
                        }
                        model_render(&pose, clump, 1);
                        if (pass == 2 && actor->fx_mode != pass)
                            actor_fx_pipeline_restore(clump, saved);
                        if (data->draw_flags & KIND_DATA_STATE_20)
                            RwRenderStateSet(rwRENDERSTATECULLMODE, rwCULLMODECULLNONE);
                        if (actor->kind == KIND_MUZZLE_FLASH || actor->kind == KIND_IRIS_DOOR) {
                            gs_reg_set(1, 1);
                            RwRenderStateSet(rwRENDERSTATECULLMODE, rwCULLMODECULLNONE);
                        }
                    }
                }
            } else {
                AlignedMatrix place;
                RwMatrix turned;
                RwMatrix pose;

                place = *(AlignedMatrix *)MATRIX(actor);
                matrix_copy(&turned, (RwMatrix *)&place);
                if (actor->model != 0) {
                    compose_and_update(&pose, (RwMatrix *)(model_records + actor->model)->frame, &turned);
                } else {
                    frame_copy_matrix(&pose, &turned);
                }
                if ((double)actor->model_scale > 1e-6) {
                    RwV3d scale = scale_of(actor);

                    RwMatrixScale(&pose, &scale, 1);
                }
                RwFrameTransform(((RpClump *)actor->anim->clump)->frame, &pose, 0);
            }
        }
        if (!(actor->flags & ACTOR_FLAG_DRAWN)) {
            actor->flags2 &= 0x7fffffff;
        } else {
            Actor *child;

            actor->flags2 |= ACTOR2_CHILDREN_DRAWN;
            for (child = actor->first_child; child; child = child->next_child) {
                int own = actor->kind;

                child->tint = actor->tint;
                if (own != KIND_PLAYER) {
                    if (ghost || (child->class_flags & ACTOR_CLASS_KEEP_BLEND))
                        child->flags |= ACTOR_FLAG_NEAR;
                } else {
                    child->flags &= 0xfbffffff;
                }
                actor_draw(child, pass);
                if (pass == 1)
                    child->flags &= 0xfbffffff;
            }
        }
    }
}
