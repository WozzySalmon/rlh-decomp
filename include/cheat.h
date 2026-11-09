/* cheat.h: the cheat-code entry (src/cheat_input.c): a pad chord arms it,
 * ten button presses are recorded, then cheat_match looks them up. Offsets
 * from the disassembly (verified); roles inferred. */
#ifndef CHEAT_H
#define CHEAT_H
#include "rlh.h"
#include "screen.h"
#include "camera_actor.h"

/* A cheat's definition: only the action is read here. */
typedef struct CheatEntry {
    char unknown_00[0x28];
    void (*action)(void);        /* +0x28 run when the ten presses match this cheat (verified call, no arguments) */
} CheatEntry;

typedef struct CheatInput {
    unsigned int presses[10];    /* +0x00 the button words pressed so far (verified) */
    char unknown_28[0x04];       /* +0x28 open */
    int matched;                 /* +0x2c index in `entries` of the cheat cheat_match found (verified use) */
    int state;                   /* +0x30 0 idle, 2 chord held, 1 recording (verified; names inferred) */
    int count;                   /* +0x34 presses recorded (verified) */
    int armed;                   /* +0x38 nonzero once the chord was held (verified) */
    CheatEntry *entries[1];      /* +0x3c the cheats, indexed by `matched` (verified; length open) */
} CheatInput;

/* The pad's 64-bit word at 0x34fec0 is read twice: its low half is the buttons
 * held (pad_buttons, camera_actor.h) and the half at 0x34fec4 is read as a second mask (verified). */
extern unsigned int pad_buttons_high AT(0x34fec4);

int cheat_input(CheatInput *cheat);     /* 0x1ad678: returns 1 while recording, else 0 (verified) */
int cheat_match(CheatInput *cheat);     /* 0x1ad2b8 */
void cheat_reset(CheatInput *cheat);    /* 0x1ad7c8 */

/* The cheat actions (no arguments; each logs a "Whoopee ..." line with debug_printf). */
int cheat_weapon_held(int index);                  /* 0x1acfc0: 1 when weapon_slots[index] is filled (verified) */
void cheat_refill_armor(void);                     /* 0x1acfe0 */
void cheat_refill_health(void);                    /* 0x1ad000 */
void cheat_rifle_mod_chips(void);                  /* 0x1ad020 */
void cheat_pulse_rifle_mod_chips(void);            /* 0x1ad080 */
void cheat_shotgun_mod_chips(void);                /* 0x1ad0e0 */
void cheat_repeater_rifle_mod_chips(void);         /* 0x1ad140 */
void cheat_assault_rifle_mod_chips(void);          /* 0x1ad1a0 */

#endif
