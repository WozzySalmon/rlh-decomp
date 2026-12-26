/* cheat.h: the cheat-code entry (src/cheat_input.c): a pad chord arms it,
 * ten button presses are recorded, then cheat_match looks them up. Offsets
 * from the disassembly (verified); roles inferred. */
#ifndef CHEAT_H
#define CHEAT_H
#include "rlh.h"
#include "screen.h"
#include "camera_actor.h"

/* A cheat's definition: its ten button words, then the action they run. */
typedef struct CheatEntry {
    /* +0x00 the cheat's button sequence, compared word for word with the presses recorded (verified: cheat_match
     * reads ten words here; each of the ten entries at 0x34fbd0 holds pad button words). */
    unsigned int presses[10];
    void (*action)(void);        /* +0x28 run when the ten presses match this cheat (verified call, no arguments) */
} CheatEntry;

typedef struct CheatInput {
    unsigned int presses[10];    /* +0x00 the button words pressed so far (verified) */
    char unknown_28[0x04];       /* +0x28 nothing reads or writes it; the presses are the first 40 bytes (verified:
                                  * cheat_clear_presses) */
    int matched;                 /* +0x2c index in `entries` of the cheat cheat_match found (verified use) */
    int state;                   /* +0x30 0 idle, 2 chord held, 1 recording (verified; names inferred) */
    int count;                   /* +0x34 presses recorded (verified) */
    int armed;                   /* +0x38 nonzero once the chord was held (verified) */
    CheatEntry *entries[1];      /* +0x3c the cheats, indexed by `matched` (verified; length open) */
} CheatInput;

/* The pad's 64-bit word at 0x34fec0 is read twice: its low half is the buttons
 * held (pad_buttons, camera_actor.h) and the half at 0x34fec4 is read as a second mask (verified). */
/* The same word read whole: cheat_input reads it with one ld for both halves (verified). Not a second global:
 * asm("pad_buttons") makes it the symbol pad_buttons (camera_actor.h), so 0x34fec0 keeps its one name. The
 * section attribute is what AT_ABS gives (the game builds the address in full); written out because AT_ABS here
 * would be read as a second name for the address. */
extern unsigned long long pad_word64 asm("pad_buttons") __attribute__((section(".data")));

/* The cheats' table: ten CheatEntry records (44 bytes each: ten button words, then the action), registered by cheat_register (verified: its stride and the pointers it stores). */
extern CheatEntry cheat_table[10] AT_ABS(0x34fbd0);
/* CheatInput.entries really holds up to 10 entries and the count of them sits at +0x64 (verified: cheat_register); the struct above stops at entries[1], so the count is read by offset. */
#define CHEAT_ENTRY_COUNT(c) (*(int *)((char *)(c) + 0x64))
void cheat_register(CheatInput *cheat);   /* 0x1ad338: makes the cheat entry on first use and registers the ten cheats in cheat_table (verified); the parameter is never read (game_init passes menu_cheat: verified from its call) */

int cheat_input(CheatInput *cheat);     /* 0x1ad678: returns 1 while recording, else 0 (verified) */
int cheat_match(CheatInput *cheat);     /* 0x1ad2b8 */
void cheat_reset(CheatInput *cheat);    /* 0x1ad7c8 */
void cheat_clear_presses(CheatInput *cheat) AT_FN(0x1ad7e8);   /* memset(cheat, 0, 40): zeroes the ten recorded presses; a routine of its own the export merged into cheat_reset's range (written in cheat_reset.c) */

/* The cheat actions (no arguments; each logs a "Whoopee ..." line with debug_printf). */
int cheat_weapon_held(int index);                  /* 0x1acfc0: 1 when weapon_slots[index] is filled (verified) */
void cheat_refill_armor(void);                     /* 0x1acfe0 */
void cheat_refill_health(void);                    /* 0x1ad000 */
void cheat_rifle_mod_chips(void);                  /* 0x1ad020 */
void cheat_pulse_rifle_mod_chips(void);            /* 0x1ad080 */
void cheat_shotgun_mod_chips(void);                /* 0x1ad0e0 */
void cheat_repeater_rifle_mod_chips(void);         /* 0x1ad140 */
void cheat_assault_rifle_mod_chips(void);          /* 0x1ad1a0 */
void cheat_bolt_thrower_mod_chips(void);           /* 0x1ad200 */
void cheat_play_movies(void);                      /* 0x1ad258: plays fmv/Ch0/PROBB.pss (verified) */
void cheat_play_credits(void);                     /* 0x1ad288: plays fmv/Ch0/PROCRDTS.pss (verified) */

/* The weapon's data block from +0x168, which the mod chip cheats reach through a pointer to it: field offsets are relative to the block, the Weapon offset in the comment (verified). */
typedef struct WeaponBlock {
    char unknown_00[0x2c];       /* +0x00 Weapon's fields (include/weapon.h) +0x168 to +0x193, not used here (verified) */
    int damage;                  /* +0x2c = Weapon.damage */
    char unknown_30[0x14];       /* +0x30 Weapon's fields (include/weapon.h) +0x198 to +0x1ab, not used here (verified) */
    int capacity;                /* +0x44 = Weapon.capacity */
    int burst_limit;             /* +0x48 = Weapon.burst_limit */
    char unknown_4c[0x10];       /* +0x4c Weapon's fields (include/weapon.h) +0x1b4 to +0x1c3, not used here (verified) */
    int alt_damage;              /* +0x5c = Weapon.alt_damage */
    char unknown_60[0x2c];       /* +0x60 Weapon's fields (include/weapon.h) +0x1c8 to +0x1f3, not used here (verified) */
    int max_damage;              /* +0x8c = Weapon.max_damage */
    int max_capacity;            /* +0x90 = Weapon.max_capacity */
    int max_burst_limit;         /* +0x94 = Weapon.max_burst_limit */
} WeaponBlock;

#endif
