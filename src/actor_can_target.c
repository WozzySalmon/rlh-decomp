/* actor_can_target 0x195cd8: whether `self` can target `target` within
 * max_distance: the target has a model, one of the sections it is in is
 * needed or drawn, it passes the optional flag tests, is alive and is not
 * `self`, and a clear line of sight reaches it. The distance goes to
 * *distance. */
#include "path.h"
#include "cone.h"
#include "world.h"
#include "system.h"
#include "trigger.h"

#define SECTION_SEEN (SECTION_NEEDED | SECTION_DRAWN)
#define SECTION_FLAGS(i) (world_sections[i].flags & SECTION_SEEN)

int actor_can_target(float max_distance, Actor *self, Actor *target, float *distance, unsigned int flags)
{
    int seen = 0;
    int ok;
    int section;
    RwV3d *sp, *tp;
    RwV3d self_pos, target_pos;
    char reply_a[16], reply_b[16];
    double dy;
    float d;

    if (target->model == 0)
        return 0;
    section = ACTOR_WORLD_SECTION(self);
    if (section != -1) {
        seen = SECTION_FLAGS(section);
        if (!seen) {
            if (self->kind == 9 || self->kind == 0x36) {
                seen = SECTION_FLAGS(ACTOR_DOOR_STATE(self));
                if (!seen) {
                    section = OFS(self, int, 0x1bc);
                    if (section != -1)
                        seen = SECTION_FLAGS(section);
                    if (!seen) {
                        section = OFS(self, int, 0x1c0);
                        if (section != -1)
                            seen = SECTION_FLAGS(section);
                    }
                }
            }
        }
    }
    if (!seen)
        return 0;
    ok = 1;
    if (target->kind == 7)
        ok = trigger_get(OFS(target, int, 0x208));
    if (ok) {
        if (!(flags & 4)) {
            sp = &self->pos;
            if (self->attach)
                sp = actor_target_position(self->attach);
            tp = &target->pos;
            if (target->attach)
                tp = actor_target_position(target->attach);
            dy = sp->y - tp->y;
            if (dy < 0.0)
                dy = 0.0 - dy;
            ok = dy < 1.0;
        }
        if (ok) {
            if (flags & 0x10)
                ok = ((target->flags2 >> 12) ^ 1) & 1;
            if (ok) {
                if (flags & 0x20)
                    ok = target->type != 0x19;
            }
        }
    }
    if (target->flags & 0x108000d)
        return 0;
    if (target == self)
        return 0;
    if (ACTOR_HEALTH(target) <= 0)
        return 0;
    if (!ok)
        return 0;
    actor_send_message(self, self, 0x7f, (int)reply_b, 0);
    actor_send_message(target, self, 0x7e, (int)reply_a, 0);
    sp = &self->pos;
    if (self->attach)
        sp = actor_target_position(self->attach);
    self_pos = *sp;
    tp = &target->pos;
    if (target->attach)
        tp = actor_target_position(target->attach);
    target_pos = *tp;
    d = vu0_distance(&self_pos, &target_pos);
    *distance = d;
    if (d <= max_distance && line_of_sight(self, target, 1, 0))
        return 1;
    return 0;
}
