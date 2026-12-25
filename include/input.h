/* input.h: the pad's stick axes. */
#ifndef INPUT_H
#define INPUT_H
#include "rlh.h"

float stick_axis_value(int raw);   /* 0x1acef8: -128..127 as -1..1, dead zone 0.35 (verified) */

/* A pad's record (0x34fdc0 is the live one; the layout is only what the
 * actuator calls and the snapshot use). */
typedef struct PadRecord {
    char dma_buffer[0x100];      /* +0x000 libpad's buffer: pad_open_port gives scePadPortOpen the record's address
                                  * (verified) */
    char unknown_100[0x10];      /* +0x100 four words pad_open_port clears; nothing reads them */
    int port;                    /* +0x110 scePadSetActDirect's port (verified) */
    int slot;                    /* +0x114 its slot (verified) */
    char unknown_118[0x30];      /* +0x118 pad_open_port clears it and stores its last argument (30) at +0x128; nothing
                                  * reads any of it (verified) */
    unsigned char small_motor;   /* +0x148 first actuator byte (verified) */
    unsigned char large_motor;   /* +0x149 second actuator byte (verified) */
    unsigned char motor_rest[4]; /* +0x14a the rest of the six actuator bytes, cleared (verified: pad_open_port) */
    unsigned char act_align[6];  /* +0x14e 0, 1, then four 0xff: libpad's actuator alignment data (verified: the
                                  * stores) */
    char unknown_154[0x2c];      /* +0x154 pads to the table's stride, 0x180 */
} PadRecord;
extern PadRecord pad_actuators[2] AT(0x3501c0);   /* one actuator record per port (verified) */
extern int pad_state AT_ABS(0x34ff1c);   /* the pad's mode; 4 and 7 take actuator commands (inferred role) */
/* A set of pad buttons. An enumeration of its own (inferred: the original's order of loads fits only if the saved button
 * words are of another type than the live ones). */
typedef enum PadButtonSet { PAD_BUTTON_SET_NONE = 0, PAD_BUTTON_SET_ALL = 0xffff } PadButtonSet;
/* What pad_state_snapshot_save keeps of port 0 (verified: pad_state_snapshot_copy; the names are PadPort's). */
typedef struct PadSnapshot {
    PadButtonSet buttons;        /* +0x00 */
    PadButtonSet buttons_up;     /* +0x04 */
    PadButtonSet pressed;        /* +0x08 */
    PadButtonSet released;       /* +0x0c */
    int analog[16];              /* +0x10 */
    int unknown_50;              /* +0x50 copy of PadPort +0x18c; nothing reads it (verified: pad_state_snapshot_copy) */
} PadSnapshot;
extern PadSnapshot pad_saved AT(0x2db7d0);
int scePadSetActDirect(int port, int slot, unsigned char *data);   /* Sony's */
void pad_set_small_motor_actuator(PadRecord *pad, int level);     /* 0x157cb0 */
void pad_set_large_motor_actuator(PadRecord *pad, int level);     /* 0x157cf0 */
void pad_update_ports(void);                                       /* 0x1ab9c8 */
void pad_state_snapshot_save(void);                                /* 0x157e78 */
void pad_state_snapshot_copy(void) AT_FN(0x157e98);                 /* the snapshot's copy half; unnamed in the export (inside 0x157e78's range), written in pad_state_snapshot_save.c */

/* One pad port's state: 0x200 bytes each from 0x34fdc0 (stride verified:
 * every routine shifts the port by 9). Only the words these routines touch
 * are named. */
