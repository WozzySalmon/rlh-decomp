/* weapon_message 0x1492e0: the message handler of a weapon actor. The
 * holder is the attach record's parent, else the actor's owner. Handles:
 *   1    fire (a trigger pull; data = a target actor or 0): a thrown type
 *        0x125 takes the holder's matrix and is thrown; else, if the weapon
 *        is ready and has the rounds, it spends them, kicks, flashes, makes
 *        a noise and shoots: a projectile, an area burst, a lock-on shot at
 *        the target, or an unaimed traced shot with a little spread; then
 *        counts the shot and reloads an empty magazine by asking the holder
 *        (message 0x18) unless it is a pistol;
 *   5    near-pickup touch: a holderless weapon within 1.5 of the sender
 *        sends it message 7;
 *   6    taken: attach to the sender, reload sound, flag 8;
 *   0xd  answers its kind; 0x13 answers its ammo (and its reserve);
 *   0x19 sets the ammo; 0x2e sets the position; 0x2f the three axes;
 *   0x49 answers weapon_ready; 0x57 sets the lock target; 0x5b answers
 *   whether the last hit was the sender; 0x60 asks for a reload; 0x61
 *   ejects shells; 0x63 fires a shot from a record; 0x64 aim trace;
 *   0x7a / 0x7c answers; 0x7d raises a limit; 0x7e the muzzle position.
 * Everything else goes to item_message. */
#include "weapon.h"
#include "ammo.h"
#include "attach.h"
#include "item.h"
#include "player.h"
#include "rand.h"

int weapon_ready(Weapon *weapon);                          /* 0x145af0 */
void weapon_throw(Weapon *weapon);                         /* 0x1460b8 */
void weapon_empty_click(Weapon *weapon);                   /* 0x1455f8 */
void weapon_spend_rounds(Weapon *weapon);                  /* 0x148408 */
void weapon_fire_feedback(Weapon *weapon, int rumble, int alt);   /* 0x1456c8 */
void weapon_muzzle_fx(Weapon *weapon, int alt);            /* 0x1479e0 */
void weapon_alert_noise(Weapon *weapon, float radius);     /* 0x145ff0 */
void weapon_area_fire(Weapon *weapon, int alt, Actor *holder);   /* 0x147000 (args from this call) */
void weapon_lock_on(Weapon *weapon, Actor *hit, int a2, RwV3d *point, int a4);   /* 0x146ad8 */
void weapon_shot_trail(Weapon *weapon, RwV3d *normal, RwV3d *from, RwV3d *point);   /* 0x146230 */
void weapon_world_impact(Weapon *weapon, RwV3d *position, RwV3d *normal, int kind);   /* 0x1468a8 */
int weapon_play_reload_sound(Weapon *weapon);              /* 0x1456a8 */
void weapon_lock_reticle(Weapon *weapon);                  /* 0x1480b8 */
void weapon_fire_shot(Weapon *weapon, void *a1, void *a2, void *a3, int a4);   /* 0x1490f0 (args from this call) */
void weapon_aim_trace(void *data);                         /* 0x1481d0 */
void weapon_eject_shell(Weapon *weapon);                   /* 0x147d60 */
Actor *weapon_spawn_projectile(Weapon *w, Actor *target, RwV3d *position, RwV3d *dir, AmmoRecord *tmpl);   /* 0x148558 */

/* The huge radius the unaimed shot's first segment query gets (0x7cf0bdc2
 * as a float; verified from the lui / ori, its meaning open). */
static float huge_radius(void)
{
    union { unsigned int u; float f; } c;
    c.u = 0x7cf0bdc2;
    return c.f;
}

