/* player_choose_idle_clip 0x1375b8: UNCHECKED (match_check.py: NO MATCH, 23 words differ, ours 268 words, original
 * 268; making the eight special clip values a switch shares their mode-setting body and takes 56 words off the
 * gap. What is left: GCC turns those values into a range tree where the original compares each one, and it still
 * uses a movz on the reloaded e->clip where the original branches. 2026-11-20: was a forced match, its two empty
 * asms dropped by the owner's rule of 2026-11-19). The forced match's notes: the
 * walk is a do/while behind one 'if (count != 0)' guard instead of a for loop, so the count test is the block's
 * branch, 'changed = 0' fills its delay slot and 'e = table' follows it.
 * Nick's idle upkeep, run each update in his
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
    int count, cur, base, changed, mode, last, found, weapon;
    int n;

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
        int i;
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
        RwV3d *lpos = &actor->last_pos;
        int same = pos->x == lpos->x && pos->y == lpos->y && pos->z == lpos->z;

        if (same) {
            int i;
            for (i = 0; i < count; i++) {
                if (table[i].clip == cur) {
                    base = table[i].from_a;
                    break;
                }
            }
        }
    }
    n = 0;
    changed = 0;
    /* The walk's one count guard, then a do/while: the original has the guard as
     * the block's branch with `changed = 0` in its delay slot and `e = table`
     * after it. A `for` loop adds a second, identical count test of its own. */
    if (count != 0) {
        e = table;
        do {
            if (e->from_a != base && e->from_b != base)
                goto next;
            if (!(e->gap < (float)update_counter * FRAME_TIME - e->last_start))
                goto next;
            if (!((float)rand() * 4.656613e-10f < e->chance))
                goto next;
            if (anim_clip_lookup(e->clip, actor->model) != 0 && e->clip != cur) {
                int clip = e->clip;
                changed = 1;
                switch (cur) {
                case 0x95: case 0x9d: case 0xc9: case 0xc8:
                case 0xe8: case 0xe9: case 0xe6: case 0xe7:
                    if (clip == 0x9b) {
                        mode = 0x40;
                    } else {
                        mode = 0x11;
                    }
                    break;
                default:
                    mode = 0x11;
                    break;
                }
                if (clip == base && base != 0x9b)
                    mode |= 0x40;
                actor_start_clip(actor, e->clip, mode);
                e->last_start = (float)update_counter * FRAME_TIME;
            }
            break;
        next:
            n++;
            e++;
        } while (n < count);
    }
    if (!changed && cur != base)
        actor_start_clip(actor, base, 0x11);
}
