/* quat_to_matrix: decomp-permuter's try (2026-11-13): 26 words differ from the original's, where src/quat_to_matrix.c has 30.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
void quat_to_matrix(RwMatrix *out, float *quat)
{
  float x = quat[0];
  float y = quat[1];
  float z = quat[2];
  float w = quat[3];
  float s = 2.0f / ((((x * x) + (y * y)) + (z * z)) + (w * w));
  float xs = x * s;
  float ys = y * s;
  float zs = z * s;
  float xx = x * xs;
  float yy = y * ys;
  float zz = z * zs;
  float xy = x * ys;
  float xz = x * zs;
  float yz = y * zs;
  float wx = w * xs;
  float wy = w * ys;
  float wz = w * zs;
  float *o = (float *) out;
  o[12] = 0.0f;
  o[13] = 0.0f;
  o[14] = 0.0f;
  o[3] = 0.0f;
  o[7] = 0.0f;
  o[11] = 0.0f;
  o[15] = 1.0f;
  o[4] = xy - wz;
  o[8] = xz + wy;
  o[9] = yz - wx;
  o[0] = 1.0f - (yy + zz);
  o[5] = 1.0f - (xx + zz);
  o[10] = 1.0f - (xx + yy);
  o[1] = xy + wz;
  o[2] = xz - wy;
  yy = yz + wx;
  o[6] = yy;
}
