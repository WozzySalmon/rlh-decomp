/* rwsky_light_pipeline_node_setup 0x1890f0: instance callback (slot 1) of the lit-geometry pipeline. It fills the
 * stand-in mesh header at 0x3dcc50 from the atomic (format bit from the plugin block, count 1), gives the instance
 * that header and a static cache, builds the default material once (white colour, unit surface properties, its
 * pipeline from the instance's own word), sets the instance's flags, multiplies the view matrix (or hands over the
 * camera's matrix when the atomic has none) and sets the draw type and flags from the header's format flags exactly
 * as model_instance_setup does; then applies the light slots with an identity matrix. Returns 1 (verified from the
 * words; the roles of the fields are inferred). The header's fields are stored in the original's order; the default
 * colour and surface are local copies (the surface from an initialised local, as the original's copy of a 12-byte
 * constant shows); the view matrix is read once for both arms; the light slots are applied from one call. Not yet
 * the original's words: 152 differ (ours 154 words, original 160), from the prologue's scheduling on (open). */
#include "fx_light.h"
#include "model_instance.h"
#include "renderware.h"
#include "maths.h"

OWN(0x4100dc, int light_pipeline_ready);

int rwsky_light_pipeline_node_setup(ModelInstance *instance, RwMatrix **matrix_out)
{
    RpAtomic *atomic = instance->atomic;
    MeshHeader *mesh = &light_mesh_header.mesh;
    LightDefaultMaterial *material;
    unsigned int flags;
    int visible;
    RwMatrix *view;

    *(int *)mesh->unknown_08 = *(int *)((char *)atomic + 0x2c);
    mesh->record_offset = 0;
    instance->cache = &light_mesh_cache;
    mesh->count = 1;
    instance->mesh = mesh;
    mesh->word6 = 0;
    /* the format byte of the atomic's mesh, out of the library's plugin block in the engine instance (0x3dd000) */
    mesh->flags = *((unsigned char *)&render_camera + rw_mesh_plugin_offset
                    + *(unsigned char *)((char *)atomic + 0x24) + 39);
    if (*(int *)((char *)atomic + 0x28) == 0)
        mesh->flags |= 0x100;
    instance->cache->data = 0;
    *(int *)instance->cache->unknown_00 = 1;
    if (light_pipeline_ready == 0) {
        RwRGBA colour = light_material_colour;
        RwV3d surface = {1.0f, 1.0f, 1.0f};

        material = &light_default_material;
        material->ref_count = 1;
        RpMaterialSetTexture(material, 0);
        material->colour = colour;
        light_pipeline_ready = 1;
        material->surface = surface;
    }
    material = &light_default_material;
    ((LightMeshHeader *)instance->mesh)->material = material;
    material->pipeline = *(void **)((char *)*(void **)instance + 0x18);
    instance->flags = 0x7fff8;
    view = &((RwCamera *)render_camera)->view_matrix;
    if (atomic->frame != 0)
        RwMatrixMultiply(*matrix_out, (RwMatrix *)atomic->frame, view);
    else
        *matrix_out = view;
    visible = 1;
    if (*(unsigned int *)atomic & 4)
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
