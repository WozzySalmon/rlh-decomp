/* rwsky_light_pipeline_node_setup: decomp-permuter's try (2026-11-22): 144 words differ from the original's, where src/rwsky_light_pipeline_node_setup.c has 152.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
int rwsky_light_pipeline_node_setup(ModelInstance *instance, RwMatrix **matrix_out)
{
  RpAtomic *atomic = instance->atomic;
  MeshHeader *mesh = &light_mesh_header.mesh;
  LightDefaultMaterial *material;
  unsigned int flags;
  int visible;
  RwMatrix *view;
  *((int *) mesh->unknown_08) = *((int *) (((char *) atomic) + 0x2c));
  mesh->record_offset = 0;
 do { instance->cache = &light_mesh_cache; mesh->count = 1; instance->mesh = mesh; mesh->word6 = 0; mesh->flags = *(((((unsigned char *) (&render_camera)) + rw_mesh_plugin_offset) + (*((unsigned char *) (((char *) atomic) + 0x24)))) + 39); if ((*((int *) (((char *) atomic) + 0x28))) == 0) { mesh->flags |= 0x100; } instance->cache->data = 0; *((int *) instance->cache->unknown_00) = 1; if (light_pipeline_ready == 0) { RwRGBA colour = light_material_colour; RwV3d surface = {1.0f, 1.0f, 1.0f}; material = &light_default_material; material->ref_count = 1; RpMaterialSetTexture(material, 0); material->colour = colour; light_pipeline_ready = 1; material->surface = surface; } material = &light_default_material; ((LightMeshHeader *) instance->mesh)->material = material; material->pipeline = *((void **) (((char *) (*((void **) instance))) + 0x18)); instance->flags = 0x7fff8; view = &((RwCamera *) render_camera)->view_matrix; } while (0);
  if (atomic->frame != 0)
  {
    RwMatrixMultiply(*matrix_out, (RwMatrix *) atomic->frame, view);
  }
  else
  {
    *matrix_out = view;
  }
  visible = 1;
  if ((*((unsigned int *) atomic)) & 4)
  {
    visible = 2;
  }
  flags = *((unsigned int *) instance->mesh);
  if (flags & 1)
  {
    instance->draw_type = 4;
    instance->draw_flags = instance_base_draw_flags;
  }
  else
    if (((flags & 0xff) == 0) || (flags & 2))
  {
    instance->draw_type = 3;
    instance->draw_flags = instance_base_draw_flags | 4;
  }
  else
    if (flags & 0x10)
  {
    instance->draw_type = 4;
    instance->draw_flags = instance_base_draw_flags;
  }
  else
    if (flags & 8)
  {
    instance->draw_type = 2;
    instance->draw_flags = instance_base_draw_flags | 0x10;
  }
  else
  {
    instance->draw_type = 1;
    instance->draw_flags = instance_base_draw_flags | 0x14;
  }
  if (visible != 2)
  {
    instance->draw_flags |= 2;
  }
  fx_light_slots_apply_identity(((char *) fx_im3d_source) + 12);
  return 1;
}
