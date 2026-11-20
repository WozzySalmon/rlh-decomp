/* particle_pipeline_submit 0x152f58: UNCHECKED (match_check.py: NO MATCH, 33 words differ, ours 76 words, original
 * 76; the stash and matrix stores are reordered by the scheduler and the flag bits take another register, where
 * volatile pointers, a pin and barriers held the original's order (the stash's global is stored after its fields'
 * loads in ours); 2026-11-20: was a forced match, its register pin, four empty asms and two volatile locals and two volatile casts
 * dropped by the owner's rule of 2026-11-19). The forced match's notes: splitting 0x20003 into an early 0x20000
 * and a late |3 around a non-volatile flags read puts lui v1, mtc1 zero, the flags lw and ori in the original's
 * order.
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
    PipelineStash *vs;

    if (particle_matrix == 0) {
        RwMatrix *m = RwMatrixCreate();
        RwMatrix *vm = m;
        int bits;
        int flags;
        int hi;
        float zero, one;

        particle_matrix = m;
        one = 1.0f;
        hi = 0x20000;
        zero = 0.0f;
        flags = vm->flags;
        bits = hi | 3;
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
    vs->vertices = list;
    vs->count = count;
    vs->unknown_0c = 0;
    vs->unknown_34 = 0;
    clipper = true_tl_clipper;
    particle_submitted = list;
    vs->stride = 8;
    vs->matrix = matrix;
    vs->pipeline = pipeline;
    vs->primitive = 3;
    stash->count_38 = count_low;
    rwsky_select_true_tl_clipper(0);
    RxPipelineExecute(particle_pipeline, &stash->unknown_0c, 1);
    rwsky_select_true_tl_clipper(clipper);
}
