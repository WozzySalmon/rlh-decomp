/* vec3_reflect: decomp-permuter's try (2026-11-14): 30 words differ from the original's, where src/vec3_reflect.c has 36.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
void vec3_reflect(RwV3d *out, RwV3d *v, RwV3d *n)
{
  float new_var2;
  float new_var14[2];
  float new_var12;
  float d = (((-n->x) * v->x) + (v->y * (-n->y))) + ((-n->z) * v->z);
  float new_var11;
  volatile int pad;
  float px = v->x * d;
  float new_var13;
  float py = v->y * d;
  float pz = v->z * d;
  float new_var;
  float new_var9;
  float new_var4;
  float new_var7;
  RwV3d *new_var5;
  float new_var8;
  float new_var3;
  new_var = n->y;
  new_var3 = out->x;
  new_var9 = n->x;
  new_var7 = new_var9;
  new_var14[1] = px;
  new_var4 = new_var3;
  new_var5 = out;
  new_var2 = (new_var14[1] + new_var4) + new_var7;
  new_var11 = new_var;
  new_var14[0] = pz;
  new_var3 = ((new_var12 = pz) + new_var14[0]) + n->z;
  new_var5->x = new_var8;
  new_var8 = px;
  new_var5->z = new_var3;
  new_var13 = py + py;
  new_var5->y = new_var13 + new_var11;
  new_var5->x = new_var2;
}
