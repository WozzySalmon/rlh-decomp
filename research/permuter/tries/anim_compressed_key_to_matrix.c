/* anim_compressed_key_to_matrix: decomp-permuter's try (2026-11-14): 23 words differ from the original's, where src/anim_compressed_key_to_matrix.c has 27.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
void anim_compressed_key_to_matrix(KeyMatrix *out, CompressedKey *key)
{
  float *new_var2;
  float *new_var;
  int v[12] __attribute__((aligned(16)));
  v[0] = key->quat[0];
  v[1] = key->quat[1];
  new_var2 = (float *) (&v[7]);
  do
  {
    v[2] = key->quat[2];
    v[3] = key->quat[3];
    v[4] = key->trans[0];
    v[5] = key->trans[1];
    v[6] = key->trans[2];
    *new_var2 = 1.4142135f;
    *((float *) (&v[8])) = 1.0f / 16384.0f;
    *((float *) (&v[9])) = 1.0f / 1024.0f;
    new_var = (float *) (&v[10]);
  }
  while (0);
  *new_var = 16384.0f;
  *((float *) (&v[11])) = 1024.0f;
  asm __volatile__(".set push\n\t.set noreorder\n\tlqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 16(%1)\n\tlqc2 $vf10, 32(%1)\n\tvaddw.xyz $vf31, $vf0, $vf0\n\tvmove.w $vf31, $vf0\n\tvsub.xyzw $vf30, $vf30, $vf30\n\tvitof0.xyzw $vf1, $vf1\n\tvitof0.xyz $vf2, $vf2\n\tvsub.w $vf5, $vf0, $vf0\n\tvsub.w $vf6, $vf0, $vf0\n\tvmulx.xyzw $vf1, $vf1, $vf10\n\tvmuly.xyz $vf2, $vf2, $vf10\n\tvsub.w $vf7, $vf0, $vf0\n\tvnop\n\tvmulw.xyzw $vf3, $vf1, $vf2\n\tvsub.w $vf2, $vf0, $vf0\n\tvnop\n\tvnop\n\tvmulx.xyzw $vf11, $vf3, $vf3\n\tvmuly.xyzw $vf12, $vf3, $vf3\n\tvmulz.xyzw $vf13, $vf3, $vf3\n\tsqc2 $vf2, 48(%0)\n\tvsubax.z ACC, $vf31, $vf11\n\tvmsuby.z $vf7, $vf31, $vf12\n\tvsubax.y ACC, $vf31, $vf11\n\tvmsubz.y $vf6, $vf31, $vf13\n\tvsubay.x ACC, $vf31, $vf12\n\tvmsubz.x $vf5, $vf31, $vf13\n\tvaddw.y $vf5, $vf11, $vf13\n\tvsubw.z $vf5, $vf11, $vf12\n\tvsubw.x $vf6, $vf12, $vf13\n\tvaddw.z $vf6, $vf12, $vf11\n\tvaddw.x $vf7, $vf13, $vf12\n\tvsubw.y $vf7, $vf13, $vf11\n\tsqc2 $vf5, 0(%0)\n\tsqc2 $vf6, 16(%0)\n\tsqc2 $vf7, 32(%0)\n\t.set pop" : : "r"(out), "r"(v) : "memory");
  *((int *) (&out->row[0][3])) = 2;
}
