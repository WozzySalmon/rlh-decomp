/* particle_pipeline_submit 0x152f58: draws `count` particle entries through the particle pipeline (stash filled,
 * true-TL clipper off while it runs); makes the identity matrix it draws with on first use. */
#include "effect.h"

void particle_pipeline_submit(DepthEntry *list, int count)
{
    PipelineStash *stash;
    int clipper;

    if (particle_matrix == 0) {
        RwMatrix *m = RwMatrixCreate();

        particle_matrix = m;
        m->right.x = 1.0f;
        m->pos.z = 0.0f;
        m->flags |= 0x20003;
        m->at.z = 1.0f;
        m->up.y = 1.0f;
        m->up.x = 0.0f;
        m->right.z = 0.0f;
        m->right.y = 0.0f;
        m->up.z = 0.0f;
        m->at.x = 0.0f;
        m->at.y = 0.0f;
        m->pos.y = 0.0f;
        m->pos.x = 0.0f;
    }
    if (list == 0 || count <= 0 || particle_pipeline == 0)
        return;
    stash = rw_im3d_get_stash();
    particle_submitted = list;
    stash->vertices = list;
    stash->count = count;
    stash->unknown_0c = 0;
    stash->unknown_34 = 0;
    clipper = true_tl_clipper;
    stash->stride = 8;
    stash->matrix = particle_matrix;
    stash->pipeline = particle_pipeline;
    stash->primitive = 3;
    stash->count_38 = count & 0xffff;
    rwsky_select_true_tl_clipper(0);
    RxPipelineExecute(particle_pipeline, &stash->unknown_0c, 1);
    rwsky_select_true_tl_clipper(clipper);
}