typedef struct PadPort {
    char dma_buffer[0x100];      /* +0x000 libpad's buffer: pad_init_ports gives scePadPortOpen the port's address
                                  * (verified) */
    int buttons;                 /* +0x100 button mask now (pad_buttons for port 0; cleared to 0 by pad_clear_button_state; verified) */
    int buttons_up;              /* +0x104 the buttons not held now (~buttons & 0xffff; 0xffff after
                                  * pad_clear_button_state) (verified: pad_update_ports) */
    int pressed;                 /* +0x108 the buttons pressed since the last update (held now, not held
                                  * then); port 0's is the global pad_pressed (verified: pad_update_ports) */
    int released;                /* +0x10c the buttons released since the last update (verified:
                                  * pad_update_ports) */
    int buttons_last;            /* +0x110 the last update's buttons, copied from +0x100 (verified) */
    int buttons_up_last;         /* +0x114 the last update's buttons_up, copied from +0x104 (verified) */
    int analog[16];              /* +0x118..+0x154 the right stick's x and y, the left one's, then the twelve
                                  * buttons' pressure (verified: pad_update_ports) */
    int disabled;                /* +0x158 nonzero: the port is not used (verified: pad_init_ports, pad_wait_all_ports_settled) */
    int mode_id;                 /* +0x15c the pad mode id (-1 on disconnect; compared by pad_query_mode_changed; inferred) */
    char ex_mode_id[4];          /* +0x160 the second mode read: a state change's third argument, cleared before a mode
                                  * switch; nothing reads it (verified: pad_handle_state_change) */
    int connection[4];           /* +0x164..+0x170 zeroed by pad_clear_connection_state (verified; roles open) */
    int phase;                   /* +0x174 1 or 2: which mode query ran (inferred) */
    int status;                  /* +0x178 pad_status's last result, 0 to 4 (verified) */
    unsigned char mode_changed;  /* +0x17c 1 after a disconnect (verified; role inferred) */
    char unknown_17d[6];         /* +0x17d nothing in the game's code touches it (verified: the pad_* files) */
    unsigned char act_align[6];  /* +0x183 the six alignment bytes scePadSetActAlign sends: 0, 1, then four
                                    0xff (verified: the stores and the call); the 0 and the 1 are the small and
                                    the large motor (inferred: libpad's alignment data) */
    char pad_189[3];             /* +0x189 alignment before the word at +0x18c (verified: nothing touches it) */
    int unknown_18c;             /* +0x18c copied to the snapshot; nothing but pad_init_ports' clearing writes it
                                  * (verified: pad_state_snapshot_copy) */
    char unknown_190[4];         /* +0x190 nothing in the game's code touches it (verified: the pad_* files) */
    int status_hold;        /* +0x194 frames to keep returning the old status (verified) */
    int extra[4];                /* +0x198..+0x1a4 the sticks as floats -1..1: the right one's x and y, then the left one's
                                  * (verified: pad_update_ports, through PAD_STICK_FLOAT) */
    int small_on;                /* +0x1a8 small motor steady flag (verified) */
    unsigned char large_level;   /* +0x1ac large motor level byte (verified) */
    char pad_1ad[3];             /* +0x1ad alignment */
    float small_time;            /* +0x1b0 small motor pulse time left, seconds (verified) */
    float large_time;            /* +0x1b4 large motor time left; -1.0 when idle (verified) */
    float large_level_f;         /* +0x1b8 large motor peak level (inferred) */
    float large_decay;           /* +0x1bc large motor decay per frame (inferred) */
    unsigned char control_scheme;  /* +0x1c0 the control scheme, 0 to 2: the byte pad_input.h's control_scheme
                                      names at 0x34ff80 (verified: card_settings_load, screen06_input and
                                      screen07_input write it; card_settings_store, screen06_enter, screen06_draw
                                      and controls_rows_draw read it) */
    char pad_1c1[3];             /* +0x1c1 alignment before vibration_off (verified: nothing touches it) */
    int vibration_off;           /* +0x1c4 nonzero: vibration disabled for the port (verified) */
    char pad_1c8[0x38];          /* +0x1c8 rounds the port's record to 0x200 bytes (inferred) */
} PadPort;
typedef char pad_port_size_check[sizeof(PadPort) == 0x200 ? 1 : -1];
extern PadPort pad_ports[2] AT(0x34fdc0);
/* Port 0's record as the code that reads its words 64 bits at a time sees it (verified: their ld's). camera_free_look
 * reads the buttons word at +0x100 as 32 bits (lw) in analog mode and as 64 bits (ld) otherwise, and the left stick
 * at +0x1a0 / +0x1a4 as floats (PadPort's extra[2] and extra[3]; pad_input.h's pad_stick_left names the same
 * address); read as fields of this view, its one high part of 0x34fdc0 is kept for all four reads. The screen
 * input handlers (screen02/04/05/06_input) read the pressed word at +0x108 as 64 bits. */
typedef struct PadPortWide {
    char dma_buffer[0x100];      /* +0x000 libpad's buffer, as PadPort */
    union {
        int word;                /* the buttons, 32 bits */
        unsigned long wide;      /* the buttons with the next word, 64 bits */
    } buttons;
    long pressed;                /* +0x108 PadPort's pressed word with the next one, 64 bits (verified: ld) */
    int buttons_last;            /* +0x110 as PadPort */
    int buttons_up_last;         /* +0x114 */
    int right_stick_whole[2];    /* +0x118 the right stick's x and y as whole numbers, PadPort's analog[0] and
                                  * analog[1] (verified: pad_update_ports) */
    int left_stick_whole[2];     /* +0x120 the left stick's x and y as whole numbers (verified: player_lockon_move steers
                                  * its dodge by them; PadPort's analog[2] and analog[3]) */
    char unknown_128[0x70];      /* +0x128 PadPort's fields from analog[4] to +0x197, unused through this view
                                  * (verified) */
    float right_stick[2];        /* +0x198 x, +0x19c y: the right stick, pad bytes 4 and 5 (verified: pad_update_ports) */
    float left_stick[2];         /* +0x1a0 x, +0x1a4 y: the left stick, which walks, pad bytes 6 and 7 (verified:
                                  * pad_update_ports, player_build_input) */
} PadPortWide;
#define PAD_PORT0_WIDE ((PadPortWide *)pad_ports)

/* The one-shot large-motor cue rumble_set_level leaves for the pad manager (0x3504c0, 8 bytes per port; verified). */
typedef struct RumbleCue {
    int pending;                 /* +0 set to 1 by rumble_set_level */
    float level;                 /* +4 */
} RumbleCue;
extern RumbleCue rumble_cues[2] AT(0x3504c0);

