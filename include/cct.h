/* cct.h: the CCT (control terminal, actor kind 37): a scripted entity whose
 * data block starts at actor +0x168. Offsets verified from the disassembly;
 * roles from the port's frontend-rules.md (inferred). */
#ifndef CCT_H
#define CCT_H
#include "rlh.h"
#include "gameplay.h"
#include "scriptent.h"

typedef struct CctData {
    int model;                   /* +0x00 the model group handed to actor_change_model (verified: cct_init reads the block's first word) */
    char unknown_04[0x10];       /* +0x04 ScriptEntData's words 1 to 4; no function reads them (verified: no use found) */
    int flag_use;                /* +0x14 the entity's use trigger (ScriptEntData.flag_a); cct_setup keeps it, screen13_exit clears that flag (verified) */
    int flag_b_use;              /* +0x18 ScriptEntData.flag_b, the second trigger of the use */
    int output_set;              /* +0x1c ScriptEntData.output_set */
    int flag_blocked;            /* +0x20 ScriptEntData.flag_blocked */
    int output_clear;            /* +0x24 ScriptEntData.output_clear */
    float range;                 /* +0x28 ScriptEntData.range */
    int needs_use;               /* +0x2c ScriptEntData.needs_use */
    int user_type;               /* +0x30 ScriptEntData.user_type */
    unsigned int cone;           /* +0x34 ScriptEntData.cone */
    int ventilation_flag;        /* +0x38 menu row 1's (Ventilation) trigger flag, set by message 0xc from payload word
                                  * 3 (inferred role) */
    int actor_decl;              /* +0x3c menu row 2's actor, the robot (payload word 4; inferred role) */
    int security_flag;           /* +0x40 menu row 3's (Security Field) trigger flag, payload word 5 (inferred role) */
    int row_4;                   /* +0x44 payload word 6 (role open) */
    Actor *robot;                /* +0x48 the cached robot actor; cleared by message 0x62 when the sender is it (inferred role) */
} CctData;

#define CCT_DATA(a) ((CctData *)ACTOR_DATA(a))

/* The menu screen's state (0x41ded0, 0x70 bytes), made by cct_setup from the
 * CCT's data; the four rows are Ventilation, Robot, Security Field, Exit. */
typedef struct CctScreen {
    Actor *cct;                  /* +0x00 the terminal (verified) */
    int ventilation_flag;        /* +0x04 row 0's (Ventilation) trigger flag; 0 or 255 none (verified) */
    int row_4;                   /* +0x08 CctData.row_4 (role open) */
    int actor_decl;              /* +0x0c row 1's actor declaration; -1 none (verified) */
    int security_flag;           /* +0x10 row 2's (Security Field) trigger flag (verified) */
    unsigned char slot;          /* +0x14 the row picked, 0 to 3; starts at 3, Exit (verified) */
    char pad_15[0x03];           /* +0x15 alignment */
    Actor **robot;               /* +0x18 where the robot actor is cached: &CctData.robot (verified) */
    char unknown_1c[0x44];       /* +0x1c no function reads or writes it (verified: no use found) */
    int active;                  /* +0x60 1 while the screen is up (screen13_enter / exit; verified) */
    int flag_use;                /* +0x64 CctData.flag_use; cleared on exit (verified) */
    char unknown_68[0x08];       /* +0x68 no function reads or writes it (verified: no use found) */
} CctScreen;
extern CctScreen cct_screen AT(0x41ded0);
extern unsigned char cct_row_valid[4] AT(0x40fc00);   /* each row selectable; Exit always (verified) */
extern RwMatrix cct_menu_matrix AT(0x41df40);         /* the frame's draw matrix, depth -0.44 (verified) */
extern RwMatrix cct_cursor_matrix AT(0x41df80);       /* the cursor's: a copy, 0.01 nearer (verified) */
extern float cct_row_y[4] AT(0x2e1898);               /* each row's height: 0.066, 0.0225, -0.021, -0.0645 (verified) */

extern unsigned char cct_colour_row[4] AT(0x40fbe8);      /* the colour of the Exit row's text and of the valid rows' (verified use in screen13_draw) */
extern unsigned char cct_colour_invalid[4] AT(0x40fbf0);  /* a row that cannot be picked (inferred) */
void screen13_draw(void);                   /* 0x168ba0 */
void cct_setup(Actor *cct);                 /* 0x169098 */
void cct_menu_flags(void);                  /* 0x168b40 */
int cct_next_valid_slot(void);              /* 0x168ab0 */
int cct_previous_valid_slot(void);          /* 0x168af8 */
void screen13_input(void);                  /* 0x168de8 */
void screen13_enter(void);                  /* 0x168ff0 */
void screen13_exit(void);                   /* 0x169030 */
void cct_open(Actor *cct);                  /* 0x16a318 (argument inferred) */
int cct_message(Actor *actor, Actor *sender, int message, int *data, void *reply);   /* 0x100658 */
void cct_update(Actor *actor);              /* 0x100740 */
void cct_init(Actor *actor);                   /* 0x100748: scriptent_init_common, then actor_change_model with CctData.model (verified) */
#endif
