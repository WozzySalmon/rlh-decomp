/* translucent_draw_section 0x18a590: byte for byte the original's (match_check.py: MATCH, 2026-11-12, written).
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
    AlignedMatrix view;

    draw.pairs = effect_system.sorted;
    draw.first = 0;
    draw.eye = &frame->modelling.pos;
    view = *modelling;
    /* The matrix's fourth column is (0, 0, 0, 1) as floats: the frame's word at +0x0c is its RenderWare flags.
     * Written through volatile views because the original's four stores stay together and before the depth sort's
     * call; without them the scheduler sinks the middle two past it. */
    *(volatile float *)&view.matrix.flags = 0.0f;
    *(volatile float *)&view.matrix.pad1 = 0.0f;
    *(volatile float *)&view.matrix.pad2 = 0.0f;
    *(volatile float *)&view.matrix.pad3 = 1.0f;
    draw.end = draw.first + effect_depth_sort(((RwCamera *)render_camera)->near_plane,
                                              *(EffectInstance **)(data + 4), &view.matrix, 1);
    fx_assign_nearest_lights_to_bounds(world);
    fx_light_pipeline_activate();
    fx_im3d_vertex_count = 0;
    fx_bsp_draw_back_to_front(*(BspNode **)data, &draw);
    fx_im3d_flush();
    fx_light_pipeline_restore_default();
}
