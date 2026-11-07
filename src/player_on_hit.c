/* player_on_hit 0x13ecc8: message 10 (hit) on Nick: drains (type 9), stuns (type 0xc), lets an armour charge absorb the hit, takes the damage, spawns the hit's sparks / blood, then either reacts with a hit clip (state 0x38) and rumble or, at 0 hit points, starts the death (verified from the disassembly; the port's player-rules.md). */
#include "player.h"
#include "fx.h"
#include "attach.h"
#include "camera_scene.h"
#include "screenfx.h"
#include "hitflash.h"
#include "input.h"
#include "actor_update.h"

void frame_copy_matrix(RwMatrix *to, void *frame) AT(0x1073c0);
void RwMatrixInvert(RwMatrix *inverse, RwMatrix *matrix) AT(0x23c788);
void RwV3dTransformVectors(RwV3d *out, RwV3d *in, int count, RwMatrix *matrix) AT(0x23f4a0);
void shield_flash(Actor *actor, RwV3d *at, float a, float b, float c) AT(0x1b9d18);
void actor_set_chase_stick_steering(int on) AT(0x194c48);
int actor_take_damage(Actor *actor, Actor *source, int amount, int type);   /* 0x192eb0 */
void impact_sparks(RwV3d *position, int a1, int count, unsigned char *colour, RwV3d *normal, RwV3d *direction, int a6, float f12, float f13);   /* 0x1c43f0 */
void impact_spray(float speed, RwV3d *position, RwV3d *velocity, int count);   /* 0x1c30f8 */
void rumble_large(int pad, int strength, float seconds, float f13);   /* 0x1ac990 */
int rand_int_range(int lo, int hi);   /* 0x1cf6a0 */
float rand_float_range(float low, float high);   /* 0x1cf700 */
float anim_clip_length(AnimState *anim);   /* 0x19deb8 */

/* Normalises xyz of a 16-byte vector with VU0's vrsqrt, no guard (verified: the inline expansion at 0x13f1d0 and 0x13f2ec). */
static void normalize_rsqrt(float *v)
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

/* The hit clip for a side the sender gave (0..3), else the one player_hit_clip picks (verified). */
static int clip_for_side(Player *p, Actor *attacker, int *given, int *side, int *flag)
{
    *flag = 1;
    if (given && *given >= 0 && *given < 4) {
        *side = *given;
        return player_hit_side_clips[*given];
    }
    return player_hit_clip(p, attacker, side, flag);
}

/* The rumble strength: damage x a scale plus a spread, held to 60..255 (verified). */
static int rumble_strength(int damage)
{
    float f = (float)damage * hit_rumble_scale + (float)rand_int_range(-20, 20);

    if (255.0f < f)
        f = 255.0f;
    if (f < 60.0f)
        f = 60.0f;
    return (int)f;
}

