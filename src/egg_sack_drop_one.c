/* egg_sack_drop_one 0x12f228: byte for byte the original's (match_check.py: MATCH, 2026-11-13, since the kind's
 * record is read through one base as floats (d[19..23]), the start is copied through a stack temporary, and
 * direction.y is stored through a pointer (statement order: colour, direction, flags2, position x z y)).
 * Drops one egg sack at `spot`: remembers where it started, starts its clip 0x68 at a random rate (0.8 to 1.2) and
 * state 2 when the model has the clip (else state 5), places its body at the spot, flags it (flags2 0x40000) and
 * spawns a smoke streak there at the ground height (inferred roles; the sequence verified). */
#include "egg.h"
#include "player.h"
#include "rand.h"
#include "ammo.h"

void egg_sack_drop_one(Actor *actor, RwV3d *spot)
{
    EggSack *sack = (EggSack *)actor;
    float *d = (float *)ACTOR_DATA(actor);   /* the kind's record as words: d[19] fall_speed, d[20..22] start, d[23] fall_time (EggSack's fields; read through the base the original builds once) */
    RwV3d *pos;
    RwV3d began;
    float life;
    unsigned char colour[4];
    RwV3d position;
    RwV3d direction;
    RwV3d *dir;   /* the original keeps direction's address in a register for the y store and the call */

    d[19] = 0.0f;
    pos = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
    life = d[23] + 0.18f;
    began.x = pos->x;
    began.y = pos->y;
    began.z = pos->z;
    d[21] = began.y;
    d[22] = began.z;
    d[20] = began.x;
    if (anim_clip_lookup(104, actor->anim->group)) {
        actor_start_clip(actor, 104, 18);
        sack->state = 2;
        actor->anim->rate = rand_float_range(0.8f, 1.2f);
    } else {
        sack->state = 5;
    }
    actor_set_body_position(actor, spot);
    colour[3] = 192;
    colour[2] = 0;
    colour[1] = 0;
    colour[0] = 0;
    dir = &direction;
    direction.x = 0.0f;
    dir->y = 1.0f;
    direction.z = 0.0f;
    actor->flags2 |= 0x40000;
    position.x = spot->x;
    position.z = spot->z;
    position.y = egg_player_y + 0.05f;
    shot_smoke_streak(&position, dir, colour, actor->bounding_radius, life, direction.z, direction.z, direction.z, direction.z,
                      direction.z, 0);
}
