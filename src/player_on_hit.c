/* player_on_hit 0x13ecc8: byte for byte the original's (match_check.py: MATCH, 2026-11-15, since the two vectors
 * are separate 16-byte locals (not one array), a plain pointer to the second vector, the hit point read through a
 * pointer local, the source-actor choice as an inlined function with returns, the side-clip choice written out in
 * both places (no pointer parameters), a separate clip variable in the death path, and rumble_small_pulse's third
 * argument (1)).
 * Message 10 (hit) on Nick: drains (type 9), stuns (type 0xc), lets an armour charge absorb the hit, takes the
 * damage, spawns the hit's sparks / blood, then either reacts with a hit clip (PLAYER_HIT_REACTION) and rumble or, at 0 hit
 * points, starts the death (verified from the disassembly; the port's player-rules.md). */
#include "player.h"
#include "actor_kind.h"
#include "joint_pose.h"
#include "fx.h"
#include "attach.h"
#include "camera_scene.h"
#include "screenfx.h"
#include "hitflash.h"
#include "input.h"
#include "actor_update.h"
#include "script_actions.h"
#include "renderware.h"
#include "actor.h"
#include "rand.h"
#include "ammo.h"
#include "shield.h"

/* The 4-byte colour impact_set_spray_colour takes by value (the original copies it into a word, verified at 0x13eea4). */
typedef struct { unsigned char c[4]; } Colour4;

/* Nick's data block at actor +0x168, the fields this function reads (offsets from the block; the Player member's
 * offset in the comment). */
typedef struct PlayerHitData {
    char unknown_00[0x34];       /* +0x00..+0x33 Player's words before hit_colour; not read here (verified) */
    unsigned int hit_colour;     /* +0x34 hit_colour (+0x19c) */
    char unknown_38[0x4c - 0x38];   /* +0x38..+0x4b Player's shadow, body_mass and unused words; not read here
                                     * (verified) */
    void *script;                /* +0x4c script (+0x1b4) */
    char unknown_50[0x60 - 0x50];   /* +0x50..+0x5f Player's script_count to script_flags and +0x1c4; not read here
                                     * (verified) */
    float fade_in;               /* +0x60 (+0x1c8) 0..1 how faded in he is; hit type 9 lowers it, and at 0 or less
                                  * flags2 bit 2 hides him (verified: actor_tick_timers, player_on_hit) */
    char unknown_64[0x74 - 0x64];   /* +0x64..+0x73 Player's cooldown to watched; not read here (verified) */
    Weapon *weapon;              /* +0x74 weapon (+0x1dc) */
    char unknown_78[0x90 - 0x78];   /* +0x78..+0x8f Player's listener to path_walk; not read here (verified) */
    int last_hit_type;           /* +0x90 last_hit_type (+0x1f8) */
    char unknown_94[0xa0 - 0x94];   /* +0x94..+0x9f the two shadow lights and voice_over; not read here (verified) */
    int armed;                   /* +0xa0 armed (+0x208) */
    char unknown_a4[0xa8 - 0xa4];   /* +0xa4 Player.upper_request; not read here (verified) */
    int choice_args;             /* +0xa8 choice_args (+0x210): message 0x44's data, cleared when he dies (verified:
                                  * player_on_hit, player_message) */
    char unknown_ac[0xbc - 0xac];   /* +0xac..+0xbb Player.unknown_214; not read here (verified) */
    int armor_charges;           /* +0xbc (+0x224) armour charges: each hit uses one while nonzero (verified:
                                  * player_on_hit) */
    unsigned int armor_reduction;   /* +0xc0 (+0x228) damage the worn armour takes off each hit: the stat block's armor
                                     * while charges last (verified: player_on_hit) */
    char unknown_c4[0xc8 - 0xc4];   /* +0xc4 Player.unknown_22c; not read here (verified) */
    int armour_sound;            /* +0xc8 armour_sound (+0x230) */
} PlayerHitData;

