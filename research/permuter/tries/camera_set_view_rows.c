/* camera_set_view_rows: decomp-permuter's try (2026-11-16): 16 words differ from the original's, where src/camera_set_view_rows.c has 30.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
void camera_set_view_rows(Camera *camera, RwMatrix *m)
{
  Camera *new_var3;
  RwMatrix *new_var4;
  Camera *new_var5;
  float zero = 0.0f;
  RwV3d *new_var2;
  int new_var6;
  RwV3d *new_var;
  new_var4 = m;
  new_var = &new_var4->right;
  {
    new_var2 = &new_var4->at;
    camera->view[0][0] = (*new_var).x;
  }
  new_var5 = camera;
  new_var5->view[0][1] = new_var4->up.x;
  camera->view[0][2] = (*new_var2).x;
  camera->view[1][0] = new_var4->right.y;
  camera->view[1][1] = new_var4->up.y;
  new_var3 = camera;
  camera->target.x *= zero;
  do
  {
    new_var6 = 2;
    new_var3->view[1][new_var6] = (*new_var2).y;
    new_var3->view[2][0] = new_var4->right.z;
    camera->view[2][1] = m->up.z;
    new_var3->view[2][2] = (*new_var2).z;
  }
  while (0);
  new_var3->target.y *= zero;
  new_var3->target.z *= zero;
}
