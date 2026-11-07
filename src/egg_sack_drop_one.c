/* egg_sack_drop_one 0x12f228: drops one egg sack at `spot`: remembers where it started, starts its clip 0x68 at a random rate (0.8 to 1.2) and state 2 when the model has the clip (else state 5), places its body at the spot, flags it (flags2 0x40000) and spawns a smoke streak there at the ground height (inferred roles; the sequence verified). */
#include "egg.h"
#include "player.h"
#include "rand.h"
#include "ammo.h"

void egg_sack_drop_one(Actor *actor, RwV3d *spot)
{
    EggSack *sack = (EggSack *)actor;
    RwV3d *pos;
    float life;
    unsigned char colour[4];
    RwV3d position;
    RwV3d direction;

    sack->fall_speed = 0.0f;
    pos = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
    life = sack->fall_time + 0.18f;
    sack->start = *pos;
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
    direction.x = 0.0f;
    direction.y = 1.0f;
    direction.z = 0.0f;
    position.x = spot->x;
    position.y = egg_player_y + 0.05f;
    position.z = spot->z;
    actor->flags2 |= 0x40000;
    shot_smoke_streak(actor->bounding_radius, life, direction.z, direction.z, direction.z, direction.z, direction.z,
                      &position, &direction, colour, 0);
}
