/* vec3_reflect: decomp-permuter's try (2026-11-13): 35 words differ from the original's, where src/vec3_reflect.c has 36.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
void vec3_reflect(RwV3d *out, RwV3d *v, RwV3d *n)
{
  float new_var2;
  float d = (((-n->x) * v->x) + (v->y * (-n->y))) + ((-n->z) * v->z);
  volatile int pad;
  float px = v->x * d;
  float py = v->y * d;
  float pz = v->z * d;
  float new_var;
  float new_var4;
  float new_var3;
  new_var = n->y;
  new_var4 = out->x;
  new_var2 = (px + new_var4) + n->x;
  new_var3 = (pz + pz) + n->z;
  out->z = new_var3;
  out->y = (py + py) + new_var;
  out->x = px;
  out->x = new_var2;
}
