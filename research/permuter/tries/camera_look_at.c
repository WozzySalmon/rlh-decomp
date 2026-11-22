/* camera_look_at: decomp-permuter's try (2026-11-22): 4 words differ from the original's, where src/camera_look_at.c has 11.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
void camera_look_at(Camera *camera, RwV3d *target)
{
  RwMatrix m;
  RwV3d up;
  Camera *new_var;
  int new_var2;
  RwV3d *tp;
  RwV3d *u = &up;
  float one;
  tp = &new_var->target;
  new_var = camera;
  new_var2 = 2;
  camera->target.x = target->x;
  tp->y = target->y;
  tp->z = target->z;
  up.x = 0.0f;
  one = 1.0f;
  if (1)
  {
    u->y = one;
    up.z = 0.0f;
    matrix_look_at(&m, &new_var->eye, target, u);
    camera->view[0][0] = -m.right.x;
    camera->view[1][0] = -m.right.y;
    new_var->view[2][0] = -m.right.z;
    camera->view[0][1] = m.up.x;
    camera->view[1][1] = m.up.y;
    camera->view[new_var2][1] = m.up.z;
    new_var->view[0][2] = -m.at.x;
  }
  new_var->view[1][2] = -m.at.y;
  new_var->view[2][2] = -m.at.z;
  camera_update_eye_offset(new_var);
}
