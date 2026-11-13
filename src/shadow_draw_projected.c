/* shadow_draw_projected 0x153ca8: draws the player's projected shadow for one frame. The shadow follows one light
 * actor (the shadow entry's +4, with its weight at +8): when no light is remembered the player's best light is taken
 * (the call returns when he has none), and while the remembered light is neither of the player's two current ones
 * (+0x1fc the best, +0x200 the second) and further than 5 across the floor, the shadow moves to the best light, or to
 * the second when the best is within 5; it takes that distance / 5 as its weight (held to at least 0.1) but only
 * takes the new light when that ratio is above one half. The strength it hands the shadow's pipeline
 * (shadow_state's +0x78) is 135 while the light is within three quarters of 5 x the weight (a weight above 1 held to
 * 1), then falls as 1 - u squared over the last quarter, and is 0 beyond. The raster's eye stands on the floor in the
 * light's direction, the reach (5 at most) away, 4 above the player's middle, and looks at that middle; the box of
 * world triangles that receive the shadow is the middle's radius, stretched 3 along the direction the last camera
 * pass looked. Then the world's triangles in the box are gathered, the shadow camera is aimed, the game camera's
 * update is ended, the silhouette and the two blur passes are drawn, the game camera is begun again and the shadow
 * is blended, and the frame's projected-shadow count is raised. Claims: the numbers, the order of the stores and the
 * calls, and every branch are verified from the disassembly; what a light is and what the strength and the weight
 * mean are inferred from the port's shadow notes. Every arm is written out; the replays reach all but these: the
 * player's own attachment lookups (he wears none in them, where the lights' do run), the weight's 0.1 floor, the
 * strength held at 135 where 1 - u squared would exceed 1, the skip of an unloaded world section, and the box's y
 * axis growing downwards along the stretch. */
#include "shadow.h"
#include "world.h"
#include "camera.h"

/* The player's two light actors, from actor_select_lights (0x129618): the best at +0x1fc and the second at +0x200,
 * which player.h covers with unknown_1fc (verified: this function loads both as Actor pointers; roles as the port's
 * shadow notes). */
#define ACTOR_BEST_LIGHT(a)   ACTOR_FIELD(a, Actor *, 0x1fc)
#define ACTOR_SECOND_LIGHT(a) ACTOR_FIELD(a, Actor *, 0x200)

#define SHADOW_REACH 5.0f        /* the furthest a light is followed (verified: the 0x40a0 constant) */
#define SHADOW_EYE_RISE 4.0f     /* the eye's height above the player's middle (verified: the 0x4080 constant) */
#define SHADOW_STRETCH 3.0f      /* how far the box reaches along the last look direction (verified: the 0x4040 constant) */
#define SHADOW_FULL 135.0f       /* the full strength (verified: the 0x4307 constant) */

/* Where an actor stands: its attachment's position when it has one, else its own (the original's shape, verified:
 * a load of +0xa4, a branch, and either actor_target_position or +0x90). */
static __inline__ RwV3d *actor_foot(Actor *actor)
{
    return actor->attach ? actor_target_position(actor->attach) : &actor->pos;
}

/* The distance of two points, taken on VU0 as the original takes it: both loaded, vsub.xyz, vmul.xyz,
 * vaddy/vaddz and vsqrt, the root read from Q (verified: the words at 0x190, 0x27c and 0x358). */
static __inline__ float floor_length(RwV3d *a, RwV3d *b)
{
    float t[4] __attribute__((aligned(16)));
    float u[4] __attribute__((aligned(16)));
    float r;

    t[0] = a->x; t[1] = a->y; t[2] = a->z;
    u[0] = b->x; u[1] = b->y; u[2] = b->z;
    __asm__ __volatile__(
        "lqc2 $vf4, 0(%1)\n\t"
        "lqc2 $vf5, 0(%2)\n\t"
        "vsub.xyz $vf5, $vf5, $vf4\n\t"
        "vmul.xyz $vf4, $vf5, $vf5\n\t"
        "vaddy.x $vf4, $vf4, $vf4\n\t"
        "vaddz.x $vf4, $vf4, $vf4\n\t"
        "vsqrt Q, $vf4x\n\t"
        "vwaitq\n\t"
        "cfc2 $8, $vi22\n\t"
        "mtc1 $8, %0"
        : "=f"(r)
        : "r"(t), "r"(u)
        : "$8", "memory");
    return r;
}

/* The distance across the floor of two points, each dropped to its (x, 0, z) first: the original copies both with
 * their height zeroed and calls the length above (verified: the stores at 0x12c to 0x18c). */
static __inline__ float floor_distance(RwV3d *a, RwV3d *b)
{
    RwV3d lo;
    RwV3d hi;

    lo.x = a->x; lo.y = 0.0f; lo.z = a->z;
    hi.x = b->x; hi.y = 0.0f; hi.z = b->z;
    return floor_length(&lo, &hi);
}

/* The direction across the floor, made a unit vector in place on VU0 (vrsqrt), as the original does it (verified:
 * the words at 0x444). */
static void flat_unit(RwV3d *v)
{
    __asm__ __volatile__(
        "lqc2 $vf5, 0(%0)\n\t"
        "vmul.xyz $vf4, $vf5, $vf5\n\t"
        "vaddy.x $vf4, $vf4, $vf4\n\t"
        "vaddz.x $vf4, $vf4, $vf4\n\t"
        "vrsqrt Q, $vf0w, $vf4x\n\t"
        "vwaitq\n\t"
        "vmulq.xyz $vf5, $vf5, Q\n\t"
        "vnop\n\t"
        "sqc2 $vf5, 0(%0)"
        : : "r"(v) : "memory");
}

