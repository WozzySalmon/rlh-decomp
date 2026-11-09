/* water_message 0x1e69c0: the water actor's messages: 0x12 deletes it; 10 (a hit) plays the hit sound and ripples the water where the attacker is, strength damage / 20 clamped to 0.01..20; 0x51 and 0x84 answer 1 unless it is down (0x84 answers 0 for type 0x62). Always returns 0. */
#include "water.h"

int water_message(Actor *actor, Actor *sender, int message, int *data, int data2)
{
    WaterData *block = WATER_DATA(actor);
    float strength;
    RwV3d *at;

    switch (message) {
    case 0x12:
        actor_delete(actor);
        return 0;
    case 10:
        actor_play_sound(block->hit_sound, actor, 0, 0.0f, 0.0f, 0);
        strength = (float)data[0] / 20.0f;
        if (20.0f < strength)
            strength = 20.0f;
        else if (strength < 0.01f)
            strength = 0.01f;
        if (sender->attach)
            at = actor_target_position(sender->attach);
        else
            at = &sender->pos;
        water_shot_ripple(actor, at, strength);
        return 0;
    case 0x51:
        data[0] = block->state != 2;
        return 0;
    case 0x84:
        if (block->type == 0x62)
            data[0] = 0;
        else
            data[0] = block->state != 2;
        return 0;
    }
    return 0;
}
