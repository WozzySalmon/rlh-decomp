/* creature_clip_travel_length 0x1c1428: byte for byte the original's (match_check.py: MATCH, 2026-11-14, the animation record's copy is the game's 8-byte-aligned ld/sd loop (the record's words), the sample buffer is 16-aligned and the length inline reads it where it is, the model record is a pointer local, and the displacement is computed in the sample buffer and copied out before the length).
 * How far the model's root frame moves
 * across a clip: on a copy of the animation state it binds the clip, reads
 * the root position at the start and at the clip's end, then rebinds the
 * saved clip and time and restores the state. 0 when the model group has no
 * root motion. Returns the length of the displacement (VU0). */
#include "creature.h"
#include "maths.h"
#include "anim_hierarchy_types.h"

/* The original's animation record was 8-byte aligned, so its whole-record copies
 * compile to the game's plain ld/sd loop; the shared record type is 4-byte aligned
 * (a header change would do it, but it also changes other files' code). The record
 * as 64-bit words gives the same loop here. */
typedef union {
    AnimState state;
    long words[sizeof(AnimState) / sizeof(long)];
} AnimStateBlock;

/* The length of a 16-byte aligned vector on VU0 (the same as maths.h's
 * vu0_vec3_length, without its copy: the original reads the aligned vector
 * itself, as camera_init's helper does). */
static __inline__ float vu0_aligned_length(RwV3d *v)
{
    float r;
    int t;

    __asm__ __volatile__(
        "lqc2 $vf5, 0(%2)\n\t"
        "vmul.xyz $vf4, $vf5, $vf5\n\t"
        "vaddy.x $vf4, $vf4, $vf4\n\t"
        "vaddz.x $vf4, $vf4, $vf4\n\t"
        "vsqrt Q, $vf4x\n\t"
        "vwaitq\n\t"
        "cfc2 %1, $vi22\n\t"
        "mtc1 %1, %0"
        : "=f"(r), "=r"(t) : "r"(v) : "memory");
    return r;
}

float creature_clip_travel_length(AnimState *anim, int clip)
{
    AnimState saved;
    RwV3d start;                             /* the root position at the clip's start */
    RwV3d moved;                             /* a second copy of the end sample that nothing reads (the original has its stores) */
    RwV3d offset;                            /* the displacement */
    RwV3d end __attribute__((aligned(16)));  /* the sample buffer, and the vector measured at the end */
    RwV3d *out;                              /* the sample buffer, as the vector the length is taken on */
    Hierarchy *interp;
    float time;

    ModelRecord *record = &model_records[anim->group];

    if (!record->root_motion)
        return 0.0f;
    interp = anim->interp;
    *(AnimStateBlock *)&saved = *(AnimStateBlock *)anim;
    anim->clip = clip;
    anim->mode = 0;
    anim_clip_bind(anim);
    anim_bone_position(&end, anim);
    start.x = end.x;
    start.y = end.y;
    start.z = end.z;
    RtAnimInterpolatorSetCurrentTime(interp, interp->anim->duration);
    anim_bone_position(&end, anim);
    moved.x = end.x;
    moved.y = end.y;
    moved.z = end.z;
    end.x = end.x - start.x;
    end.y = end.y - start.y;
    end.z = end.z - start.z;
    offset.x = end.x;
    offset.y = end.y;
    offset.z = end.z;
    time = (float)saved.frame * FRAME_TIME;
    anim->clip = clip;
    anim->mode = saved.mode;
    anim_clip_bind(anim);
    RtAnimInterpolatorSetCurrentTime(interp, time);
    *(AnimStateBlock *)anim = *(AnimStateBlock *)&saved;
    out = &end;                              /* the displacement goes back into the sample buffer */
    out->x = offset.x;
    out->y = offset.y;
    out->z = offset.z;
    return vu0_aligned_length(out);
}