OWN(0x40f750, int player_down_flag);
OWN(0x40f754, float player_cooldown);
OWN(0x40f7dc, float armour_flash_a);
OWN(0x40f7e0, float armour_flash_c);
OWN(0x40f7e8, float hit_rumble_scale);
OWN(0x40f7ec, float hit_rumble_seconds);

/* Normalises xyz of a 16-byte vector with VU0's vrsqrt, no guard (verified: the inline expansion at 0x13f1d0 and 0x13f2ec). */
static __inline__ void normalize_rsqrt(float *v)
{
    __asm__ __volatile__(
        "lqc2 $vf5, 0(%0)\n\t"
        "vmul.xyz $vf4, $vf5, $vf5\n\t"
        "vaddy.x $vf4, $vf4, $vf4\n\t"
        "vaddz.x $vf4, $vf4, $vf4\n\t"
        "vrsqrt Q, $vf0w, $vf4x\n\t"
        "vwaitq\n\t"
        "vmulq.xyz $vf5, $vf5, Q\n\t"
        "vnop\n\t"
        "sqc2 $vf5, 0(%0)"
        : : "r"(v) : "memory");
}

/* The rumble strength: damage x a scale plus a spread, held to 60..255 (verified). */
static __inline__ int rumble_strength(int damage)
{
    float f = (float)damage * hit_rumble_scale + (float)rand_int_range(-20, 20);

    f = (255.0f < f) ? 255.0f : f;
    f = (f < 60.0f) ? 60.0f : f;
    return (int)f;
}

/* The actor a hit is blamed on: the one the attacker is attached to, else its owner, else the attacker. */
static __inline__ Actor *hit_source(Actor *attacker)
{
    if (attacker->attach && ((Attach *)attacker->attach)->parent)
        return ((Attach *)attacker->attach)->parent;
    if (attacker->owner)
        return attacker->owner;
    return attacker;
}

