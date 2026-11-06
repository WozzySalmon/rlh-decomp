struct Vec3 { float x, y, z; };
float acosf(float);
float vec3_angle_between(struct Vec3 *a, struct Vec3 *b)
{
    float d = a->x * b->x + a->y * b->y + a->z * b->z;
    if (d < -1.0f) return 3.14159265f;
    if (d > 1.0f) return 0.0f;
    return acosf(d);
}
