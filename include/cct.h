/* cct.h: the CCT (control terminal, actor kind 37): a scripted entity whose
 * data block starts at actor +0x168. Offsets verified from the disassembly;
 * roles from the port's frontend-rules.md (inferred). */
#ifndef CCT_H
#define CCT_H
#include "rlh.h"
#include "gameplay.h"
#include "scriptent.h"

typedef struct CctData {
    char unknown_00[0x38];
    int flag_a;                  /* +0x38 menu row 1's trigger flag (Ventilation; set by message 0xc from payload word 3; inferred role) */
    int actor_decl;              /* +0x3c menu row 2's actor, the robot (payload word 4; inferred role) */
    int flag_b;                  /* +0x40 menu row 3's trigger flag (Security Field; payload word 5; inferred role) */
    int row_4;                   /* +0x44 payload word 6 (role open) */
    Actor *robot;                /* +0x48 the cached robot actor; cleared by message 0x62 when the sender is it (inferred role) */
} CctData;

#define CCT_DATA(a) ((CctData *)ACTOR_DATA(a))

void cct_open(Actor *cct);                  /* 0x16a318 (argument inferred) */
int cct_message(Actor *actor, Actor *sender, int message, int *data, void *reply);   /* 0x100658 */
void cct_update(Actor *actor);              /* 0x100740 */
#endif