int weapon_message(Weapon *w, Actor *sender, int message, int data, void *reply)
{
    Actor *self = &w->actor;
    void *attach = self->attach;
    Actor *holder = 0;
    int *idata = (int *)data;
    float *fdata = (float *)data;

    if (attach)
        holder = ((Attach *)attach)->parent;
    if (!holder)
        holder = self->owner;

    switch (message) {
    case 1: {
        Actor *target = (Actor *)data;
        int alt, flag, cost, amount, kind, area;
        float radius;
        Actor *hit_actor;

        if (!holder)
            return 1;
        alt = (int)w->mode_flags < 0;
        flag = alt ? (w->mode_flags & 0x40) != 0 : (w->mode_flags & 0x20) != 0;
        cost = alt ? w->alt_cost : w->cost;

        if (w->kind == 0x125) {
            RwMatrix *m = (RwMatrix *)&holder->right;
            if (holder->attach)
                m = (RwMatrix *)path_point_position(holder->attach);
            self->right = m->right;
            self->body_pos = m->up;
            self->forward = m->at;
            actor_rotate_y(self, 0x200);
            weapon_throw(w);
            return 1;
        }
        if (!weapon_ready(w))
            return 1;
        amount = (w->mode_flags & 0x4000) ? ACTOR_HEALTH(sender) : w->ammo;
        if (amount < cost) {
            weapon_empty_click(w);
            w->field_238++;
            return 1;
        }
        weapon_spend_rounds(w);
        weapon_fire_feedback(w, sender == controlled_actor, alt);
        weapon_muzzle_fx(w, alt);
        w->mode_flags |= 0x40000000;
        radius = -1.0f;
        if (w->kind == 0x11f)
            radius = 10.0f;
        else if ((unsigned int)(w->kind - 0x120) < 2)
            radius = 15.0f;
        else if (w->kind == 0x124)
            radius = 20.0f;
        else if (w->kind == 0x12f)
            radius = 5.0f;
        if (0.0f < radius)
            weapon_alert_noise(w, radius);
        kind = alt ? w->alt_hit_kind : w->hit_kind;
        area = (unsigned int)(kind - 7) < 2 || kind == 10;
        hit_actor = 0;
        if (flag) {
            weapon_spawn_projectile(w, target, 0, 0, 0);
        } else {
            w->shots_fired++;
            if (area) {
                weapon_area_fire(w, alt, holder);
            } else {
                Actor *locked = 0;

                if (target) {
                    RwV3d from, aim, out;
                    RwV3d *p = w->actor.attach ? actor_target_position(w->actor.attach) : &self->pos;

                    from = *p;
                    actor_send_message(target, self, 0x7e, (int)&aim, 0);
                    hit_actor = actor_segment_query(w->lock_range, sender, &from, &aim, &out, 0x3a);
                    locked = hit_actor;
                    if (hit_actor) {
                        weapon_lock_on(w, hit_actor, alt, &out, 0);
                    } else if (target->kind != 0x4f && target->field_110 == 1) {
                        out = aim;
                        weapon_lock_on(w, target, alt, &out, 0);
                        hit_actor = target;
                        locked = target;
                    }
                }
                if (!locked) {
                    RwV3d fwd, start, end, endp, apoint, point, trail;
                    RwV3d *f, *p;
                    float range, spread;
                    int res;
                    int hit;

                    f = self->attach ? (RwV3d *)((char *)path_point_position(self->attach) + 0x20) : &self->forward;
                    fwd = *f;
                    p = self->attach ? actor_target_position(self->attach) : &self->pos;
                    range = w->lock_range;
                    start = *p;
                    end.x = start.x + range * fwd.x;
                    end.y = start.y + range * fwd.y;
                    end.z = start.z + range * fwd.z;
                    spread = range / 50.0f;
                    endp = end;
                    end.x = end.x + rand_bell() * spread;
                    end.y = end.y + rand_bell() * spread;
                    end.z = end.z + rand_bell() * spread;
                    p = self->attach ? actor_target_position(self->attach) : &self->pos;
                    {   /* the address of the two vectors is taken before the radius call, as the original orders them (the argument order changed with the tidy pass) */
                        RwV3d *e = &end, *ep = &endp;
                        float radius = huge_radius();

                        hit = (int)actor_segment_query(radius, sender, p, e, ep, 0x3a);
                    }
                    res = weapon_trace(sender, &start, &end, &hit, &apoint, &point, 0, 0);
                    if (res == 1) {
                        weapon_lock_on(w, (Actor *)hit, alt, &endp, 0);
                    } else if (res == 0) {
                        trail = end;
                        weapon_shot_trail(w, &trail, 0, 0);
                    } else {
                        trail = apoint;
                        weapon_shot_trail(w, &trail, 0, &point);
                        weapon_world_impact(w, &apoint, &point, res);
                    }
                }
            }
        }
        if (w->ammo == 0 && cost > 0 && w->field_224 == 0) {
            if (w->kind == 0x11f)
                w->ammo = 0x7fff;
            else
                actor_send_message(holder, self, 0x18, (int)&w->capacity, 0);
        }
        w->field_238++;
        return 1;
    }
    case 5: {
        RwV3d a, b;
        RwV3d *p;

        if (holder)
            return 1;
        p = attach ? actor_target_position(attach) : &self->pos;
        a = *p;
        p = sender->attach ? actor_target_position(sender->attach) : &sender->pos;
        b = *p;
        if (vu0_distance(&a, &b) <= 1.5f)
            actor_send_message(sender, self, 7, 0, 0);
        return 1;
    }
    case 6:
        if (!holder) {
            attach_to_actor(self, sender);
            weapon_play_reload_sound(w);
            self->flags |= 8;
        }
        return 1;
    case 0xd:
        *idata = w->kind;
        return 1;
    case 0x13:
        if (self->type == 0x125) {
            *idata = 1;
            return 1;
        }
        if (w->mode_flags & 0x4000) {
            Actor *h;
            int hp;

            if (attach == 0) {
                h = self->owner;
                if (!h)
                    h = self;
            } else if (((Attach *)attach)->parent) {
                h = ((Attach *)attach)->parent;
            } else {
                h = self->owner;
                if (!h)
                    h = self;
            }
            hp = ACTOR_HEALTH(h);
            w->ammo = (hp - 1) / w->cost;
            *idata = hp - 1;
            return 1;
        }
        *idata = w->ammo;
        if (reply)
            *(int *)reply = ammo_reserve[self->type - WEAPON_FIRST_TYPE];
        return 1;
    case 0x19:
        w->ammo = *idata;
        weapon_play_reload_sound(w);
        return 1;
    case 0x2e:
        self->pos.x = fdata[0];
        self->flags |= ACTOR_MOVED;
        self->pos.y = fdata[1];
        self->pos.z = fdata[2];
        return 1;
    case 0x2f:
        self->right.x = fdata[0]; self->right.y = fdata[1]; self->right.z = fdata[2];
        self->body_pos.x = fdata[4]; self->body_pos.y = fdata[5]; self->body_pos.z = fdata[6];
        self->forward.x = fdata[8]; self->forward.y = fdata[9]; self->forward.z = fdata[10];
        return 1;
    case 0x49:
        *idata = weapon_ready(w);
        return 1;
    case 0x57:
        w->lock_target = (Actor *)data;
        weapon_lock_reticle(w);
        return 1;
    case 0x5b: {
        Actor *last = w->last_hit;
        w->last_hit = 0;
        *idata = last == sender;
        return 1;
    }
    case 0x60: {
        Actor *h = 0;
        int tmp;

        if (w->ammo != 0)
            return 1;
        if (attach && !(((Attach *)attach)->flags & 4))
            h = ((Attach *)attach)->parent;
        if (!h)
            return 1;
        if (w->field_224 > 0)
            tmp = 0;
        if ((unsigned int)(self->type - 0x120) < 2) {
            tmp = 1;
        } else {
            Actor *a = attach ? ((Attach *)attach)->parent : 0;
            actor_send_message(a, self, 0x5f, (int)&tmp, 0);
        }
        if (tmp == 0)
            return 1;
        h = attach ? ((Attach *)attach)->parent : 0;
        actor_send_message(h, self, 0x18, (int)&w->capacity, 0);
        return 1;
    }
    case 0x61: {
        /* weapon_eject_shell saves its caller's s0, s1 and s2 in its frame,
         * past the template actor_create copies into the shell actor, so
         * they land in the shell's kind data at +0x1d8, +0x1e8 and +0x1f8
         * (verified: the swapped check differed there). The original holds
         * the message data in s0, the weapon in s1 and its kind record
         * (+0x168) in s2 at both calls: set so here, in this frame (the copy
         * runs on into it, where the original has its untouched locals).
         * The saved ra (+0x208) is a return address into this file's code,
         * which swap_check counts the same as the original's. */
        register int s0 asm("$16") = data;
        register Weapon *s1 asm("$17") = w;
        register char *s2 asm("$18") = (char *)w + 0x168;

        __asm__ volatile("" : "+r"(s0), "+r"(s1), "+r"(s2));
        weapon_eject_shell(s1);
        if (s1->kind == 0x124 && (int)s1->mode_flags < 0 && s1->ammo != 0) {
            __asm__ volatile("" : "+r"(s0), "+r"(s1), "+r"(s2));
            weapon_eject_shell(s1);
        }
        __asm__ volatile("" : : "r"(s0), "r"(s1), "r"(s2));
        return 1;
    }
    case 0x63:
        if (idata[0x11] != 0)
            w->mode_flags |= 0x80000000;
        else
            w->mode_flags &= 0x7fffffff;
        weapon_fire_shot(w, (void *)data, (char *)data + 16, (char *)data + 32, idata[0x10]);
        return 1;
    case 0x64:
        weapon_aim_trace((void *)data);
        return 1;
    case 0x7a:
        *fdata = w->field_1f0;
        return 1;
    case 0x7c:
        if (*idata != 1)
            return 1;
        *idata = w->burst_limit;
        return 1;
    case 0x7d: {
        int sum;
        int *amount = (int *)reply;

        item_template_find(self->type);
        if (data == 2) {
            sum = w->burst_limit + *amount;
            if (w->max_burst_limit < sum)
                *amount = 0;
            else
                w->burst_limit = sum;
        } else if (data == 3) {
            sum = w->capacity + *amount;
            if (w->max_capacity < sum)
                *amount = 0;
            else
                w->capacity = sum;
        } else if (data == 1) {
            sum = w->damage + *amount;
            if (w->max_damage < sum) {
                *amount = 0;
            } else {
                w->damage = sum;
                w->alt_damage = w->alt_damage + *amount;
            }
        }
        return 1;
    }
    case 0x7e:
        weapon_muzzle_position(w, (RwV3d *)data);
        return 1;
    default:
        return item_message(self, sender, message, data, reply);
    }
}