/* A rumble envelope record (0x44 bytes; layout verified from rumble_envelope). The first one
 * ever passed in also serves as the profile table: its floats at +0x00..+0x24 are the profile. */
typedef struct RumbleEnvelope {
    float profile[10];           /* +0x00 the profile when this is the first record: start level, start rate, rise scale, min level, max level, fall rate, fall scale, hold time, repeat limit, repeat time (roles inferred) */
    int state;                   /* +0x28 1..6 running, 5 stopping, 7 stopped (verified) */
    int port;                    /* +0x2c (verified) */
    float level;                 /* +0x30 */
    float hold;                  /* +0x34 hold time left */
    float rate;                  /* +0x38 */
    float repeats;               /* +0x3c repeat counter, wraps at 255 */
    float repeat_time;           /* +0x40 */
} RumbleEnvelope;
extern float pad_stick_dead_zone_width AT(0x4102e8);   /* 40.0 in the image (verified value; role: dead zone width in raw units, inferred) */
extern int pad_failed_reads AT(0x4102ec);              /* pad_update_ports's failed-read counter (inferred) */
extern int rumble_profile_set AT(0x4102f0);            /* rumble_envelope: nonzero once the profile pointer is taken (verified) */
extern RumbleEnvelope *rumble_profile AT(0x4112b0);    /* the first record rumble_envelope saw (verified) */

/* Sony's libpad (named in the export). */
int scePadGetState(int port, int slot);
int scePadGetReqState(int port, int slot);
int scePadRead(int port, int slot, unsigned char *data);
int scePadInfoMode(int port, int slot, int term, int offs);
void pad_handle_state_change(int port, int a, int b);   /* 0x1ac1f0 */
int scePadSetMainMode(int port, int slot, int offs, int lock);   /* Sony's: (port, slot, 1 = analog, 2 = changeable / 3 = locked) as pad_handle_state_change calls it */
int scePadInfoAct(int port, int slot, int actuator, int term);   /* Sony's: with actuator -1, how many actuators the pad has */
int scePadSetActAlign(int port, int slot, unsigned char *data);   /* Sony's */
int scePadInfoPressMode(int port, int slot);                      /* Sony's */
int scePadEnterPressMode(int port, int slot);                     /* Sony's */


void pad_init_ports(void);                   /* 0x1ab5e0: initialises libpad and opens both ports (verified, the port's note) */
int pad_wait_state_settled(int port);        /* 0x1ab7a8: polls scePadGetState until the port is found, disconnected or stable; 0 on an error state (the port's note; the result is used by nothing here) */
void pad_wait_all_ports_settled(void);       /* 0x1ab8d8 */
void pad_close_all_ports(void);              /* 0x1ac7f0 */
void pad_clear_button_state(int port);       /* 0x1ab520 */
void pad_clear_analog_state(int port);       /* 0x1ab550 */
void pad_clear_connection_state(int port);   /* 0x1ab5b8 */
int pad_wait_request_done(int port);         /* 0x1ab738 */
void pad_stick_dead_zone(int *out, int raw); /* 0x1ab938 */
void pad_store_word(int *p, int value);      /* 0x1ab9a8 */
int pad_status(int port);                    /* 0x1abfa0: 1 = connected and ready (inferred from screen63_input; see src/pad_status.c) */
int pad_query_mode_changed(int port, int *a, int *b);   /* 0x1ac750 */
void pad_set_vibration_small(int port, int on);    /* 0x1ac860 */
void pad_set_vibration_large(int port, int level); /* 0x1ac8a8 */
void rumble_small_pulse(int port, float seconds, int idle);  /* 0x1ac8f0: idle is never read (verified: pad_update_ports passes small_time == 0) */
void cinematic_reset_pads(void);             /* 0x1acb20 */
void rumble_set_level(int port, float level);      /* 0x1acb68 */
void rumble_envelope(RumbleEnvelope *env, int state);   /* 0x1acb90 */

/* Added for pad_update_ports (verified from its disassembly). */
void pad_store_flag_byte(int *p, int flag);   /* 0x1ab9b0: stores 0xff (a word) when flag is nonzero, else 0 (verified) */
int scePadPortOpen(int port, int slot, void *buffer);   /* Sony's: returns 1 on success */
int scePadPortClose(int port, int slot);                /* Sony's */
int scePadInit(int mode);   /* 0x280530: Sony's; named in the export */
void pad_open_port(PadRecord *pad, int port, int slot, int value);   /* 0x157d30: clears the record's buffers, initialises libpad once, opens the port (value is stored at +0x128; role open) */
extern RumbleEnvelope pad_rumble_envelope AT(0x3504d0); /* the envelope pad_update_ports stops (state at +0x28) when it is running */
extern unsigned char pad_read_buffer[32] AT(0x350518);  /* what scePadRead fills for the port being updated */
/* The stick values pad_update_ports stores as floats at PadPort +0x198 (extra[]): 0, 1 the right stick's x and y,
 * 2, 3 the left one's. */
#define PAD_STICK_FLOAT(p, i) (((float *)(p)->extra)[i])

#endif
