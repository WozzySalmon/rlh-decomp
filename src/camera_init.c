/* camera_init 0x115060: byte for byte the original's (match_check.py: MATCH, 2026-12-23, since the facing vector is
 * copied whole by an inline helper in both arms of the attach test (GCC merges the y and z tails, and x lands in
 * $f1)).
 * init of a scene camera actor (kind 11), run on its first update (flag 2). Copies the position it starts at into
 * words 46-48 (the attached point's, or its own), takes the pitch of its forward axis (the attached matrix's third
 * row, or its own) as asinf(y / length) in degrees into word 49, then sets the state to 0 (unless it is 2,
 * disabled), then to 1 for class 0x44 'D' whatever it was (the original's skip over the state = 0 store does not
 * skip the class test), and when the state is 1 sets itself up (camera_setup). Always: word 44 takes word 1, no
 * scene camera is in force or released, and a blend is finished at once (verified: the stores, the branches and
 * calls; roles inferred). The $f1 pins, the memory barrier after the forward vector's y and z and the aligned copy's
 * pointer tied to the asm's scratch register are what the forced match needed; the x and y copies are now ordered in
 * plain C. */
#include "camera_actor.h"
#include "camera_blend.h"
#include "system.h"

OWN(0x40f5dc, CameraActor *scene_camera_current);
OWN(0x40f5e0, CameraActor *scene_camera_release);
OWN(0x40f5e8, int camera_blend_finish);

/* The length of a 16-byte aligned vector on VU0 (the same as maths.h's vu0_vec3_length, without its copy: the original reads the aligned vector itself). */
static __inline__ float vu0_aligned_length(RwV3d *v)
{
    float r;
    int t;

    __asm__ __volatile__(
        "lqc2 $vf5, 0(%1)\n\t"
        "vmul.xyz $vf4, $vf5, $vf5\n\t"
        "vaddy.x $vf4, $vf4, $vf4\n\t"
        "vaddz.x $vf4, $vf4, $vf4\n\t"
        "vsqrt Q, $vf4x\n\t"
        "vwaitq\n\t"
        "cfc2 %1, $vi22\n\t"
        "mtc1 %1, %0"
        : "=f"(r), "=r"(t) : "1"(v) : "memory");
    return r;
}

static __inline__ void copy_v3(RwV3d *out, RwV3d *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

void camera_init(Actor *actor)
{
    CameraWords *w = &((CameraActor *)actor)->words;
    RwV3d a;
    RwV3d dir __attribute__((aligned(16)));
    float length;

    if (actor->flags & 2) {
        void *attach = ACTOR_FIELD(actor, void *, 0xa4);

        w->start_pos.x = (attach ? actor_target_position(attach) : &actor->pos)->x;
        w->start_pos.y = (ACTOR_FIELD(actor, void *, 0xa4) ? actor_target_position(ACTOR_FIELD(actor, void *, 0xa4)) : &actor->pos)->y;
        w->start_pos.z = (ACTOR_FIELD(actor, void *, 0xa4) ? actor_target_position(ACTOR_FIELD(actor, void *, 0xa4)) : &actor->pos)->z;
        if (ACTOR_FIELD(actor, void *, 0xa4))
            copy_v3(&a, &((RwMatrix *)path_point_position(ACTOR_FIELD(actor, void *, 0xa4)))->at);
        else
            copy_v3(&a, &actor->forward);
        {
            RwV3d *d;

            d = &dir;
            copy_v3(d, &a);
            length = vu0_aligned_length(d);
        }
        w->spline_angle = asinf(a.y / length) * 57.295776f;
        if (w->state != 2)
            w->state = 0;
        if (w->class_id == 0x44)
            w->state = 1;
        if (w->state == 1)
            camera_setup((CameraActor *)actor);
        w->eye_section = w->forced_section;
    }
    scene_camera_current = 0;
    camera_blend_finish = 1;
    scene_camera_release = 0;
}
