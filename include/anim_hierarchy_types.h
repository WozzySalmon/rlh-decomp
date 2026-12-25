/* anim_hierarchy_types.h: the model's skin animation hierarchies (RenderWare
 * HAnim) and the table of records that group them. */
#ifndef ANIM_HIERARCHY_TYPES_H
#define ANIM_HIERARCHY_TYPES_H
#include "anim.h"
#include "renderware.h"

/* A clip as the hierarchies hold it: +0xc is its duration (inferred:
 * RtAnimAnimation). */
typedef struct HierAnimation {
    void *interp_info;           /* +0x00 RtAnimAnimation.interpInfo, the key frame scheme (verified: rw interpolator
                                  * reads its sizes and callbacks) */
    int num_frames;              /* +0x04 (inferred: RenderWare's public layout) */
    int flags;                   /* +0x08 (inferred: RenderWare's public layout) */
    float duration;              /* +0x0c seconds (verified: read by anim_locomotion_rates) */
} HierAnimation;

/* An HAnim hierarchy, which also carries its interpolator (the game calls
 * the interpolator functions on it). Only the words the code reads. */
typedef struct Hierarchy {
    unsigned int flags;          /* +0x00 (verified: attach_skin_to_hierarchy sets 0x1000) */
    int node_count;              /* +0x04 nodes (inferred: anim_random_bone picks an index below it - 1 .. count - 1) */
    HierAnimation *anim;         /* +0x08 the clip playing (inferred) */
    float time;                  /* +0x0c current time (inferred) */
    void *next_frame;            /* +0x10 (inferred: RenderWare 3's public layout) */
    void *end_callback;          /* +0x14 (inferred: RenderWare's public layout) */
    void *end_callback_data;     /* +0x18 (inferred) */
    float end_callback_time;     /* +0x1c (verified: RtAnimInterpolatorAddAnimTime compares the time with it; name
                                  * inferred) */
    void *loop_callback;         /* +0x20 (verified: RtAnimInterpolatorSetAnimLoopCallBack stores it) */
    void *loop_callback_data;    /* +0x24 (verified: the same) */
    char *matrices;              /* +0x28 matrix array, 0x40 bytes each (inferred) */
    void *matrices_unaligned;    /* +0x2c the matrix array's allocation before alignment (inferred: RenderWare's public
                                  * layout) */
    char *node_info;             /* +0x30 node info array, 0x10 bytes each (inferred) */
    int frame;                   /* +0x34 the RenderWare frame the hierarchy is attached to:
                                  * RpHAnimFrameSetHierarchy 0x216880 stores the frame here and
                                  * clears the old hierarchy's; rw_hanim_hierarchy_bind_frames
                                  * 0x2167d0 reads it as a frame (verified from both).
                                  * anim_attach_skin_to_hierarchy copies it to the live copy,
                                  * since RpHAnimHierarchyCreateFromHierarchy does not
                                  * (verified: its words) */
    int max_key_size;            /* +0x38 bytes of the largest key frame (verified: rw_interp_sub_create reads it; name
                                  * inferred) */
    int key_size;                /* +0x3c the current clip's (verified: the same) */
    void *to_matrix_callback;    /* +0x40 from the clip's interp_info (verified: set in AddAnimTime; name inferred) */
    void *blend_callback;        /* +0x44 (inferred: RenderWare's order) */
    void *interpolate_callback;  /* +0x48 (inferred) */
    void *add_callback;          /* +0x4c (inferred) */
    struct Hierarchy *parent;    /* +0x50 the hierarchy an upper one hangs on (inferred) */
    int start_index;             /* +0x54 its first node in the parent's arrays (inferred) */
} Hierarchy;

/* The frame of node `index` of a hierarchy: the node array is at +0x30, 16
 * bytes a node, the frame at node +0xc (verified use: anim_find_frame_by_id,
 * anim_pose_bounds). */
#define HIERARCHY_NODE_FRAME(h, index) (*(void **)((h)->node_info + (index) * 16 + 0x0c))

/* The hierarchy-record table's entry (anim_hierarchy_records, 5 words),
 * one per skinned model (roles inferred from anim_attach_skin_to_hierarchy). */
typedef struct HierarchyRecord {
    Hierarchy *live;             /* +0x00 the copy that is attached and shows the pose */
    Hierarchy *base;             /* +0x04 the skin's own hierarchy; the lower layer's clip plays here */
    Hierarchy *fade;             /* +0x08 the copy the second crossfade clip plays on */
    struct Hierarchy *upper;     /* +0x0c the upper-body copy, 0 when none */
    int upper_pending;           /* +0x10 the upper layer's matrices wait (anim_advance) */
} HierarchyRecord;

/* One definition each; src files declaring these two locally with other
 * types (anim_clip_bind.c, anim_advance.c, anim_pose_bounds.c,
 * anim_clip_end_cb.c ...) are separate objects and unaffected. */
