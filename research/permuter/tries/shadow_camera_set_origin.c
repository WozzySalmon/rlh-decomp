/* shadow_camera_set_origin: decomp-permuter's try (2026-11-14): 17 words differ from the original's, where src/shadow_camera_set_origin.c has 50.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
void shadow_camera_set_origin(RwV3d *point)
{
  float new_var2;
  RwV3d new_var;
  RwFrame *frame = shadow_state.camera->frame;
  RwMatrix *m = &frame->modelling;
  new_var = *point;
  (&frame->modelling)->pos = new_var;
  new_var2 = m->at.y;
  do
  {
    (&frame->modelling)->pos.z += (&frame->modelling)->at.z * (shadow_state.camera->far_plane * (-0.5f));
  }
  while (0);
  (&frame->modelling)->pos.x += (&frame->modelling)->at.x * (shadow_state.camera->far_plane * (-0.5f));
  m->pos.y += new_var2 * (shadow_state.camera->far_plane * (-0.5f));
  RwMatrixUpdate(m);
  RwFrameUpdateObjects(frame);
}
