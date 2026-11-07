/* vermin_state_dive 0x143018: a diving vermin. The timer counts down 1/30 a update; while the player
 * (controlled_actor) is in sight the vermin steps `speed` units straight at it and faces along that
 * direction (matrix_from_direction); within 1.5 of it, the speed is zeroed and the timer set to 0.25.
 * The vermin is deleted once the timer is 0 or below (verified from the disassembly). */
#include "vermin.h"
#include "attach.h"
#include "cone.h"
#include "player.h"
#include "system.h"

/* length of a vector on VU0 as the original does inline (verified) */
static float vu0_length(float x, float y, float z)
{
    float t[4] __attribute__((aligned(16)));
    float r;

    t[0] = x; t[1] = y; t[2] = z;
    __asm__ __volatile__(
        "lqc2 $vf5, %1\n\t"
        "vmul.xyz $vf4, $vf5, $vf5\n\t"
        "vaddy.x $vf4, $vf4, $vf4\n\t"
        "vaddz.x $vf4, $vf4, $vf4\n\t"
        "vsqrt Q, $vf4x\n\t"
        "vwaitq\n\t"
        "cfc2 $8, $vi22\n\t"
        "mtc1 $8, %0"
        : "=f"(r) : "m"(*t) : "$8");
    return r;
}

/* Stays here: the original's stack frame (sp offsets in the comments). */
typedef struct DiveFrame {
    RwV3d from;                  /* +0x00 the vermin's position */
    float pad_0c;
    RwV3d to;                    /* +0x10 the player's position */
    float pad_1c;
    RwV3d forward;               /* +0x20 the vermin's heading, copied and never read */
    float pad_2c;
    RwV3d delta;                 /* +0x30 to - from, then the unit direction */
    float pad_3c;
    RwV3d step;                  /* +0x40 */
    float pad_4c;
    RwMatrix m;                  /* +0x50 */
} DiveFrame;

void vermin_state_dive(Actor *self)
{
    /* The original keeps the vermin in s0, the player (later its forward axis) in s1 and a pointer to its record in s2;
     * the delete at the end reaches explosion_spawn, whose 256-byte template copy reads the registers saved on the way (verified). */
    register Actor *actor asm("$16") = self;
    register Actor *player asm("$17") = controlled_actor;
    register char *record asm("$18") = (char *)self + 0x168;
    register RwV3d *heading asm("$17");
    DiveFrame F;
    RwV3d *p, *tp;
    float len;

#define TIMER (*(float *)(record + 0x20))
#define SPEED (*(float *)(record + 0x30))
    TIMER = TIMER - 0.033333335f;
    p = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
    F.from = *p;
    tp = player->attach ? actor_target_position(player->attach) : &player->pos;
    F.to = *tp;
    if (line_of_sight(actor, player, 1, 0)) {
        heading = &actor->forward;
        F.forward = actor->attach ? path_point_position(actor->attach)->at : actor->forward;
        __asm__ __volatile__("" : : "m"(F.forward));
        F.delta.x = F.to.x - F.from.x;
        F.delta.y = F.to.y - F.from.y;
        F.delta.z = F.to.z - F.from.z;
        len = vu0_length(F.delta.x, F.delta.y, F.delta.z);
        F.delta.x = F.delta.x / len;
        F.delta.y = F.delta.y / len;
        F.delta.z = F.delta.z / len;
        F.step.x = SPEED * F.delta.x;
        F.step.y = SPEED * F.delta.y;
        F.step.z = SPEED * F.delta.z;
        F.from.x += F.step.x;
        F.from.y += F.step.y;
        F.from.z += F.step.z;
        actor_set_body_position(actor, &F.from);
        matrix_from_direction(&F.m, &F.delta);
        actor->right = F.m.right;
        actor->up = F.m.up;
        heading->x = F.m.at.x;
        heading->y = F.m.at.y;
        heading->z = F.m.at.z;
        if (len <= 1.5f) {
            SPEED = 0.0f;
            TIMER = 0.25f;
        }
    }
    if (TIMER <= 0.0f)
        actor_delete(actor);
}
