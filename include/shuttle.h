/* shuttle.h: the shuttle actor's four handlers, 0x141ac0-0x141ae0: all empty. */
#ifndef SHUTTLE_H
#define SHUTTLE_H
#include "rlh.h"
#include "actor.h"

void shuttle_init(Actor *actor);     /* 0x141ac0: empty (verified) */
void shuttle_update(Actor *actor);   /* 0x141ac8: empty (verified) */
void shuttle_contact(Actor *actor);  /* 0x141ad0: empty (verified) */
int shuttle_message(Actor *actor, Actor *sender, int message, void *data, void *reply);   /* 0x141ad8: returns 0 (verified) */

#endif