void player_on_hit(Player *p, Actor *attacker, int *hit, int *given_side)
{
    Actor *actor = &p->actor;
    PlayerHitData *d = (PlayerHitData *)ACTOR_DATA(actor);
    Actor *src;
    RwV3d point;                /* the hit's place on Nick, sp+0 */
    Colour4 colour;             /* the spray colour, sp+16 */
    float va[4] __attribute__((aligned(16)));   /* a direction, sp+32 (inferred: two separate 16-byte slots; as one array the compiler kept a saved register for its base that the original doesn't have) */
    float vb[4] __attribute__((aligned(16)));   /* the vector it is made from or its opposite, sp+48 */
    RwV3d offset;               /* sp+64 */
    RwV3d knock;                /* sp+80 */
    RwMatrix inverse;           /* sp+96 */
    RwMatrix world;             /* sp+160 */
    float tone, scale;
    int joint, damage, react, clip;

    src = hit_source(attacker);
    if (src->kind == KIND_NPC && src->type != 0xc)
        return;
    joint = hit[2];
    if (!joint)
        joint = 1001;
    actor_joint_world_position(actor, joint, &point);

    tone = actor->tone_a + actor->tone_b;
    if (tone < 0.0f)
        tone = 0.0f;
    else if (1.0f < tone)
        tone = 1.0f;
    {
        unsigned int rgb = d->hit_colour;

        colour.c[2] = (unsigned char)(int)(tone * (float)(rgb & 0xff));
        colour.c[1] = (unsigned char)(int)(tone * (float)((rgb & 0xff00) >> 8));
        colour.c[0] = (unsigned char)(int)(tone * (float)((rgb & 0xff0000) >> 16));
        colour.c[3] = 0xff;
        *(Colour4 *)va = colour;   /* the original copies the record into the vector block, verified at 0x13eea4 */
        ((void (*)(Colour4))impact_set_spray_colour)(*(Colour4 *)va);
    }

    d->last_hit_type = hit[1];
    if (hit[1] == 9) {
        d->fade_in = d->fade_in - (float)hit[0] * 0.033333335f * 0.01f;
        if (d->fade_in <= 0.0f)
            actor->flags2 |= 2;
        return;
    }
    if (hit[1] == 0xc) {
        AnimState *anim;

        if (p->health <= 0)
            return;
        if (p->state == PLAYER_STUNNED)
            return;
        if (p->state == PLAYER_DEAD)
            return;
        anim = actor->anim;
        player_stun_timer = (float)hit[0];
        p->state = PLAYER_STUNNED;
        player_down_flag = 0;
        if (anim->upper_playing == 0)
            return;
        if (anim->upper_mode & 0x100)
            return;
        actor_start_clip(actor, anim->upper_clip, 0x100);
        return;
    }
    if (p->health <= 0)
        return;
    p->stats[1] = 0;
    if (d->armor_charges != 0) {
        RwV3d *pos, *mine;

        p->stats[1] = (unsigned short)d->armor_reduction;
        pos = attacker->attach ? actor_target_position(attacker->attach) : &attacker->pos;
        mine = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
        {
            float ox = pos->x - mine->x;
            float oz = pos->z - mine->z;

            offset.x = ox;
            offset.y = 0.0f;
            offset.z = oz;
        }
        vec3_normalize_unguarded(&offset);
        scale = armour_flash_a * 0.5f;
        offset.x = offset.x * scale;
        offset.y = offset.y * scale;
        offset.z = offset.z * scale;
        knock = offset;
        *(RwV3d *)vb = knock;
        vb[1] = vb[1] + actor->height * 0.5f;
        frame_copy_matrix(&world, actor->attach ? path_point_position(actor->attach) : (void *)&actor->right);
        RwMatrixInvert(&inverse, &world);
        RwV3dTransformVectors((RwV3d *)vb, (RwV3d *)vb, 1, &inverse);
        shield_flash(actor, (RwV3d *)vb, armour_flash_a, armour_flash_b, armour_flash_c);
        actor_play_sound(d->armour_sound, 0, 0, 0.0f, 0.0f, 0);
        d->armor_charges = d->armor_charges - 1;
    }
    damage = actor_take_damage(actor, attacker, hit[0], hit[1], 0);
    hit[0] = damage;
    if (damage != 0) {
        switch (hit[1]) {
        case 1:
            {
                RwV3d *pos = attacker->attach ? actor_target_position(attacker->attach) : &attacker->pos;

                float *pa;

                float ox = pos->x - point.x;
                float oz = pos->z - point.z;

                va[0] = ox;
                va[1] = 0.0f;
                va[2] = oz;
                pa = vb;   /* the original reads and writes the second vector's y and z through this pointer (verified: 4(v0), 8(v0)) */
                vb[0] = va[0];
                pa[1] = va[1];
                pa[2] = va[2];
                normalize_rsqrt(pa);
                va[0] = vb[0];
                va[1] = pa[1];
                va[2] = pa[2];
                va[0] = va[0] * 2.5f;
                va[1] = va[1] * 2.5f;
                va[2] = va[2] * 2.5f;
                impact_spray(5.0f, &point, (RwV3d *)va, 20);
                va[0] = va[0] * -2.0f;
                va[1] = va[1] * -2.0f;
                va[2] = va[2] * -2.0f;
                impact_spray(10.0f, &point, (RwV3d *)va, 40);
            }
            break;
        case 3:
        case 6:
            {
                RwV3d *pt;
                RwV3d *pos;
                float *pa;
                float ox, oz;

                pt = &point;   /* the original reads the hit point through a pointer kept in a saved register (verified: 8(s0), 0(s0)) */
                pos = attacker->attach ? actor_target_position(attacker->attach) : &attacker->pos;
                ox = pt->x - pos->x;
                oz = pt->z - pos->z;

                va[0] = ox;
                va[1] = 0.0f;
                va[2] = oz;
                pa = vb;
                vb[0] = va[0];
                pa[1] = va[1];
                pa[2] = va[2];
                normalize_rsqrt(pa);
                va[0] = vb[0];
                va[1] = pa[1];
                va[2] = pa[2];
                va[0] = va[0] * 0.025f;
                va[1] = va[1] * 0.025f;
                va[2] = va[2] * 0.025f;
                ((void (*)(RwV3d *, RwV3d *, int))impact_player_hit_hook)(&point, (RwV3d *)va, 200);
            }
            break;
        case 5:
            impact_sparks(&point, 6, 2.0f, 20, 4.905f, 0, 0, 0, 0);
            break;
        }
    } else if (hit[1] > 0 && (hit[1] < 3 || hit[1] == 5)) {
        RwV3d *pt;
        RwV3d *pos;

        pt = &point;   /* the same pointer in the sparks block (verified: s0 set before the call) */
        pos = attacker->attach ? actor_target_position(attacker->attach) : &attacker->pos;
        {
            float dx = pt->x - pos->x;
            float dy = pt->y - pos->y;
            float dz = pt->z - pos->z;

            va[0] = dx;
            va[1] = dy;
            va[2] = dz;
            vb[0] = -dx;
            vb[1] = -dy;
            vb[2] = -dz;
        }
        impact_sparks(&point, 3, 2.0f, 8, 4.905f, 0, (RwV3d *)va, (RwV3d *)vb, 0);
    }

    if (p->health > 0) {
        if (scope_view_active)
            return;
        if (damage <= 0 && hit[1] != 5)
            return;
        react = 0;
        if (hit[1] == 11 || hit[1] == 13) {
            react = (player_cooldown <= 0.0f);
        } else if (hit[1] != 0) {
            if (d->armed == 0 || hit[1] == 5)
                react = 1;
            else
                react = (unsigned int)(rand_int_range(0, 100) - 51) < 29;
        }
        if (react) {
            int side, flag;

            flag = 1;
            if (given_side && *given_side >= 0 && *given_side < 4) {
                side = *given_side;
                clip = player_hit_side_clips[*given_side];
            } else {
                clip = player_hit_clip(p, attacker, &side, &flag);
            }
            if (clip != 0 && p->state != PLAYER_HIT_REACTION) {
                int st;
                float len;

                actor_start_clip(actor, clip, flag ? 0x12 : 2);
                actor->flags |= 0x400000;
                rumble_large(0, rumble_strength(damage), hit_rumble_seconds, 0.0f);
                rumble_small_pulse(0, hit_rumble_seconds, 1);
                len = anim_clip_length(actor->anim);
                screen_hit_flash_start(side, len);
                st = p->state;
                if (st != PLAYER_ONESHOT_CLIP && st != PLAYER_UPPER_ONCE) {
                    if ((unsigned int)(st - 0x1f) < 7)
                        p->state_return = PLAYER_IDLE;
                    else
                        p->state_return = st;
                }
                p->state = PLAYER_HIT_REACTION;
                actor->anim->state = UPPER_HOLD;
                player_state_machine(p);
                actor_anim_tick(actor);
            }
            player_cooldown = rand_float_range(5.0f, 10.0f);
        } else {
            rumble_large(0, rumble_strength(damage), hit_rumble_seconds, 0.0f);
        }
        return;
    }

    if (scope_view_active || player_scope_pending_end)
        player_scope_camera_end();
    cinematic_mode_set(2);
    if (d->weapon) {
        Weapon *w = d->weapon;

        d->weapon = 0;
        w->actor.flags |= 8;
    }
    {
        int side, flag, dclip;

        flag = 1;
        if (given_side && *given_side >= 0 && *given_side < 4) {
            side = *given_side;
            dclip = player_hit_side_clips[*given_side];
        } else {
            dclip = player_hit_clip(p, attacker, &side, &flag);
        }
        if (dclip != 0) {
            actor_start_clip(actor, dclip, 0x12);
        } else {
            p->state = PLAYER_IDLE;
            actor_start_clip(actor, player_hit_clip(p, attacker, &side, &flag), 0x12);
        }
    }
    actor->flags |= 0x1000000;
    actor->anim->state = UPPER_HOLD;
    d->script = 0;
    d->choice_args = 0;
    p->state_return = PLAYER_DEAD;
    p->state = PLAYER_HIT_REACTION;
    actor_set_chase_stick_steering(0);
    actor->flags |= 0x400000;
    player_state_machine(p);
    actor_anim_tick(actor);
}
