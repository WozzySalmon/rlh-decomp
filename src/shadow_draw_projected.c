/* shadow_draw_projected 0x153ca8: byte for byte the original's (match_check.py: MATCH, 2026-12-23, since its points
 * are 16-byte vectors with blocks of their own, the box, sphere and vectors start as empty structures (the memset
 * calls), and the box is made by do-while macros, and it is built as C++).
 * Draws the player's projected shadow for one frame. The shadow follows one light actor (the shadow entry's +4, with
 * its weight at +8): when no light is remembered the player's best light is taken (the call returns when he has
 * none), and while the remembered light is neither of the player's two current ones (+0x1fc the best, +0x200 the
 * second) and further than 5 across the floor, the shadow moves to the best light, or to the second when the best is
 * within 5; it takes that distance / 5 as its weight (held to at least 0.1) but only takes the new light when that
 * ratio is above one half. The strength it hands the shadow's pipeline (shadow_state's +0x78) is 135 while the light
 * is within three quarters of 5 x the weight (a weight above 1 held to 1), then falls as 1 - u squared over the last
 * quarter, and is 0 beyond. The raster's eye stands on the floor in the light's direction, the reach (5 at most)
 * away, 4 above the player's middle, and looks at that middle; the box of world triangles that receive the shadow is
 * the middle's radius, stretched 3 along the direction the last camera pass looked. Then the world's triangles in
 * the box are gathered, the shadow camera is aimed, the game camera's update is ended, the silhouette and the two
 * blur passes are drawn, the game camera is begun again and the shadow is blended, and the frame's projected-shadow
 * count is raised. Claims: the numbers, the order of the stores and the calls, and every branch are verified from
 * the disassembly; what a light is and what the strength and the weight mean are inferred from the port's shadow
 * notes. Every arm is written out; the replays reach all but these: the player's own attachment lookups (he wears
 * none in them, where the lights' do run), the weight's 0.1 floor, the strength held at 135 where 1 - u squared
 * would exceed 1, the skip of an unloaded world section, and the box's y axis growing downwards along the stretch. */
#define BUILT_AS_CXX
#include "shadow.h"
#include "world.h"
#include "camera.h"
#include "maths.h"

#define SHADOW_REACH 5.0f        /* the furthest a light is followed (verified: the 0x40a0 constant) */
#define SHADOW_EYE_RISE 4.0f     /* the eye's height above the player's middle (verified: the 0x4080 constant) */
#define SHADOW_STRETCH 3.0f      /* how far the box reaches along the last look direction (verified: the 0x4040 constant) */
#define SHADOW_FULL 135.0f       /* the full strength (verified: the 0x4307 constant) */

/* A vector as the original keeps one: 16 bytes, the last word unused (inferred: the frame's slots, the actor's fields). */
typedef struct { RwV3d v; float unused; } __attribute__((aligned(16))) PaddedVec;

/* The words this reads of the shadowed actor's data block (actor +0x168). */
typedef struct ShadowedData {
    char unknown_00[4];          /* +0x00 not read here (verified) */
    int section;                 /* +0x04 the world section it is in, -1 for none */
    char unknown_08[0x8c];       /* +0x08..+0x93 the kind's data words; not read here (verified) */
    Actor *best_light;           /* +0x94 the best of its lights (actor_select_lights) */
    Actor *second_light;         /* +0x98 the next best */
} ShadowedData;

/* Where an actor is: the point it is attached at, else its own position. */
#define POSITION(a) ((a)->attach ? actor_target_position((a)->attach) : &(a)->pos)

#define SMALLER(a, b) ((a) < (b) ? (a) : (b))
#define LARGER(a, b) ((a) > (b) ? (a) : (b))

