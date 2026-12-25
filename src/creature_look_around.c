/* creature_look_around 0x11a110: byte for byte the original's (match_check.py: MATCH, 2026-11-16, the flag word at
 * actor+0x14 read through a pointer type, so its load does not share the armour stores' alias set).
 * State 0x29's update (looking around, as the Brute does): with the type record's sight ranges set to 8 and 4 for
 * the call, searches for a target; with none it idles (clip 1) and fidgets, with one within 2.0 and of type 1 it
 * attacks it, else turns towards it. Restores the ranges; always returns 0. */
#include "cone.h"
#include "creature.h"

#define D(type, off) (*(type *)(data + (off)))


int creature_look_around(Creature *creature)
{
    char *data = ACTOR_DATA(creature);   /* the original works from the data block's address */
    /* The two saved ranges go in one 48-byte local area, near at sp+0x14 and sight at sp+0x1c of it (verified
     * against the original's stores); named locals alone never give that frame. */
    struct { char pad0[20]; unsigned int saved_near; char pad1[4]; unsigned int saved_sight; char pad2[32]; } saved;
    int fidget;
    int flag;
    RwV3d *p, *q;
    Actor *found;
    int clip;

    D(unsigned int, 0xd0) = 0;              /* ai_flags */
    saved.saved_sight = creature->armor->far_range;
    saved.saved_near = creature->armor->near_range;
    creature->route_goal = 0;
    creature->armor->far_range = 4;
    creature->armor->near_range = 8;
    /* nudge: the word at actor+0x14 is read through a pointer type so its load gets a pointer's alias set; written
     * as an int load it shares the armour stores' set and sched1 hoists those in front of it (3 words out). */
    flag = (int)ACTOR_FIELD(D(CreatureLink *, 0xe4)->actor, void *, 0x14);
    found = actor_find_target((Actor *)creature, 3, 0, flag, creature->armor->view_angle, 999.9f);
    if (found) {
        p = creature->attach ? actor_target_position(creature->attach) : &creature->pos;
        q = found->attach ? actor_target_position(found->attach) : &found->pos;
        if (vec3_distance(p, q) <= 2.0f && found->type == 1)
            creature_attack_target(creature, found);
        else
            actor_look_at_actor((Actor *)creature, found, 20.0f);
    } else {
        clip = creature->anim->clip;
        if (clip != 1) {
            if (!(creature->flags & ACTOR_CLIP_ONCE))
                actor_start_clip((Actor *)creature, 1, 17);
        } else if (D(Actor *, 0x70) == 0 && actor_clip_frame((Actor *)creature) == clip) {
            fidget = creature_pick_idle_fidget(creature, creature_idle_fidget_clips);
            if (fidget)
                actor_start_clip((Actor *)creature, fidget, 18);
        }
    }
    creature->armor->far_range = saved.saved_sight;
    creature->armor->near_range = saved.saved_near;
    return 0;
}