HierarchyRecord *anim_hierarchy_record_find(Hierarchy *handle);   /* 0x19a868 */
Hierarchy *anim_hierarchy(AnimState *anim);                       /* 0x19b028 */
void *anim_random_bone(AnimState *anim);                          /* 0x19cf20: the frame of a random node of the model's hierarchy, 0 when there is none */
void anim_attach_upper_hierarchy(AnimState *anim, Hierarchy *hierarchy);   /* 0x19b0a0 */
void anim_hierarchy_reset(AnimState *anim);                       /* 0x19b520 */
void anim_clip_bind(AnimState *anim);                             /* 0x19be90 */
void anim_crossfade_apply(AnimState *anim);                       /* 0x19b360 */
void anim_upper_blend(AnimState *anim) AT_FN(0x19b3d8);              /* unnamed, merged into anim_crossfade_apply's export (the routine right after it; written in anim_crossfade_apply.c): blends the live hierarchy from the base (or from itself when the mode has the crossfade bits) and the upper copy by upper_weight (verified: disassembly; anim_upper_weight's tail call) */
RwV3d *anim_bone_position(RwV3d *out, AnimState *anim);               /* 0x1c13a0: updates the pose's matrices and writes the root frame's world position (its matrix times its parent's) to *out; returns out (verified) */
void anim_root_sample(AnimState *anim);                           /* 0x19d7f8: sets no return value (verified from the disassembly) */

/* RenderWare (names from the export). */
Hierarchy *RpSkinAtomicGetHAnimHierarchy(void *atomic);           /* 0x1f2cf0 */
void RpSkinAtomicSetHAnimHierarchy(void *atomic, Hierarchy *hierarchy);   /* 0x1f2cd8 */
int rw_interp_set_anim(Hierarchy *interp, void *animation);       /* 0x2168c8: returns RenderWare's RwBool (inferred: RtAnimInterpolatorSetCurrentAnim; its callers treat v0 as a result, verified by anim_crossfade_start's match) */
Hierarchy *RtAnimInterpolatorSetAnimLoopCallBack(Hierarchy *interp, void *callback, void *data);   /* 0x2169b0: returns the interpolator (inferred from RenderWare's API; its callers treat v0 as a result, verified by anim_upper_start's match) */
int RtAnimInterpolatorSetCurrentTime(Hierarchy *interp, float time);    /* 0x215a18: returns RenderWare's RwBool (inferred: RenderWare's own prototype; anim_clip_end matches with it, and every other caller stays a match) */
int RtAnimInterpolatorAddAnimTime(Hierarchy *interp, float time);       /* 0x2155b8: returns RenderWare's RwBool (inferred; its callers treat v0 as a result, verified by anim_locomotion_rates' match) */
void rw_interp_blend(Hierarchy *to, Hierarchy *a, Hierarchy *b, float t);       /* 0x215b48 */
void rw_keyframe_blend(Hierarchy *to, Hierarchy *a, Hierarchy *b, float t);     /* 0x216c28 */
void RpHAnimHierarchyDestroy(Hierarchy *hierarchy);               /* 0x216718 */
Hierarchy *RpHAnimHierarchyCreateFromHierarchy(Hierarchy *source, unsigned int flags, int max_key_size);   /* 0x216680 */
void rw_hanim_hierarchy_bind_frames(Hierarchy *hierarchy);        /* 0x2167d0 */
void RpHAnimFrameSetHierarchy(void *frame, Hierarchy *hierarchy); /* 0x216880 */
void RtAnimInterpolatorSubAnimTime(Hierarchy *interp, float time);   /* 0x2152a8: args inferred */
void rw_interp_copy_keyframe_data(Hierarchy *to, Hierarchy *from);   /* 0x216cd8: args inferred */
void *rw_interp_sub_create(Hierarchy *interp, int index, int a2, int a3);   /* 0x2150b8: args inferred */
int rw_hanim_id_to_index(Hierarchy *hierarchy, int id);           /* 0x2169c0: the node index of an HAnim node id (inferred) */
void anim_attach_skin(AnimState *anim, Hierarchy *hierarchy, void *frame, int from_atomic);   /* 0x19b9b8 */
void anim_attach_skin_to_hierarchy(void *atomic, Hierarchy *hierarchy, void *frame, int from_atomic);   /* 0x19ba20 */
void *anim_find_hierarchy_cb(void *atomic, Hierarchy **out);      /* 0x19afe8 */
void anim_hierarchy_detach(AnimState *anim);                      /* 0x19b478 */
void anim_step_interp(Hierarchy *interp, AnimState *anim, int flag, float dt);   /* 0x19ae40 */
void anim_step_walk_rate(Hierarchy *interp, AnimState *anim, int flag);          /* 0x19af08 */
void anim_step_run_rate(Hierarchy *interp, AnimState *anim, int flag);           /* 0x19af48 */
int anim_step_locomotion(AnimState *anim);                        /* 0x19bc28: the locomotion rates, then the crossfade blend (verified: definition) */

/* The loop callbacks the crossfade binds. anim_step_walk_cb 0x19af88 is
 * not in the export: anim_walk_cb.h declares it (AT_FN). */
void *anim_step_run_cb(void *interp, AnimState *anim);
void *anim_clip_end(void *interp, AnimState *anim);
void *anim_upper_loop_cb(void *interp, AnimState *anim);   /* 0x19ad88 (verified: definition) */
void *anim_find_skin_global_cb(void *atomic, void *data);          /* 0x19a8d8: RpClumpForAllAtomics callback; keeps the first atomic with a skin in anim_bind_instance (verified: definition) */

#endif