static __inline__ void copy_vec3(RwV3d *dst, RwV3d *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

static __inline__ void add_vec3(RwV3d *dst, RwV3d *a, RwV3d *b)
{
    float x = a->x + b->x;
    float y = a->y + b->y;
    float z = a->z + b->z;

    dst->x = x;
    dst->y = y;
    dst->z = z;
}

static __inline__ void sub_vec3(RwV3d *dst, RwV3d *a, RwV3d *b)
{
    float x = a->x - b->x;
    float y = a->y - b->y;
    float z = a->z - b->z;

    dst->x = x;
    dst->y = y;
    dst->z = z;
}

static __inline__ void scale_vec3(RwV3d *dst, RwV3d *v, float k)
{
    float x = v->x * k;
    float y = v->y * k;
    float z = v->z * k;

    dst->x = x;
    dst->y = y;
    dst->z = z;
}

/* Whole-vector steps (macros: each one's do-while shows in the code's order). */
#define ADD_VECTORS(o, a, b) \
    do { \
        add_vec3(o, a, b); \
    } while (0)
#define SUB_VECTORS(o, a, b) \
    do { \
        sub_vec3(o, a, b); \
    } while (0)
#define SCALE_VECTOR(o, v, k) \
    do { \
        (o).x = (v).x * (k); \
        (o).y = (v).y * (k); \
        (o).z = (v).z * (k); \
    } while (0)

void shadow_draw_projected(Actor *actor, int slot)
{
    ShadowedData *d = (ShadowedData *)ACTOR_DATA(actor);
    Actor *best;
    Actor *second;
    Actor *light;
    PaddedVec centre;
    PaddedVec eye;
    PaddedVec foot;
    PaddedVec light_pos;
    float distance;

    copy_vec3(&centre.v, POSITION(actor));
    centre.v.y += actor->height * 0.5f;
    copy_vec3(&eye.v, &centre.v);
    best = d->best_light;
    second = d->second_light;
    ShadowSlot *s = &shadow_slots[slot];
    light = s->light;
    if (!light) {
        if (!best)
            return;
        light = best;
        s->light = best;
        s->weight = 1.0f;
    }
    copy_vec3(&foot.v, POSITION(actor));
    copy_vec3(&light_pos.v, POSITION(light));
    foot.v.y = light_pos.v.y = 0.0f;
    {
        PaddedVec p;
        PaddedVec q;

        copy_vec3(&p.v, &foot.v);
        copy_vec3(&q.v, &light_pos.v);
        distance = vec3_distance_inline(&p.v, &q.v);
    }
    if (best && light != best && light != second && distance > SHADOW_REACH) {
        PaddedVec other;
        float reach;

        copy_vec3(&other.v, POSITION(best));
        other.v.y = 0.0f;
        {
            PaddedVec p;
            PaddedVec q;

            copy_vec3(&p.v, &foot.v);
            copy_vec3(&q.v, &other.v);
            reach = vec3_distance_inline(&p.v, &q.v);
        }
        if (reach < SHADOW_REACH && second) {
            copy_vec3(&other.v, POSITION(second));
            best = second;
            other.v.y = 0.0f;
            {
                PaddedVec p;
                PaddedVec q;

                copy_vec3(&p.v, &foot.v);
                copy_vec3(&q.v, &other.v);
                reach = vec3_distance_inline(&p.v, &q.v);
            }
        }
        if (reach / SHADOW_REACH > 0.5f) {
            {
                ShadowSlot *s = &shadow_slots[slot];
                s->weight = LARGER(reach / SHADOW_REACH, 0.1f);
            }
            {
                ShadowSlot *s = &shadow_slots[slot];
                s->light = best;
            }
            copy_vec3(&light_pos.v, &other.v);
            distance = reach;
        }
    }
    {
        PaddedVec way;
        float full;

        sub_vec3(&way.v, &light_pos.v, &foot.v);
        vec3_normalize_inline(&way.v);
        scale_vec3(&way.v, &way.v, SMALLER(distance, SHADOW_REACH));
        add_vec3(&way.v, &way.v, &foot.v);
        ShadowSlot *s = &shadow_slots[slot];
        full = s->weight * SHADOW_REACH;
        if (distance < full * 0.75f) {
            shadow_state.strength = SHADOW_FULL;
            {
                float weight = s->weight;
                float held;

                if (weight > 1.0f)
                    held = 1.0f;
                else
                    held = weight;
                s->weight = held;
            }
        } else if (distance <= full) {
            float u = (distance - full * 0.75f) / (full * 0.25f);
            float k = 1.0f - u * u;

            shadow_state.strength = k > 1.0f ? SHADOW_FULL : k * SHADOW_FULL;
        } else {
            shadow_state.strength = 0.0f;
        }
        eye.v.x = way.v.x;
        eye.v.y += SHADOW_EYE_RISE;
        eye.v.z = way.v.z;
        RwBBox box __attribute__((aligned(16))) = {};
        RwSphere sphere __attribute__((aligned(16))) = {};
        sphere.center.x = 0.0f;
        sphere.center.y = actor->height * 0.5f;
        sphere.radius = actor->bounding_radius;
        RwV3d extent __attribute__((aligned(16))) = {};

        extent.x = extent.y = extent.z = sphere.radius;
        ADD_VECTORS(&box.sup, &centre.v, &extent);
        SUB_VECTORS(&box.inf, &centre.v, &extent);
        {
            RwV3d look __attribute__((aligned(16))) = {};
            RwV3d stretch __attribute__((aligned(16))) = {};

            look = shadow_state.look_at;
            SCALE_VECTOR(stretch, look, SHADOW_STRETCH);
            if (stretch.x > 0.0f)
                box.sup.x += stretch.x;
            else
                box.inf.x += stretch.x;
            if (stretch.y > 0.0f)
                box.sup.y += stretch.y;
            else
                box.inf.y += stretch.y;
            if (stretch.z > 0.0f)
                box.sup.z += stretch.z;
            else
                box.inf.z += stretch.z;
        }
        if (d->section != -1 && world_sections[d->section].loaded)
            shadow_project_onto_world(world_sections[d->section].world, (float *)&box);
    }
    shadow_camera_look_along(&eye.v, &centre.v);
    shadow_camera_set_origin(&centre.v);
    shadow_camera_set_range(actor->bounding_radius);
    RwCameraEndUpdate(game_view);
    shadow_render_actor_silhouette(actor);
    shadow_render_blur_pass_first();
    shadow_render_blur_pass_second();
    RwCameraBeginUpdate(game_view);
    shadow_blend_projected();
    shadow_count_reset++;
}
