/* biogrowth_update: decomp-permuter's try (2026-11-22): 48 words differ from the original's, where src/biogrowth_update.c has 59.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
void biogrowth_update(Actor *actor)
{
  float *d;
  GrowthParameters g;
  float v4;
  float v5;
  float v6;
  float v0;
  float v1;
  float v2;
  float v3;
  float v7;
  float v8;
  float v9;
  float v12;
  float v13;
  float v14;
  float v15;
  float v11;
  float v19;
  float v20;
  float v21;
  float v22;
  float v18;
  void *texture;
  void **slots;
  void **p64;
  int i64;
  void *b68;
  void *b64;
  if (!actor)
  {
    return;
  }
  if (!(actor->flags & 2))
  {
    return;
  }
  if (!actor->anim)
  {
    return;
  }
  if (!actor->anim->clump)
  {
    return;
  }
  d = (float *) (((char *) actor) + 0x168);
  slots = bitmap_slots;
  texture = slots[((int *) d)[0x4c / 4]];
  v4 = d[0x24 / 4];
  g.w[4] = v4;
  v5 = d[0x28 / 4];
  g.w[5] = v5;
  v6 = d[0x2c / 4];
  g.w[6] = v6;
  v0 = d[0x48 / 4];
  g.w[0] = v0;
  v1 = d[0x30 / 4];
  g.w[1] = v1;
  v2 = d[0x34 / 4];
  g.w[2] = v2;
  v3 = d[0x38 / 4];
  g.w[3] = v3;
  v7 = d[0x3c / 4];
  g.w[7] = v7;
  v8 = d[0x40 / 4];
  g.w[8] = v8;
  v9 = d[0x44 / 4];
  g.w[9] = v9;
  v12 = d[0x5c / 4];
  g.w[13] = v13;
  g.w[12] = v12;
  v13 = d[0x60 / 4];
  v14 = d[0x54 / 4];
  g.w[14] = v14;
  v15 = d[0x58 / 4];
  g.w[15] = v15;
  v11 = d[0x50 / 4];
  g.w[11] = v11;
  v19 = d[0x78 / 4];
  ((int *) (&g))[0x28 / 4] = (int) texture;
  v18 = d[0x6c / 4];
  v20 = d[0x7c / 4];
  v21 = d[0x70 / 4];
  v22 = d[0x74 / 4];
  *((float *) (&g.w[19])) = v19;
  g.w[20] = v20;
  b68 = slots[((int *) d)[0x68 / 4]];
  ((int *) (&g))[0x44 / 4] = (int) b68;
  i64 = *((int *) (&((int *) d)[0x64 / 4]));
  p64 = &slots[i64];
  b64 = *p64;
  ((int *) (&g))[0x40 / 4] = (int) b64;
  g.w[21] = v21;
  g.w[22] = v22;
  g.w[18] = v18;
  model_apply_growth(actor->anim->clump, &g, texture);
  actor->fx_mode = 3;
}
