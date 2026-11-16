/* overlay_node_fill_vertices_and_weights 0x184310: byte for byte the original's (match_check.py: MATCH, 2026-11-08
 * ).
 * Material callback slot 4 of the shield-flash overlay's node: unless the atomic's geometry has flag bit 24 set, fills the mesh's vertex packets (rw_sky2_fill_mesh_vertex_packets_a) and gathers the skin weights (rw_skin_gather_vertex_weights, given the instance's word at +0x2c, the geometry's skin data and the word the second argument points at). Returns 1 (verified from the words; roles inferred). Same body as fx_pipeline_node_fill_vertices_and_weights. */
#include "overlay.h"

int overlay_node_fill_vertices_and_weights(ModelInstance *instance, RwMatrix **matrix_out)
{
    RpGeometry *geometry = instance->atomic->geometry;
    void *skin;

    if (!(geometry->flags & 0x01000000)) {
        skin = *(void **)((char *)geometry + rp_skin_geometry_offset);
        rw_sky2_fill_mesh_vertex_packets_a(instance);
        rw_skin_gather_vertex_weights(*(void **)((char *)instance + 0x2c), skin, *matrix_out);
    }
    return 1;
}
