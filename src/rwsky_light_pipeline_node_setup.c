/* rwsky_light_pipeline_node_setup 0x1890f0: UNCHECKED (match_check.py: NO MATCH, 63 words differ, ours 160 words,
 * original 160; mesh setup scheduling at +0x30, material/pipeline register order at +0x130, and visible/draw_type
 * branch sense and registers at +0x188).
 * Instance callback (slot 1) of the lit-geometry pipeline. It fills the stand-in mesh header at 0x3dcc50 from the
 * atomic (format bit from the plugin block, count 1), gives the instance that header and a static cache, builds
 * the default material once (white colour, unit surface properties, its pipeline from the instance's own word),
 * sets the instance's flags, multiplies the view matrix (or hands over the camera's matrix when the atomic has
 * none) and sets the draw type and flags from the header's format flags as model_instance_setup does; then
 * applies the light slots with an identity matrix. Returns 1 (verified from the words; the roles of the fields
 * are inferred). */
#include "fx_light.h"
#include "model_instance.h"
#include "renderware.h"
#include "maths.h"

OWN(0x4100dc, int light_pipeline_ready);

int rwsky_light_pipeline_node_setup(ModelInstance *instance, RwMatrix **matrix_out)
{
    RpAtomic *atomic;
    MeshHeader *mesh;
    LightDefaultMaterial *material;
    unsigned int flags;
    int visible;
    unsigned char *entry;
    void *indices;
    void *pipe;
    RwMatrix *frame;
    RwMatrix *view;

    DEBUG_STUB();   /* nudge: RWFUNCTION boundary keeps globals out of the prologue */
    atomic = instance->atomic;
    instance->cache = &light_mesh_cache;
    mesh = &light_mesh_header.mesh;
    *(int *)mesh->unknown_08 = *(int *)((char *)atomic + 0x2c);
    mesh->record_offset = 0;
    mesh->count = 1;
    instance->mesh = mesh;
    mesh->word6 = 0;
    /* the format byte of the atomic's mesh, out of the library's plugin block in the engine instance (0x3dd000) */
    entry = (unsigned char *)((char *)&render_camera + rw_mesh_plugin_offset);
    entry += *(unsigned char *)((char *)atomic + 0x24);
    indices = *(void **)((char *)atomic + 0x28);
    light_mesh_header.mesh.flags = entry[39];
    if (indices == 0)
        light_mesh_header.mesh.flags |= 0x100;
    *(void **)instance->cache->unknown_00 = (void *)1;
    instance->cache->data = 0;
    if (light_pipeline_ready == 0) {
        RwRGBA colour = light_material_colour;

        material = &light_default_material;
        material->ref_count = 1;
        {
            RwV3d surface = {1.0f, 1.0f, 1.0f};

            RpMaterialSetTexture(material, 0);
            material->colour = colour;
            light_pipeline_ready = 1;
            material->surface = surface;
        }
    }
    pipe = *(void **)((char *)*(void **)instance + 0x18);
    ((LightMeshHeader *)instance->mesh)->material = &light_default_material;
    light_default_material.pipeline = pipe;
    instance->flags = 0x7fff8;
    DEBUG_STUB();   /* nudge: keeps render_camera load after instance->flags store */
    frame = (RwMatrix *)atomic->frame;
    view = &((RwCamera *)render_camera)->view_matrix;
    if (frame != 0) {
        RwMatrixMultiply(*matrix_out, frame, view);
        DEBUG_STUB();   /* nudge: alignment nop before else arm */
    } else {
        *matrix_out = view;
    }
    visible = *(unsigned int *)atomic & 4;
    if (visible == 0)
        visible = 1;
    else
        visible = 2;
    flags = *(unsigned int *)instance->mesh;
    if (flags & 1) {
        instance->draw_type = 4;
        instance->draw_flags = instance_base_draw_flags;
    } else if ((flags & 0xff) == 0 || (flags & 2)) {
        instance->draw_type = 3;
        instance->draw_flags = instance_base_draw_flags | 4;
    } else if (flags & 0x10) {
        instance->draw_type = 4;
        instance->draw_flags = instance_base_draw_flags;
    } else if (flags & 8) {
        instance->draw_type = 2;
        instance->draw_flags = instance_base_draw_flags | 0x10;
    } else {
        instance->draw_type = 1;
        instance->draw_flags = instance_base_draw_flags | 0x14;
    }
    if (visible != 2)
        instance->draw_flags |= 2;
    fx_light_slots_apply_identity((char *)fx_im3d_source + 12);
    return 1;
}
