/* shadow_camera_set_origin: decomp-permuter's try (2026-11-13): 26 words differ from the original's, where src/shadow_camera_set_origin.c has 50.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
void shadow_camera_set_origin(RwV3d *point)
{
  RwV3d new_var;
  RwFrame *frame = shadow_state.camera->frame;
  RwMatrix *m = &frame->modelling;
  new_var = *point;
  m->pos = new_var;
 do { m->pos.z += m->at.z * (shadow_state.camera->far_plane * (-0.5f)); } while (0);
  m->pos.x += m->at.x * (shadow_state.camera->far_plane * (-0.5f));
  m->pos.y += m->at.y * (shadow_state.camera->far_plane * (-0.5f));
  RwMatrixUpdate(m);
  RwFrameUpdateObjects(frame);
}
