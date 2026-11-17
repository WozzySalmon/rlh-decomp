/* particle_pipeline_submit 0x152f58: byte for byte the original's (match_check.py: MATCH, 2026-11-17, splitting 0x20003 into an early 0x20000 and a late |3 around a non-volatile flags read puts lui v1, mtc1 zero, the flags lw and ori in the original's order).
 * Draws `count` particle entries through the particle pipeline (stash filled,
 * true-TL clipper off while it runs); makes the identity matrix it draws with on first use. */
#include "effect.h"

OWN(0x40f970, void *particle_pipeline);
OWN(0x40f974, DepthEntry *particle_submitted);
OWN(0x40f97c, RwMatrix *particle_matrix);

void particle_pipeline_submit(DepthEntry *list, int count)
{
    PipelineStash *stash;
    int clipper;
    RwMatrix *matrix;
    void *pipeline;
    int count_low;
    volatile PipelineStash *vs;

    if (particle_matrix == 0) {
        RwMatrix *m = RwMatrixCreate();
        volatile RwMatrix *vm = m;
        register int bits asm("$3");   /* nudge: the original keeps the flag bits in v1 and the flags word in a0 */
        int flags;
        int hi;
        float zero, one;

        particle_matrix = m;
        asm volatile("" ::: "memory");   /* nudge: keeps the stores after the global's, as in the original */
        one = 1.0f;
        asm volatile("" : : "f"(one));   /* nudge: split constant setup around the flags load */
        hi = 0x20000;
        zero = 0.0f;
        asm volatile("" : : "r"(hi), "f"(zero));   /* nudge: split constant setup around the flags load */
        flags = vm->flags;
        bits = hi | 3;
        asm volatile("" : : "r"(bits));   /* nudge: split constant setup around the flags load */
        flags |= bits;
        vm->right.x = one;
        vm->pos.x = zero;
        vm->flags = flags;
        vm->at.z = one;
        vm->up.y = one;
        vm->up.x = zero;
        vm->right.z = zero;
        vm->right.y = zero;
        vm->at.y = zero;
        vm->at.x = zero;
        vm->up.z = zero;
        vm->pos.z = zero;
        vm->pos.y = zero;
    }
    if (list == 0 || count <= 0 || particle_pipeline == 0)
        return;
    stash = rw_im3d_get_stash();
    vs = stash;
    matrix = particle_matrix;
    pipeline = particle_pipeline;
    count_low = count & 0xffff;
    asm volatile("" ::: "memory");   /* nudge: the stores below stay in the original's order */
    vs->vertices = list;
    vs->count = count;
    vs->unknown_0c = 0;
    vs->unknown_34 = 0;
    clipper = *(volatile int *)&true_tl_clipper;
    *(DepthEntry * volatile *)&particle_submitted = list;
    vs->stride = 8;
    vs->matrix = matrix;
    vs->pipeline = pipeline;
    vs->primitive = 3;
    stash->count_38 = count_low;
    rwsky_select_true_tl_clipper(0);
    RxPipelineExecute(particle_pipeline, &stash->unknown_0c, 1);
    rwsky_select_true_tl_clipper(clipper);
}
