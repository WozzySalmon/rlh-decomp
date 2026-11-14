/* camera_set_view_rows: decomp-permuter's try (2026-11-13): 29 words differ from the original's, where src/camera_set_view_rows.c has 30.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
void camera_set_view_rows(Camera *camera, RwMatrix *m)
{
  float zero = 0.0f;
  RwV3d *new_var2;
  RwV3d *new_var;
  new_var = &m->right;
  new_var2 = &m->at;
  camera->view[0][0] = (*new_var).x;
  camera->target.x *= zero;
  camera->view[0][1] = m->up.x;
  camera->view[0][2] = (*new_var2).x;
  camera->view[1][0] = m->right.y;
  camera->view[1][1] = m->up.y;
 do { camera->view[1][2] = (*new_var2).y; camera->view[2][0] = m->right.z; camera->view[2][1] = m->up.z; camera->view[2][2] = (*new_var2).z; } while (0);
  camera->target.y *= zero;
  camera->target.z *= zero;
}
