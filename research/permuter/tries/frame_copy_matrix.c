/* frame_copy_matrix: decomp-permuter's try (2026-11-14): 29 words differ from the original's, where src/frame_copy_matrix.c has 31.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
void frame_copy_matrix(RwMatrix *to, void *from)
{
  RwV3d *new_var;
  RwMatrix *f = (RwMatrix *) from;
  new_var = &f->up;
  to->right.x = f->right.x;
  to->right.y = f->right.y;
 do { to->right.z = f->right.z; to->up.x = (*new_var).x; to->up.y = (*new_var).y; to->up.z = (*new_var).z; to->at.x = f->at.x; } while (0);
  to->at.y = f->at.y;
  to->at.z = f->at.z;
  to->pos.x = f->pos.x;
  to->pos.y = f->pos.y;
  to->pos.z = f->pos.z;
  RwMatrixUpdate(to);
}
