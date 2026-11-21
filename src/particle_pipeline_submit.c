/* particle_pipeline_submit 0x152f58: UNCHECKED (match_check.py: NO MATCH, 15 words differ, ours 76 words, original
 * 76; the matrix's one and zero constants, the flag bits' ori and the flags load are scheduled ahead of the
 * stores, and the global's and the vertex list's stores sit later than the original's).
 * It was a forced match before 2026-11-20:
 * a pin, four empty asms, two volatile locals and two volatile casts held that order.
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
        int flags;
        float zero, one;

        particle_matrix = m;
        one = 1.0f;
        zero = 0.0f;
        flags = vm->flags | 0x20003;
        vm->flags = flags;
        vm->at.z = one;
        vm->up.y = one;
        vm->right.x = one;
        vm->up.x = zero;
        vm->right.z = zero;
        vm->right.y = zero;
        vm->at.y = zero;
        vm->at.x = zero;
        vm->up.z = zero;
        vm->pos.z = zero;
        vm->pos.y = zero;
        vm->pos.x = zero;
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
    particle_submitted = list;
    vs->stride = 8;
    vs->matrix = matrix;
    vs->pipeline = pipeline;
    vs->primitive = 3;
    stash->count_38 = count_low;
    clipper = true_tl_clipper;
    rwsky_select_true_tl_clipper(0);
    RxPipelineExecute(particle_pipeline, &stash->unknown_0c, 1);
    rwsky_select_true_tl_clipper(clipper);
}