void shadow_draw_projected(Actor *actor, int slot)
{
    Actor *light;
    Actor *best;
    Actor *second;
    RwV3d centre;
    RwV3d eye;
    RwV3d foot;
    RwV3d light_pos;
    RwV3d other_pos;
    RwV3d dir;
    RwV3d extent;
    RwV3d stretch;
    RwV3d *cand;
    RwBBox box;
    float half;
    float reach;
    float d;
    float full;
    float strength;
    int section;

    cand = actor_foot(actor);
    half = actor->height * 0.5f;
    centre.x = cand->x;
    centre.y = cand->y + half;
    centre.z = cand->z;
    eye = centre;

    best = ACTOR_BEST_LIGHT(actor);
    light = shadow_slots[slot].light;
    if (light == 0) {
        if (best == 0)
            return;
        light = best;
        shadow_slots[slot].light = best;
        shadow_slots[slot].weight = 1.0f;
    }
    /* Read here, below the block above, rather than beside the best light (verified by the DMA compare: the original
     * keeps the second light in s3, and RenderWare's RwCameraEndUpdate prologue saves s3 into stack a later im2d
     * vertex array leaves unwritten, so the word it sends is that light; read earlier, the compiler kept the address
     * of a local in s3 and the same packet word was a stack address). The value read is the same either way. */
    second = ACTOR_SECOND_LIGHT(actor);
    foot = *actor_foot(actor);
    foot.y = 0.0f;
    light_pos = *actor_foot(light);
    light_pos.y = 0.0f;
    d = floor_distance(&foot, &light_pos);
    if (best != 0 && light != best && light != second && d > SHADOW_REACH) {
        float other;

        cand = actor_foot(best);
        other_pos.x = cand->x; other_pos.y = 0.0f; other_pos.z = cand->z;
        light = best;
        other = floor_distance(&foot, &other_pos);
        if (other < SHADOW_REACH && second != 0) {
            light = second;
            cand = actor_foot(second);
            other_pos.x = cand->x; other_pos.y = 0.0f; other_pos.z = cand->z;
            other = floor_distance(&foot, &other_pos);
        }
        if (other / SHADOW_REACH > 0.5f) {
            float w = other / SHADOW_REACH;

            shadow_slots[slot].weight = w > 0.1f ? w : 0.1f;
            shadow_slots[slot].light = light;
            light_pos = other_pos;
            d = other;
        }
    }

    dir.x = light_pos.x - foot.x;
    dir.y = 0.0f;
    dir.z = light_pos.z - foot.z;
    flat_unit(&dir);
    full = shadow_slots[slot].weight * SHADOW_REACH;
    reach = d < SHADOW_REACH ? d : SHADOW_REACH;
    dir.x = dir.x * reach;
    dir.z = dir.z * reach;
    if (d < full * 0.75f) {
        strength = SHADOW_FULL;
        if (shadow_slots[slot].weight > 1.0f)
            shadow_slots[slot].weight = 1.0f;
    } else if (d <= full) {
        float u = (d - full * 0.75f) / (full * 0.25f);
        float k = 1.0f - u * u;

        if (k > 1.0f)
            k = 1.0f;
        strength = k * SHADOW_FULL;
    } else {
        strength = 0.0f;
    }
    /* The field holds the float's bits: the pipeline uploads the word as they are (shadow_receivers_instance). */
    *(float *)&shadow_state.strength = strength;

    eye.x = foot.x + dir.x;
    eye.y = eye.y + SHADOW_EYE_RISE;
    eye.z = foot.z + dir.z;

    stretch = shadow_state.look_at;
    stretch.x = stretch.x * SHADOW_STRETCH;
    stretch.y = stretch.y * SHADOW_STRETCH;
    stretch.z = stretch.z * SHADOW_STRETCH;
    extent.x = actor->bounding_radius;
    extent.y = extent.x;
    extent.z = extent.x;
    box.sup.x = centre.x + extent.x;
    box.sup.y = centre.y + extent.y;
    box.sup.z = centre.z + extent.z;
    box.inf.x = centre.x - extent.x;
    box.inf.y = centre.y - extent.y;
    box.inf.z = centre.z - extent.z;
    if (stretch.x > 0.0f)
        box.sup.x = box.sup.x + stretch.x;
    else
        box.inf.x = box.inf.x + stretch.x;
    if (stretch.y > 0.0f)
        box.sup.y = box.sup.y + stretch.y;
    else
        box.inf.y = box.inf.y + stretch.y;
    if (stretch.z > 0.0f)
        box.sup.z = box.sup.z + stretch.z;
    else
        box.inf.z = box.inf.z + stretch.z;

    section = ACTOR_WORLD_SECTION(actor);
    if (section != -1 && world_sections[section].loaded)
        shadow_project_onto_world(world_sections[section].world, (float *)&box);
    shadow_camera_look_along(&eye, &centre);
    shadow_camera_set_origin(&centre);
    shadow_camera_set_range(actor->bounding_radius);
    RwCameraEndUpdate(game_view);
    shadow_render_actor_silhouette(actor);
    shadow_render_blur_pass_first();
    shadow_render_blur_pass_second();
    RwCameraBeginUpdate(game_view);
    shadow_blend_projected();
    shadow_count_reset++;
}
