/* anim_hierarchy.h: the model's skin animation hierarchies (RenderWare
 * HAnim) and the table of records that group them. */
#ifndef ANIM_HIERARCHY_H
#define ANIM_HIERARCHY_H
#include "anim.h"

/* A clip as the hierarchies hold it: +0xc is its duration (inferred:
 * RtAnimAnimation). */
typedef struct HierAnimation {
    char unknown_00[0x0c];
    float duration;              /* +0x0c seconds (verified: read by anim_locomotion_rates) */
} HierAnimation;

/* An HAnim hierarchy, which also carries its interpolator (the game calls
 * the interpolator functions on it). Only the words the code reads. */
typedef struct Hierarchy {
    unsigned int flags;          /* +0x00 (verified: attach_skin_to_hierarchy sets 0x1000) */
    char unknown_04[0x04];
    HierAnimation *anim;         /* +0x08 the clip playing (inferred) */
    float time;                  /* +0x0c current time (inferred) */
    char unknown_10[0x18];
    char *matrices;              /* +0x28 matrix array, 0x40 bytes each (inferred) */
    char unknown_2c[0x04];
    char *node_info;             /* +0x30 node info array, 0x10 bytes each (inferred) */
    int unknown_34;              /* +0x34 copied from the skin's hierarchy to the live copy (open) */
    char unknown_38[0x18];
    struct Hierarchy *parent;    /* +0x50 the hierarchy an upper one hangs on (inferred) */
    int start_index;             /* +0x54 its first node in the parent's arrays (inferred) */
} Hierarchy;

/* The hierarchy-record table's entry (anim_hierarchy_records, 5 words),
 * one per skinned model (roles inferred from anim_attach_skin_to_hierarchy). */
typedef struct HierarchyRecord {
    Hierarchy *live;             /* +0x00 the copy that is attached and shows the pose */
    Hierarchy *base;             /* +0x04 the skin's own hierarchy; the lower layer's clip plays here */
    Hierarchy *fade;             /* +0x08 the copy the second crossfade clip plays on */
    Hierarchy *upper;            /* +0x0c the upper-body copy, 0 when none */
    int upper_pending;           /* +0x10 the upper layer's matrices wait (anim_advance) */
} HierarchyRecord;

/* One definition each; src files declaring these two locally with other
 * types (anim_clip_bind.c, anim_advance.c, anim_pose_bounds.c,
 * anim_clip_end_cb.c ...) are separate objects and unaffected. */
HierarchyRecord *anim_hierarchy_record_find(Hierarchy *handle);   /* 0x19a868 */
Hierarchy *anim_hierarchy(AnimState *anim);                       /* 0x19b028 */
void anim_attach_upper_hierarchy(AnimState *anim, Hierarchy *hierarchy);   /* 0x19b0a0 */
void anim_hierarchy_reset(AnimState *anim);                       /* 0x19b520 */
void anim_clip_bind(AnimState *anim);                             /* 0x19be90 */
void anim_crossfade_apply(AnimState *anim);                       /* 0x19b360 */
int anim_root_sample(AnimState *anim);                            /* 0x19d7f8 */

/* RenderWare (names from the export). */
void *RpClumpForAllAtomics(void *clump, void *callback, void *data);
Hierarchy *RpSkinAtomicGetHAnimHierarchy(void *atomic);           /* 0x1f2cf0 */
void RpSkinAtomicSetHAnimHierarchy(void *atomic, Hierarchy *hierarchy);   /* 0x1f2cd8 */
void rw_interp_set_anim(Hierarchy *interp, void *animation);      /* 0x2168c8 */
void RtAnimInterpolatorSetAnimLoopCallBack(Hierarchy *interp, void *callback, void *data);   /* 0x2169b0 */
void RtAnimInterpolatorSetCurrentTime(Hierarchy *interp, float time);   /* 0x215a18 */
void RtAnimInterpolatorAddAnimTime(Hierarchy *interp, float time);      /* 0x2155b8 */
void rw_interp_blend(Hierarchy *to, Hierarchy *a, Hierarchy *b, float t);       /* 0x215b48 */
void rw_keyframe_blend(Hierarchy *to, Hierarchy *a, Hierarchy *b, float t);     /* 0x216c28 */
void RpHAnimHierarchyDestroy(Hierarchy *hierarchy);               /* 0x216718 */
Hierarchy *RpHAnimHierarchyCreateFromHierarchy(Hierarchy *source, unsigned int flags, int max_key_size);   /* 0x216680 */
void rw_hanim_hierarchy_bind_frames(Hierarchy *hierarchy);        /* 0x2167d0 */
void RpHAnimFrameSetHierarchy(void *frame, Hierarchy *hierarchy); /* 0x216880 */

/* The loop callbacks the crossfade binds. anim_step_walk_cb 0x19af88 is
 * not in the export: anim_walk_cb.h has its AT (kept apart because a file
 * that defines it must not see the AT). */
void *anim_step_run_cb(void *interp, AnimState *anim);
void *anim_clip_end(void *interp, AnimState *anim);

/* Hangs the upper hierarchy of `rec` on `parent`: its arrays start at its
 * start index in the parent's (verified: the same six stores in six
 * functions). */
static void anim_upper_link(HierarchyRecord *rec, Hierarchy *parent)
{
    Hierarchy *upper = rec->upper;

    if (upper) {
        upper->parent = parent;
        upper->node_info = parent->node_info + upper->start_index * 16;
        upper->matrices = parent->matrices + upper->start_index * 64;
    }
}

extern float unit_axis_x[4] AT(0x341c30);   /* 1, 0, 0, 0 (verified from the image) */
extern Hierarchy *aim_blend_interp AT(0x410224);   /* the interpolator for the aim clips, made on first use (verified) */

#endif
