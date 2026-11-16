/* creature_choose_attack 0x116368: picks the attack record the creature
 * will use on `target` into attack_cache (cleared first), by the target's
 * health, the distance to it and the type's AI flags; the tables are the
 * attack rows at 0x2b4900 / 0x2b49d0 (target nearly dead / answering message
 * 0x71), 0x2b47b8, 0x2b4578, 0x2b3e30 and the fallback 0x2b43e8. */
#include "creature.h"
#include "maths.h"
#include "system.h"

int creature_choose_attack(Creature *creature, Actor *target)
{
    AiRecord *rec;
    AiInfo *info;
    RwV3d a, b, *p;
    float dist, range, damage, reply[3];
    int ok_ranged, fallback_ok, answer;

    creature->attack_cache = 0;
    if (ACTOR_HEALTH(target) < 2) {
        creature->attack_cache = (int)creature_pick_attack(creature->type, creature_attacks_low_health, creature->anim->group);
        if (creature->attack_cache != 0)
            return 0;
        goto fallback;
    }
    actor_send_message(target, (Actor *)creature, MSG_IS_DOWN, (int)&answer, 0);
    if (answer != 0)
        creature->attack_cache = (int)creature_pick_attack(creature->type, creature_attacks_msg71, creature->anim->group);
    if (creature->attack_cache != 0)
        return 0;
    rec = (AiRecord *)creature->link;
    if (rec == 0) {
        if (creature->anim == 0)
            return 0;
        rec = creature_ai_record(creature->type, creature->anim->group);
        creature->link = (struct CreatureLink *)rec;
    }
    info = rec->info;
    p = creature->attach ? actor_target_position(creature->attach) : &creature->pos;
    a = *p;
    p = target->attach ? actor_target_position(target->attach) : &target->pos;
    b = *p;
    dist = vu0_distance(&a, &b);
    if (creature->type == 58)
        range = 0.0f;
    else
        range = ((int)info->flags < 0) ? 5.0f : 2.0f;
    ok_ranged = !((creature->ai_flags >> 13) & 1);
    if (creature->type == 31 && !ok_ranged)
        ok_ranged = !((creature->ai_flags >> 14) & 1);
    fallback_ok = !((creature->ai_flags >> 12) & 1);
    if ((creature->flags & 0x40000) && (info->flags & 8)) {
        if (dist > 5.0f && (info->flags & 2))
            creature->attack_cache = (int)creature_pick_attack(creature->type, creature_attacks_ranged, creature->anim->group);
        if (creature->attack_cache != 0)
            return 0;
        creature->attack_cache = (int)creature_pick_attack(creature->type, creature_attacks_far, creature->anim->group);
    } else if ((info->flags & 2) && creature->weapon && range < dist && ok_ranged) {
        creature->attack_cache = (int)creature_pick_attack(creature->type, creature_attacks_ranged, creature->anim->group);
    } else if ((info->flags & 4) && dist > 5.0f) {
        creature->attack_cache = (int)creature_pick_attack(creature->type, creature_attacks_approach, creature->anim->group);
        if (creature->attack_cache != 0) {
            reply[0] = 0.0f;
            actor_send_message(target, (Actor *)creature, MSG_MOVE_SPEED, (int)reply, 0);
            damage = ((float *)creature->attack_cache)[2];
            if (dpcmp(fptodp(creature->model_scale), 1e-6) > 0)
                damage *= creature->model_scale;
            if (dist <= damage && reply[0] < 2.0f)
                creature->attack_cache = 0;
        }
    }
    if (creature->attack_cache != 0)
        return 0;
    if (!(info->flags & 1) || !fallback_ok)
        return 0;
fallback:
    creature->attack_cache = (int)creature_pick_attack(creature->type, creature_attacks_fallback, creature->anim->group);
    return 0;
}
