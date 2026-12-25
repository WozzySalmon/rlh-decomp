/* script.h: script actions and their conditions (src/script_*, cnd_*).
 * An action is 0x84 bytes (the port's script-format.md): id +0x00, event
 * mask +0x04, flags +0x08, 30 argument words from +0x0c. The cnd_test_*
 * routines read their arguments at +0x08.. of the pointer they get, so
 * they must be handed the record + 4 (inferred from that offset). */
#ifndef SCRIPT_H
#define SCRIPT_H
#include "rlh.h"
#include "path.h"

#define SCRIPT_ACTION_SIZE 0x84
#define SCRIPT_ACTION_LABEL 4       /* the action id of a label (verified: script_resolve_label) */
#define SCRIPT_ACTOR_PLAYER (-1)    /* an actor argument naming the controlled actor (verified) */

typedef struct ScriptAction {
    int id;                      /* +0x00 action id (verified) */
    int mask;                    /* +0x04 event mask and run state (port's notes) */
    int flags;                   /* +0x08 */
    int label;                   /* +0x0c first argument; for a label the label number (verified) */
    int arg1;                    /* +0x10 second argument of an action (verified use: actions_mention_line) */
    int arg2;                    /* +0x14 third argument of an action: a line actions_mention_line names (verified) */
    int arg3;                    /* +0x18 fourth argument of an action: a line actions_mention_line names (verified) */
    int arg4;                    /* +0x1c fifth argument of an action; its meaning depends on the action id (verified:
                                  * script_run_actions) */
    int arg5;                    /* +0x20 sixth argument of an action; its meaning depends on the action id (verified:
                                  * script_run_actions) */
    char unknown_24[SCRIPT_ACTION_SIZE - 0x24];   /* +0x24..+0x83 the rest of the 30 argument words from +0x0c;
                                                   * script_run_actions reads them through an int pointer (verified) */
} ScriptAction;

/* A condition's six terms: each a truth value and the operator joining it
 * to the next. The callers build the 44-byte record and hand it over by value
 * (verified from the callers), and cnd_combine 0x1c77c0 reads it in place
 * through the pointer that arrives in a0 (its own words load 0(a0)..40(a0)
 * and it has no frame, which a by-value parameter cannot give: EE GCC 2.9
 * copies one into the frame), so its declaration here is a pointer; the
 * operators' meaning is cnd_combine's, open). */
/* Interleaved: value0, op0, value1, op1, ... value5 (verified). */
typedef struct CndTermsRaw {
    int w[11];
} CndTermsRaw;

int cnd_combine(CndTermsRaw *terms);   /* 0x1c77c0 */
int script_get_actor(int decl_index, Actor **actor);      /* 0x1c76f8 */
int script_resolve_label(int fallback, int label, ScriptAction *actions, int count);   /* 0x1c7760 */
int cnd_eval_actor_state(Actor *actor, int decl_index, int state);   /* 0x1c7fb8 */
int cnd_eval_item_in_hand(Actor *actor, int decl_index, int item);   /* 0x1c80d0 */
int cnd_eval_attacked(Actor *actor, Actor *attacker);                  /* 0x1c8030: message 0x5c asks whether actor was attacked by attacker (inferred) */
int cnd_eval_damage_type(Actor *actor, int decl_index, int type);      /* 0x1c8120: message 0x83 (inferred) */
int cnd_eval_health(Actor *actor, int decl_index, int value);        /* 0x1c8070 (args verified from cnd_test_actor_health; defined in the original only) */
int cnd_test_triggers(int *args);                                    /* 0x1c8170 */
int cnd_test_inventory(int *args);                                   /* 0x1c8410 */
int cnd_test_item_in_hand(Actor *actor, int *args);                  /* 0x1c8538 */
int cnd_test_actor_state(Actor *actor, int *args);                   /* 0x1c88f8 */

int script_run_actions(Actor *owner, void *actions, int count, int mask, int *cursor);   /* 0x1c8ab8 (verified: src/script_run_actions.c) */

#endif
