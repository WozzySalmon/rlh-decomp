/* sparks_update 0x1c4df0: each update, for each of the 32 spark bursts alive: move every particle (velocity += (accel_x, gravity, accel_z), position += velocity), then rebuild its drawing vertices: a mote becomes a camera-facing quad of six vertices (0.02 across, from the view's first two columns), a streak a trail of four segments shifted along half the velocity; vertex colours come from the five colour keys, alpha scaled by the life left. */
#include "fx.h"
#include "camera.h"

static void set_colour(unsigned char *out, float *key, float fade)
{
    out[0] = (unsigned char)(int)key[0];
    out[1] = (unsigned char)(int)key[1];
    out[2] = (unsigned char)(int)key[2];
    out[3] = (unsigned char)(int)(key[3] * fade);
}

void sparks_update(void)
{
    int b;

    for (b = 0; b < 32; b++) {
        SparkBurst *burst = &spark_bursts[b];
        float fade;
        RwV3d c0, c1, c2, c3;
        int n;

        if (burst->life_total <= 0)
            continue;
        fade = (float)burst->life_total / (float)burst->life;
        if (burst->mote) {
            float *view = &game_camera.view[0][0];
            float rx = view[0] * 0.02f, ry = view[4] * 0.02f, rz = view[8] * 0.02f;
            float ux = view[1] * 0.02f, uy = view[5] * 0.02f, uz = view[9] * 0.02f;
            float nrx = view[0] * -0.02f, nry = view[4] * -0.02f, nrz = view[8] * -0.02f;

            c3.x = rx + ux; c3.y = ry + uy; c3.z = rz + uz;
            c0.x = nrx + ux; c0.y = nry + uy; c0.z = nrz + uz;
            c1.x = nrx - ux; c1.y = nry - uy; c1.z = nrz - uz;
            c2.x = rx - ux; c2.y = ry - uy; c2.z = rz - uz;
        }
        for (n = 0; n < burst->active; n++) {
            SparkParticle *p = burst->particle + n;
            SparkSegment *seg = p->segments;
            float *key = &burst->colour[0][0];

            p->velocity.x += burst->accel_x;
            p->velocity.y += burst->gravity;
            p->velocity.z += burst->accel_z;
            p->position.x = p->position.x + p->velocity.x;
            p->position.y = p->position.y + p->velocity.y;
            p->position.z = p->position.z + p->velocity.z;
            if (!burst->mote) {
                RwV3d half, at;
                int k;

                seg[0].from.x += p->velocity.x;
                seg[0].from.y += p->velocity.y;
                seg[0].from.z += p->velocity.z;
                half.x = p->velocity.x * 0.5f;
                half.y = p->velocity.y * 0.5f;
                half.z = p->velocity.z * 0.5f;
                at = seg[2].from;
                for (k = 0; k < 4; k++) {
                    seg[k].from = at;
                    at.x += half.x;
                    at.y += half.y;
                    at.z += half.z;
                    seg[k].to = at;
                }
                for (k = 0; k < 4; k++) {
                    set_colour(((SparkVertex *)&seg[k].from)->colour, key + k * 4, fade);
                    set_colour(((SparkVertex *)&seg[k].to)->colour, key + k * 4 + 4, fade);
                }
            } else {
                SparkVertex *v = (SparkVertex *)seg;
                RwV3d *corner[6];
                float us[6], vs[6];
                int k;

                corner[0] = &c1; corner[1] = &c2; corner[2] = &c0;
                corner[3] = &c2; corner[4] = &c3; corner[5] = &c0;
                us[0] = 0.0f; us[1] = 0.25f; us[2] = 0.0f; us[3] = 0.25f; us[4] = 0.25f; us[5] = 0.0f;
                vs[0] = 0.0f; vs[1] = 0.0f; vs[2] = 0.25f; vs[3] = 0.0f; vs[4] = 0.25f; vs[5] = 0.25f;
                for (k = 0; k < 6; k++) {
                    set_colour(v[k].colour, key, fade);
                    v[k].u = us[k];
                    v[k].v = vs[k];
                    v[k].position.x = corner[k]->x + p->position.x;
                    v[k].position.y = corner[k]->y + p->position.y;
                    v[k].position.z = corner[k]->z + p->position.z;
                }
            }
        }
        burst->life_total--;
    }
}
