/* region_point_in_polygon: decomp-permuter's try (2026-11-22): 0 words differ from the original's, where src/region_point_in_polygon.c has 6.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
int region_point_in_polygon(float *points, int count, float x, float z)
{
  int i = 0;
  int crossings = 0;
  if (count > 0)
  {
    float far = 100000.0f - z;
    do
    {
      int next = i + 1;
      int j = (next != count) ? (next) : (0);
      float px = points[i * 2];
      float pz = points[(i * 2) + 1];
      float qx = points[j * 2];
      float qz = points[(j * 2) + 1];
      float dx = x - px;
      float dz = z - pz;
      float ex = qx - px;
      float ez = qz - pz;
      float denom = 0.0f - (ex * far);
      float second = 0.0f - (far * dx);
      float num = (ex * dz) - (ez * dx);
      if (denom != 0.0f)
      {
        denom = 1.0f / denom;
        num *= denom;
        second *= denom;
        if ((((0.0f <= num) && (num < 1.0f)) && (0.0f <= second)) && (second < 1.0f))
        {
 do { crossings++; } while (0);
        }
      }
      i = next;
    }
    while (i < count);
  }
  return crossings & 1;
}
