/* swarm_member_update 0x144b90: byte for byte the original's (match_check.py: MATCH, 2026-11-08)
 * The swarm member's update: runs the step for its state (0 orbit, 1 launch, 2 attack, 3 return), then vermin_update (verified from the disassembly; roles inferred).
 * Launch finishing: state 2, speed 5/12, class_flags 4. Attack finishing: state 3, speed 1/12, clip 1 in mode 17, and message 0x49 (data 1) to the actor in +0xa0, its owner. Return finishing: state 0, class_flags 0x80 (verified). The switch is on an enum with no default: that is what drops the range tests (the original has none). */
#include "vermin.h"
#include "actor_update.h"

enum SwarmState { STATE_ORBIT, STATE_LAUNCH, STATE_ATTACK, STATE_RETURN };

void swarm_member_update(Actor *actor)
{
    Vermin *m = (Vermin *)actor;
    char *d = (char *)actor + 0x168;
    int reply;

    switch ((enum SwarmState)m->state) {
    case STATE_ORBIT:
        swarm_orbit(actor);
        break;
    case STATE_LAUNCH:
        if (swarm_launch(actor)) {
            m->state = 2;
            *(float *)(d + 0x30) = 0.41666666f;
            actor->class_flags = 4;
        }
        break;
    case STATE_ATTACK:
        if (swarm_attack(actor)) {
            m->state = 3;
            *(float *)(d + 0x30) = 0.083333336f;
            actor_start_clip(actor, 1, 17);
            reply = 1;
            actor_send_message(actor->owner, actor, 73, (int)&reply, 0);
        }
        break;
    case STATE_RETURN:
        if (swarm_return(actor)) {
            m->state = 0;
            actor->class_flags = 128;
        }
        break;
    }
    vermin_update(actor);
}
