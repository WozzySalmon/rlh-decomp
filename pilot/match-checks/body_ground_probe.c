typedef struct { float x, y, z; } Vec3;
typedef struct Body {
    char pad0[192];
    Vec3 pos;        /* +0xc0 */
    char pad1[240 - 204];
    Vec3 offset;     /* +0xf0 */
    char pad2[336 - 252];
    int skip_probe;  /* +0x150 */
} Body;
int collision_probe_down(Vec3 *from, float *out, float depth);
void body_ground_probe(Body *b)
{
    Vec3 p;
    float out[4];
    if (b->skip_probe) {
        b->skip_probe = 0;
        return;
    }
    p.x = b->pos.x - b->offset.x;
    p.y = b->pos.y - b->offset.y + 1.0f;
    p.z = b->pos.z - b->offset.z;
    if (collision_probe_down(&p, out, 3.0f) == 1)
        b->pos.y = out[0] + b->offset.y;
}
