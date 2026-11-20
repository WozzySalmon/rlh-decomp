/* sparks_update 0x1c4df0: each update, for each of the 32 spark bursts alive: move every particle (velocity +=
 * (accel_x, gravity, accel_z), position += velocity), then rebuild its drawing vertices: a mote becomes a
 * camera-facing quad of six vertices (0.02 across, from the view's first two columns), a streak a trail of four
 * segments shifted along half the velocity; vertex colours come from the five colour keys, alpha scaled by the
 * life left (verified: disassembly; roles inferred).
 * Written from the disassembly (match_check.py: 14 words differ, ours 477 words, original 477): the burst is
 * indexed afresh where the original multiplies b * 0x90 again; the four corners and the particle's position and
 * step are RwV3d locals in the original's stack order (corners at sp+0..0x30, position at 0x40, step at 0x50); the
 * quad's size is a variable, so its negative is one more constant kept out of the loop, as in the original; the
 * particle address is an int sum with the multiply first (the original's operand order; a pointer sum puts the
 * pointer first); each branch counts its own particle, as the original's code does. Open: in each of the six quad
 * vertices the original loads the corner's x before the position's x, ours after; and the trail loop sets its
 * vertex pointer one slot later. */
#include "fx.h"
#include "camera.h"

/* A vertex colour from a colour key (red, green, blue, alpha), the alpha scaled by fade. */
#define SET_COLOUR(out, key, fade) do { unsigned char *_c = (out); \
    _c[0] = (int)(key)[0]; _c[1] = (int)(key)[1]; _c[2] = (int)(key)[2]; _c[3] = (int)((key)[3] * (fade)); } while (0)

/* One vertex of a mote's quad: colour, texture coordinates, corner + position; then the next vertex. */
#define MOTE_VERTEX(v, key, fade, u0, v0, corner, pos) do { \
    SET_COLOUR((v)->colour, key, fade); \
    (v)->u = (u0); \
    (v)->v = (v0); \
    tmp.x = (corner).x + (pos).x; \
    tmp.y = (corner).y + (pos).y; \
    tmp.z = (corner).z + (pos).z; \
    (v)->position = tmp; \
    (v)++; } while (0)

void sparks_update(void)
{
    RwV3d c0, c1, c2, c3;   /* the quad's corners: -right + up, -right - up, right - up, right + up */
    RwV3d pos;              /* a trail's running point; a mote's position */
    RwV3d tmp;              /* a trail's step (half the velocity); a quad vertex's position */
    int b;
    float *view = &game_camera.view[0][0];

    for (b = 0; b < 32; b++) {
        SparkBurst *burst = &spark_bursts[b];
        if (burst->life > 0) {
            float *key = &spark_bursts[b].colour[0][0];
            float fade = (float)burst->life / (float)burst->life_total;
            int n;

            if (burst->mote) {
                float size = 0.02f;
                float nrx = view[0] * -size;
                float nry = view[4] * -size;
                float nrz = view[8] * -size;
                float rx = view[0] * size;
                float ux = view[1] * size;
                float ry = view[4] * size;
                float rz = view[8] * size;
                float uy = view[5] * size;
                float uz = view[9] * size;

                c1.x = nrx - ux; c1.y = nry - uy; c1.z = nrz - uz;
                c0.x = nrx + ux; c0.y = nry + uy; c0.z = nrz + uz;
                c2.x = rx - ux; c2.y = ry - uy; c2.z = rz - uz;
                c3.x = rx + ux; c3.y = ry + uy; c3.z = rz + uz;
            }
            for (n = 0; n < spark_bursts[b].active;) {
                SparkBurst *ib = &spark_bursts[b];
                SparkParticle *p = (SparkParticle *)(n * (int)sizeof(SparkParticle) + (int)ib->particle);
                SparkVertex *v = (SparkVertex *)p->segments;
                RwV3d *accel = (RwV3d *)&spark_bursts[b].accel_x;
                RwV3d *vel = &p->velocity;

                vel->x = vel->x + accel->x;
                vel->y = vel->y + accel->y;
                vel->z = vel->z + accel->z;
                p->position.x = p->position.x + vel->x;
                p->position.y = p->position.y + vel->y;
                p->position.z = p->position.z + vel->z;
                if (!ib->mote) {
                    SparkSegment *seg = (SparkSegment *)v;
                    SparkSegment *s;
                    float *k;
                    int i;

                    seg->from.x += p->velocity.x;
                    seg->from.y += p->velocity.y;
                    seg->from.z += p->velocity.z;
                    tmp.x = vel->x;
                    tmp.y = vel->y;
                    tmp.z = vel->z;
                    tmp.x = tmp.x * 0.5f;
                    tmp.y = tmp.y * 0.5f;
                    tmp.z = tmp.z * 0.5f;
                    {
                        RwV3d *src = &seg[2].from;
                        pos.x = src->x;
                        pos.y = src->y;
                        pos.z = src->z;
                    }
                    for (s = seg, i = 0; i < 4; i++, s++) {
                        s->from.x = pos.x;
                        s->from.y = pos.y;
                        s->from.z = pos.z;
                        pos.x = pos.x + tmp.x;
                        pos.y = pos.y + tmp.y;
                        pos.z = pos.z + tmp.z;
                        {
                            RwV3d *to = &s->to;
                            to->x = pos.x;
                            to->y = pos.y;
                            to->z = pos.z;
                        }
                    }
                    for (s = seg, k = key, i = 0; i < 4; k += 4, i++, s++) {
                        SET_COLOUR(((SparkVertex *)&s->from)->colour, k, fade);
                        SET_COLOUR(((SparkVertex *)&s->to)->colour, k + 4, fade);
                    }
                    n++;
                } else {
                    float u0 = 0.0f, v0 = 0.0f;

                    pos.x = p->position.x;
                    pos.y = p->position.y;
                    pos.z = p->position.z;
                    MOTE_VERTEX(v, key, fade, u0, v0, c1, pos);
                    MOTE_VERTEX(v, key, fade, u0 + 0.25f, v0, c2, pos);
                    MOTE_VERTEX(v, key, fade, u0, v0 + 0.25f, c0, pos);
                    MOTE_VERTEX(v, key, fade, u0 + 0.25f, v0, c2, pos);
                    MOTE_VERTEX(v, key, fade, u0 + 0.25f, v0 + 0.25f, c3, pos);
                    MOTE_VERTEX(v, key, fade, u0, v0 + 0.25f, c0, pos);
                    n++;
                }
            }
            {
                SparkBurst *end = &spark_bursts[b];
                end->life--;
            }
        }
    }
}
