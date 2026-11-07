/* player_choose_idle_clip 0x1375b8: Nick's idle upkeep, run each update in his
 * standing state. Picks the idle table by what he holds (none, a weapon not
 * drawn, a weapon drawn), keeps a clip of the table that is playing, and otherwise
 * loops the table's first clip; the idle variants (a record whose from-clip is
 * the one to return to, whose gap has passed and whose chance is rolled) start
 * their clip over it. With player_idle_frozen set it only loops the first clip. */
#include "player.h"
#include "screen.h"

int rand(void);
int anim_clip_lookup(int clip, int group);
float anim_clip_length(AnimState *anim);
RwV3d *actor_target_position(void *target);
int actor_clip_frame(Actor *actor);

void player_choose_idle_clip(Player *p)
{
    Actor *actor = &p->actor;
    PlayerIdleVariant *table, *e;
    int count, cur, base, i, changed, mode, last, from;

    cur = actor->anim->clip;
    if (p->weapon == 0) {
        table = player_idle_unarmed;
        count = 1;
    } else if (p->armed == 0) {
        table = player_idle_armed;
        count = 3;
    } else {
        table = player_idle_aiming;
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
        for (i = 0; i < count; i++)
            if (table[i].clip == cur)
                return;
    }
    if (actor->anim->clip == 0)
        actor_start_clip(actor, base, 0x11);
    {
        RwV3d *pos = actor->attach ? actor_target_position(actor->attach) : &actor->pos;

        if (pos->x == actor->last_pos.x && pos->y == actor->last_pos.y && pos->z == actor->last_pos.z) {
            for (i = 0; i < count; i++) {
                if (table[i].clip == cur) {
                    base = table[i].from_a;
                    break;
                }
            }
        }
    }
    changed = 0;
    for (i = 0; i < count; i++) {
        e = &table[i];
        if (e->from_a != base && e->from_b != base)
            continue;
        if (!(e->gap < (float)update_counter * FRAME_TIME - e->last_start))
            continue;
        if (!((float)rand() * 4.656613e-10f < e->chance))
            continue;
        if (anim_clip_lookup(e->clip, actor->model) != 0 && e->clip != cur) {
            changed = 1;
            mode = 0x11;
            if (cur == 0x95 || cur == 0x9d || cur == 0xc9 || cur == 0xc8 || cur == 0xe8 || cur == 0xe9 ||
                cur == 0xe6 || cur == 0xe7)
                mode = e->clip == 0x9b ? 0x40 : 0x11;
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
