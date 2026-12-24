/* particle_pipeline_submit 0x152f58: byte for byte the original's (match_check.py: MATCH, 2026-12-24, since the
 * identity matrix is RenderWare's macro and the vertex pointer is stored with its own type).
 * Draws `count` particle entries through the particle pipeline (stash filled, true-TL clipper off while it runs);
 * makes the identity matrix it draws with on first use. */
#include "effect.h"

OWN(0x40f970, void *particle_pipeline);
OWN(0x40f974, DepthEntry *particle_submitted);
OWN(0x40f97c, RwMatrix *particle_matrix);

void particle_pipeline_submit(DepthEntry *list, int count)
{
    PipelineStash *stash;
    int clipper;

    if (particle_matrix == 0) {
        RwMatrix *matrix = particle_matrix = RwMatrixCreate();
        /* RenderWare's RwMatrixSetIdentity macro (inferred). */
        do {
            matrix->right.x = matrix->up.y = matrix->at.z = 1.0f;
            matrix->right.y = matrix->right.z = matrix->up.x = 0.0f;
            matrix->up.z = matrix->at.x = matrix->at.y = 0.0f;
            matrix->pos.x = matrix->pos.y = matrix->pos.z = 0.0f;
            matrix->flags = matrix->flags | 0x20003;
        } while (0);
    }
    if (list == 0 || count <= 0 || particle_pipeline == 0)
        return;
    stash = rw_im3d_get_stash();
    *(DepthEntry **)&stash->vertices = list;   /* stored as a typed pointer, not a void * (verified: the order of the
                                                    * loads around it depends on it) */
    stash->count = count;
    stash->unknown_0c = 0;
    stash->unknown_34 = 0;
    particle_submitted = list;
    stash->stride = 8;
    stash->matrix = particle_matrix;
    stash->pipeline = particle_pipeline;
    stash->primitive = 3;
    stash->count_38 = count & 0xffff;
    clipper = true_tl_clipper;
    rwsky_select_true_tl_clipper(0);
    RxPipelineExecute(particle_pipeline, &stash->unknown_0c, 1);
    rwsky_select_true_tl_clipper(clipper);
}
