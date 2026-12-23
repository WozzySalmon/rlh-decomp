/* player_choose_idle_clip 0x1375b8: UNCHECKED (match_check.py: NO MATCH, 38 words differ, ours 268 words, original 268; the third loop's preheader puts `e = table` and `n = 0` on opposite sides of its count test from the original, which also leaves the idle table in $20 where the original reuses $21 and moves the count, the changed flag and 155 up to $21-$23; in the first loop the found flag and the anim pointer swap $5/$6). Nick's idle upkeep, run each update in his
 * standing state. Picks the idle table by what he holds (none, a weapon not
 * drawn, a weapon drawn), keeps a clip of the table that is playing, and otherwise
 * loops the table's first clip; the idle variants (a record whose from-clip is
 * the one to return to, whose gap has passed and whose chance is rolled) start
 * their clip over it. With player_idle_frozen set it only loops the first clip. */
#include "player.h"
#include "screen.h"
#include "system.h"
#include "anim.h"


void player_choose_idle_clip(Player *p)
{
    Actor *actor = &p->actor;
    char *record = ACTOR_DATA(actor);
    PlayerIdleVariant *table, *e;
    int count, cur, base, i, n, changed, mode, last, found, weapon;

    cur = actor->anim->clip;
    weapon = *(int *)(record + 0x74);   /* the held weapon actor (Player.weapon, +0x1dc from p); 0 none */
    if (weapon != 0) {
        if (*(int *)(record + 0xa0) != 0)   /* armed (Player.armed) */
            table = player_idle_aiming;
        else
            table = player_idle_armed;
    } else {
        table = player_idle_unarmed;
    }
    if (weapon != 0) {
        if (*(int *)(record + 0xa0) != 0)   /* armed (Player.armed) */
            count = 1;
        else
            count = 3;
    } else {
        count = 1;
    }
    base = table[0].clip;
    if (player_idle_frozen) {
        if (cur != base)
            actor_start_clip(actor, base, 0x11);
        return;
    }
    last = (int)(anim_clip_length(actor->anim) * 30.0f);
    if (actor_clip_frame(actor) != last && actor->anim->clip != 0) {
        found = 0;
        for (i = 0; i < count; i++) {
            if (table[i].clip == cur) {
                found = 1;
                break;
            }
        }
        if (found)
            return;
    }
    if (actor->anim->clip == 0)
        actor_start_clip(actor, base, 0x11);
    {
        RwV3d *pos = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
        RwV3d *last = &actor->last_pos;
        int same = pos->x == last->x && pos->y == last->y && pos->z == last->z;

        if (same) {
            for (i = 0; i < count; i++) {
                if (table[i].clip == cur) {
                    base = table[i].from_a;
                    break;
                }
            }
        }
    }
    changed = 0;
    for (n = 0, e = table; n < count; n++, e++) {
        if (e->from_a != base && e->from_b != base)
            continue;
        if (!(e->gap < (float)update_counter * FRAME_TIME - e->last_start))
            continue;
        if (!((float)rand() * 4.656613e-10f < e->chance))
            continue;
        if (anim_clip_lookup(e->clip, actor->model) != 0 && e->clip != cur) {
            changed = 1;
            if (cur == 0x95 || cur == 0x9d || cur == 0xc9 || cur == 0xc8 || cur == 0xe8 || cur == 0xe9 ||
                cur == 0xe6 || cur == 0xe7) {
                if (*(volatile int *)&e->clip == 0x9b) {   /* nudge: the original reloads the clip here (its lw at +364), so the mode test must not share the earlier load */
                    mode = 0x40;
                } else {
                    mode = 0x11;
                    asm volatile("" ::: "memory");
                }
            } else {
                mode = 0x11;
            }
            if (e->clip == base && base != 0x9b)
                mode |= 0x40;
            actor_start_clip(actor, e->clip, mode);
            e->last_start = (float)update_counter * FRAME_TIME;
        }
        break;
    }
    if (!changed && cur != base)
        actor_start_clip(actor, base, 0x11);
}