void player_on_hit(Player *p, Actor *attacker, int *hit, int *given_side)
{
    Actor *actor = &p->actor;
    Actor *src;
    RwV3d point;                /* the hit's place on Nick */
    float tone;
    unsigned int colour, c;
    int joint, damage, react, type;
    float vec[4] __attribute__((aligned(16)));
    RwV3d dir, away;
    RwV3d *pos;
    int side, flag;
    int clip;

    {
        int *att = (int *)attacker->attach;

        if (att && att[4])
            src = (Actor *)att[4];
        else
            src = attacker->owner;
        if (!src)
            src = attacker;
    }
    if (src->kind == 6 && src->type != 0xc)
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
    colour = p->hit_colour;
    c = (unsigned char)(int)(tone * (float)((colour & 0xff0000) >> 16));
    c |= (unsigned int)(unsigned char)(int)(tone * (float)((colour & 0xff00) >> 8)) << 8;
    c |= (unsigned int)(unsigned char)(int)(tone * (float)(colour & 0xff)) << 16;
    c |= 0xffu << 24;
    impact_set_spray_colour(c);

    p->last_hit_type = hit[1];
    if (hit[1] == 9) {
        p->drain_gauge = p->drain_gauge - (float)hit[0] * 0.033333335f * 0.01f;
        if (p->drain_gauge <= 0.0f)
            actor->flags2 |= 2;
        return;
    }
    if (hit[1] == 0xc) {
        AnimState *anim;

        if (p->health <= 0)
            return;
        if (p->state == 0x1c)
            return;
        if (p->state == 0x15)
            return;
        anim = actor->anim;
        p->state = 0x1c;
        player_down_flag = 0;
        player_stun_timer = (float)hit[0];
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
    if (p->saved_224 != 0) {
        RwMatrix m, inverse;
        float scale;

        p->stats[1] = (unsigned short)p->saved_228;
        pos = attacker->attach ? actor_target_position(attacker->attach) : &attacker->pos;
        {
            RwV3d *mine = actor->attach ? actor_target_position(actor->attach) : &actor->pos;

            vec[0] = pos->x - mine->x;
            vec[1] = 0.0f;
            vec[2] = pos->z - mine->z;
        }
        vec3_normalize_unguarded((RwV3d *)vec);
        scale = armour_flash_a * 0.5f;
        vec[2] = vec[2] * scale;
        vec[0] = vec[0] * scale;
        vec[1] = vec[1] * scale;
        vec[1] = vec[1] + actor->height * 0.5f;
        frame_copy_matrix(&m, actor->attach ? path_point_position(actor->attach) : (void *)&actor->right);
        RwMatrixInvert(&inverse, &m);
        RwV3dTransformVectors((RwV3d *)vec, (RwV3d *)vec, 1, &inverse);
        shield_flash(actor, (RwV3d *)vec, armour_flash_a, armour_flash_b, armour_flash_c);
        actor_play_sound(p->armour_sound, 0, 0, 0, 0.0f, 0.0f);
        p->saved_224 = p->saved_224 - 1;
    }
    damage = actor_take_damage(actor, attacker, hit[0], hit[1]);
    hit[0] = damage;
    type = hit[1];
    if (damage == 0) {
        if (type > 0 && (type < 3 || type == 5)) {
            pos = attacker->attach ? actor_target_position(attacker->attach) : &attacker->pos;
            dir.x = point.x - pos->x;
            dir.y = point.y - pos->y;
            dir.z = point.z - pos->z;
            away.x = -dir.x;
            away.y = -dir.y;
            away.z = -dir.z;
            impact_sparks(&point, 3, 8, 0, &dir, &away, 0, 2.0f, 4.905f);
        }
    } else if (type == 3 || type == 6) {
        pos = attacker->attach ? actor_target_position(attacker->attach) : &attacker->pos;
        vec[0] = point.x - pos->x;
        vec[1] = 0.0f;
        vec[2] = point.z - pos->z;
        normalize_rsqrt(vec);
        dir.x = vec[0] * 0.025f;
        dir.y = vec[1] * 0.025f;
        dir.z = vec[2] * 0.025f;
        ((void (*)(RwV3d *, RwV3d *, int))impact_player_hit_hook)(&point, &dir, 200);
    } else if (type == 1) {
        pos = attacker->attach ? actor_target_position(attacker->attach) : &attacker->pos;
        vec[0] = pos->x - point.x;
        vec[1] = 0.0f;
        vec[2] = pos->z - point.z;
        normalize_rsqrt(vec);
        dir.x = vec[0] * 2.5f;
        dir.y = vec[1] * 2.5f;
        dir.z = vec[2] * 2.5f;
        impact_spray(5.0f, &point, &dir, 20);
        dir.x = dir.x * -2.0f;
        dir.y = dir.y * -2.0f;
        dir.z = dir.z * -2.0f;
        impact_spray(10.0f, &point, &dir, 40);
    } else if (type == 5) {
        impact_sparks(&point, 6, 20, 0, 0, 0, 0, 2.0f, 4.905f);
    }

    if (p->health > 0) {
        if (weapon_beam_suspended)
            return;
        if (damage <= 0 && type != 5)
            return;
        react = 0;
        if (type == 11 || type == 13) {
            react = !(0.0f < player_cooldown);
        } else if (type != 0) {
            if (p->armed == 0 || type == 5)
                react = 1;
            else
                react = (unsigned int)(rand_int_range(0, 100) - 51) < 29;
        }
        if (!react) {
            rumble_large(0, rumble_strength(damage), hit_rumble_seconds, 0.0f);
            return;
        }
        clip = clip_for_side(p, attacker, given_side, &side, &flag);
        if (clip != 0 && p->state != 0x38) {
            int st;

            actor_start_clip(actor, clip, flag ? 0x12 : 2);
            actor->flags |= 0x400000;
            rumble_large(0, rumble_strength(damage), hit_rumble_seconds, 0.0f);
            rumble_small_pulse(0, hit_rumble_seconds);
            screen_hit_flash_start(side, anim_clip_length(actor->anim));
            st = p->state;
            if (st != 0x10 && st != 0x12) {
                if ((unsigned int)(st - 0x1f) < 7)
                    p->state_return = 1;
                else
                    p->state_return = st;
            }
            p->state = 0x38;
            actor->anim->state = 1;
            player_state_machine(p);
            actor_anim_tick(actor);
        }
        player_cooldown = rand_float_range(5.0f, 10.0f);
        return;
    }

    if (weapon_beam_suspended || player_scope_pending_end)
        player_scope_camera_end();
    cinematic_mode_set(2);
    if (p->weapon) {
        Weapon *w = p->weapon;

        p->weapon = 0;
        w->actor.flags |= 8;
    }
    clip = clip_for_side(p, attacker, given_side, &side, &flag);
    if (clip == 0) {
        p->state = 1;
        clip = player_hit_clip(p, attacker, &side, &flag);
    }
    actor_start_clip(actor, clip, 0x12);
    actor->flags |= 0x1000000;
    actor->anim->state = 1;
    p->script = 0;
    p->field_210 = 0;
    p->state_return = 0x15;
    p->state = 0x38;
    actor_set_chase_stick_steering(0);
    actor->flags |= 0x400000;
    player_state_machine(p);
    actor_anim_tick(actor);
}
