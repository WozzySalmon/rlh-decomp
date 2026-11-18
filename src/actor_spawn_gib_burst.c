/* actor_spawn_gib_burst 0x18d850: a burst of gibs from a destroyed character. Plays the hit sound (0xbb) and picks
 * a colour (for
 * kinds 5, 6 and 7: the hit colour, scaled by the actor's tint unless that is white, or a fixed 0x3f7fff when flags2 has bit 2); then
 * `count` times it takes a random joint of the model (its world position; else the model's hold matrix applied to the joint's local
 * position and the actor's matrix; else the actor's own position raised by half its height) and spawns a big gib (3 x half the body
 * radius) and a small one (half the radius) from it, in opposite random directions with speed
 * scale x (1 + 0.5 x a bell-shaped random). The second argument (a position the callers pass) is not read.
 * Verified from the disassembly; roles inferred. */
#include "actor.h"
#include "actor_kind.h"
#include "anim_hierarchy_types.h"
#include "attach.h"
#include "body.h"
#include "gameplay.h"
#include "gib.h"
#include "maths.h"
#include "npc.h"
#include "rand.h"
#include "renderware.h"

/* Stays here: this function's 16-byte stack slots (a vector and a word each). */
typedef struct Slot { RwV3d v; float pad; } Slot;

/* the position of the actor itself, raised by half its height (verified) */
static __inline__ void body_centre(Actor *a, RwV3d *out)
{
    RwV3d *p = a->attach ? actor_target_position(a->attach) : &a->pos;

    out->x = p->x;
    out->z = p->z;
    out->y = p->y + a->height * 0.5f;
}

void actor_spawn_gib_burst(float scale, Actor *a, RwV3d *position, int count)
{
    Slot S[3] __attribute__((aligned(16)));   /* S[0] where the gibs start, S[1] the base velocity (zero), S[2] the velocity */
    unsigned int colour;
    int i;
    float half_radius;

    if (!actor_joint_world_position(a, 0x447, &S[0].v))
        body_centre(a, &S[0].v);
    actor_play_sound(0xbb, a, 0, 0.0f, 0.0f, 0);
    colour = 0;
    if (a->kind == KIND_CREATURE || a->kind == KIND_PLAYER || a->kind == KIND_NPC) {
        if (a->flags2 & 2) {
            colour = 0x3f7fff;
        } else {
            unsigned int tint = a->tint;

            colour = ((Npc *)a)->hit_colour;
            if ((tint & 0xffffff) < 0xffffff) {
                unsigned int c = colour;
                unsigned int r = (int)((float)((c & 0xff) * (tint & 0xff)) / 255.0f);
                unsigned int g = (int)((float)(((c & 0xff00) >> 8) * ((tint & 0xff00) >> 8)) / 255.0f);
                unsigned int b = (int)((float)(((c & 0xff0000) >> 16) * ((tint & 0xff0000) >> 16)) / 255.0f);

                colour = (r & 0xff) + ((g & 0xff) << 8) + ((b & 0xff) << 16);
            }
        }
    }
    half_radius = body_radius(a) * 0.5f;
    for (i = 0; i < count;) {
        void *bone = anim_random_bone(a->anim);
        float speed, elevation_f;
        int elevation, azimuth, e, z;

        if (!bone) {
            body_centre(a, &S[0].v);
        } else {
            ModelHoldRecord *rec = &model_hold_records[a->model];

            if (rec->joint_is_world == 0) {
                RwV3d *local = &((RwFrame *)bone)->modelling.pos;
                RwMatrix *m = &rec->hold;
                RwMatrix *w;
                float x = local->x, y = local->y, zz = local->z;
                float px, py, pz;

                S[2].v.x = x; S[2].v.y = y; S[2].v.z = zz;
                px = (x * m->right.x + y * m->up.x) + zz * m->at.x + m->pos.x;
                pz = (x * m->right.z + y * m->up.z) + zz * m->at.z + m->pos.z;
                py = (x * m->right.y + y * m->up.y) + zz * m->at.y + m->pos.y;
                S[1].v.x = px; S[1].v.y = py; S[1].v.z = pz;
                w = a->attach ? path_point_position(a->attach) : (RwMatrix *)&a->right;
                px = S[1].v.x * w->right.x + S[1].v.y * w->up.x;
                py = S[1].v.x * w->right.y + S[1].v.y * w->up.y;
                pz = S[1].v.x * w->right.z + S[1].v.y * w->up.z;
                px = px + S[1].v.z * w->at.x;
                py = py + S[1].v.z * w->at.y;
                pz = pz + S[1].v.z * w->at.z;
                S[0].v.x = px + w->pos.x;
                S[0].v.z = pz + w->pos.z;
                S[0].v.y = py + w->pos.y;
            } else {
                RwMatrix *ltm = RwFrameGetLTM(bone);

                S[0].v.x = ltm->pos.x;
                S[0].v.y = ltm->pos.y;
                S[0].v.z = ltm->pos.z;
            }
        }
        S[1].v.x = 0.0f;
        S[1].v.y = 0.0f;
        S[1].v.z = 0.0f;
        i++;
        elevation_f = rand_float_range(S[1].v.x, 45.0f);
        elevation = (int)(elevation_f * 2048.0f / 360.0f);
        azimuth = rand_angle();
        speed = rand_bell() * 0.5f * scale + scale;
        e = elevation & 0x7ff;
        z = azimuth & 0x7ff;
        S[2].v.x = S[1].v.x + speed * sin_table[z] * sin_table[e];
        S[2].v.y = S[1].v.y + speed * cos_table[e];
        S[2].v.z = S[1].v.z + speed * cos_table[z] * sin_table[e];
        actor_spawn_gibs(half_radius * 3.0f, a, &S[0].v, &S[2].v, colour);
        azimuth = (0x7ff - azimuth) & 0x7ff;
        elevation = (0x7ff - elevation) & 0x7ff;
        S[2].v.x = S[1].v.x + speed * sin_table[azimuth] * sin_table[elevation];
        S[2].v.z = S[1].v.z + speed * cos_table[azimuth] * sin_table[elevation];
        S[2].v.y = S[1].v.y + speed * cos_table[elevation];
        actor_spawn_gibs(half_radius, a, &S[0].v, &S[2].v, colour);
    }
}
