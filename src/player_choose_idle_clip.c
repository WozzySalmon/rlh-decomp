/* player_choose_idle_clip 0x1375b8: byte for byte the original's (match_check.py: MATCH, 2026-12-24, since it is an
 * ordinary loop over the table with one test of the eight clips).
 * Nick's idle upkeep, run each update in his standing state. Picks the idle table by what he holds (none, a weapon
 * not drawn, a weapon drawn), keeps a clip of the table that is playing, and otherwise loops the table's first clip;
 * the idle variants (a record whose from-clip is the one to return to, whose gap has passed and whose chance is
 * rolled) start their clip over it. With player_idle_frozen set it only loops the first clip. */
#include "player.h"
#include "screen.h"
#include "system.h"
#include "anim.h"


void player_choose_idle_clip(Player *p)
{
    Actor *actor = &p->actor;
    char *record = ACTOR_DATA(actor);
    PlayerIdleVariant *table;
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
    changed = 0;
    for (n = 0; n < count; n++) {
        if (table[n].from_a != base && table[n].from_b != base)
            continue;
        if (!(table[n].gap < (float)update_counter * FRAME_TIME - table[n].last_start))
            continue;
        if (!((float)rand() * 4.656613e-10f < table[n].chance))
            continue;
        if (anim_clip_lookup(table[n].clip, actor->model) != 0 && table[n].clip != cur) {
            changed = 1;
            if ((cur == 0x95 || cur == 0x9d || cur == 0xc9 || cur == 0xc8 || cur == 0xe8 || cur == 0xe9 ||
                 cur == 0xe6 || cur == 0xe7) && table[n].clip == 0x9b)
                mode = 0x40;
            else
                mode = 0x11;
            if (table[n].clip == base && base != 0x9b)
                mode |= 0x40;
            actor_start_clip(actor, table[n].clip, mode);
            table[n].last_start = (float)update_counter * FRAME_TIME;
        }
        break;
    }
    if (!changed && cur != base)
        actor_start_clip(actor, base, 0x11);
}
