/* weapon_spend_rounds 0x148408: UNCHECKED (match_check.py: NO MATCH, 4 words differ, ours 83 words, original 83;
 * the ammo count and the clip size swap v0 and v1, which reverses the subtraction's operands; 2026-11-20: was a
 * forced match, its register pin dropped by the owner's rule of 2026-11-19). The forced match's notes: the block
 * base at actor +0x168 gives the block-relative offsets, mode_flags is read twice (the second read of
 * actor->attach becomes a copy), the else arm reloads mode_flags too (dead there, CSE drops it) so the reload
 * keeps s1 with no join copy, and the count is pinned to $2.
 * A shot spends its rounds. Mode_flags bit 0x4000: the rounds come from the
 * holder's reserve (message 10 with the cost); else the loaded count (+0x18c)
 * drops by the cost (+0x190, or the alternate's +0x1c0 when mode_flags is
 * negative). Then, if the shot's rate is above 1e-6, the wait before the next
 * shot is set to 1 / rate: +0x230 from +0x1a8 (primary), or when negative
 * +0x230 / +0x234 from +0x1d8 (bit 0x20000 picks +0x230).
 *
 * The original reaches the weapon's own words through a base at actor +0x168 (a1 copied from
 * a0, s0 = a1 + 360), reads actor->attach twice (the second read is a copy) and reloads
 * mode_flags on both arms: the else arm's reload is dead and CSE drops it, which is what
 * keeps the reloaded value in s1 with no join copy. */
#include "weapon.h"
#include "attach.h"

/* The weapon's data block from +0x168, reached through a pointer to it:
 * field offsets are relative to the block, the Weapon offset in the comment. */
typedef struct WeaponBlock {
    char unknown_00[0x1c];
    unsigned int mode_flags;     /* +0x1c = Weapon.mode_flags */
    char unknown_20[0x04];
    int ammo;                    /* +0x24 = Weapon.ammo */
    int cost;                    /* +0x28 = Weapon.cost */
    char unknown_2c[0x14];
    float fire_rate;             /* +0x40 = Weapon.fire_rate */
    char unknown_44[0x14];
    int alt_cost;                /* +0x58 = Weapon.alt_cost */
    char unknown_5c[0x14];
    float alt_fire_rate;         /* +0x70 = Weapon.alt_fire_rate */
    char unknown_74[0x54];
    float wait;                  /* +0xc8 = Weapon.wait */
    float alt_wait;              /* +0xcc = Weapon.alt_wait */
} WeaponBlock;

void weapon_spend_rounds(Weapon *weapon)
{
    Actor *actor = &weapon->actor;
    WeaponBlock *data = (WeaponBlock *)ACTOR_DATA(actor);
    unsigned int flags = data->mode_flags;
    int message[3];

    if (flags & 0x4000) {
        if (!actor->attach)
            return;
        message[0] = ((int)flags < 0) ? data->alt_cost : data->cost;
        message[1] = 0;
        message[2] = 0;
        if (actor->attach)
            actor_send_message(((Attach *)actor->attach)->parent, actor, MSG_HIT, (int)message, 0);
        flags = data->mode_flags;
    } else {
        short ammo;
        ammo = data->ammo;
        data->ammo = ammo - (((int)flags < 0) ? data->alt_cost : data->cost);
        flags = data->mode_flags;
    }

    if ((int)flags >= 0) {
        if (data->fire_rate > 1e-6)
            data->wait = 1.0f / data->fire_rate;
    } else {
        if (data->alt_fire_rate > 1e-6) {
            if (flags & 0x20000)
                data->wait = 1.0f / data->alt_fire_rate;
            else
                data->alt_wait = 1.0f / data->alt_fire_rate;
        }
    }
}
