/* translucent_draw_section 0x18a590: byte for byte the original's (match_check.py: MATCH, 2026-12-25).
 * Draws a world section's translucent geometry for the current camera: assigns
 * the nearest lights to the section's bounds, depth-sorts its effect particles against the camera frame's matrix,
 * then draws the plane-split tree back to front with those particles and flushes the immediate queue (verified from
 * the words; roles from the callees). The section's translucent plugin data gives the tree root (+0) and the effect
 * instances (+4, the list effects_bucket_by_section links through sort_next); the depth sort's threshold is the
 * camera's near plane, and its matrix is the camera frame's own with the fourth column set to (0, 0, 0, 1). */
#include "bsp.h"
#include "effect.h"
#include "fx_light.h"
#include "model_instance.h"

/* The same 64 bytes as an RwMatrix, 8-aligned, so the copies are ld/sd pairs as in the original (the trial's rule). */
typedef struct AlignedMatrix {
    long align8[0];
    RwMatrix matrix;
} AlignedMatrix;

void translucent_draw_section(void *world)
{
    char *data = fx_geometry_plugin_data(world);
    RwFrame *frame = ((RwCamera *)render_camera)->frame;
    AlignedMatrix *modelling = (AlignedMatrix *)&frame->modelling;
    BspDraw draw;
    volatile float view[4][4] __attribute__((aligned(16)));

    draw.pairs = effect_system.sorted;
    draw.first = 0;
    draw.eye = &frame->modelling.pos;
    /* The matrix goes to the effects as four rows of four floats, its fourth column (0, 0, 0, 1): the frame's word at
     * +0x0c is its RenderWare flags. `volatile` as the effects' own matrices and vectors are (effect_set_matrix,
     * emitter_spawn; inferred: the four stores keep their order here too, where the scheduler would move two of them). Still counted as forced:
     * four words are all it changes, and nothing reads the matrix twice, so GPT-6.3 Astra could not tell whether the
     * original had it (2026-12-26). */
    *(AlignedMatrix *)view = *modelling;
    view[0][3] = 0.0f;
    view[1][3] = 0.0f;
    view[2][3] = 0.0f;
    view[3][3] = 1.0f;
    draw.end = draw.first + effect_depth_sort(((RwCamera *)render_camera)->near_plane,
                                              *(EffectInstance **)(data + 4), (RwMatrix *)view, 1);
    fx_assign_nearest_lights_to_bounds(world);
    fx_light_pipeline_activate();
    fx_im3d_vertex_count = 0;
    fx_bsp_draw_back_to_front(*(BspNode **)data, &draw);
    fx_im3d_flush();
    fx_light_pipeline_restore_default();
}
