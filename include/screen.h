/* screen.h: the front end's screens (the screen stack, the banner panel,
 * the continue screen, the main menu, the HUD and menu models). Addresses
 * from the disassembly (gp = 0x416f70); meanings from the port's
 * frontend-rules.md. Labels: verified, inferred, open. */
#ifndef SCREEN_H
#define SCREEN_H
#include "rlh.h"
#include "input.h"
#include "mem.h"
#include "timer_clock.h"   /* clock_accumulate_elapsed */
#include "anim.h"
#include "maths.h"
struct Actor;
struct ContainerItem;
struct RpAtomic;

/* Pad bits that came down this update (named by the export); bit 0x40 is
 * Cross, 0x1000 / 0x4000 are the D-pad's up / down (verified). */
extern unsigned int pad_pressed AT_ABS(0x34fec8);   /* the export names it; AT keeps the compiler from loading it in a branch delay slot */
/* The game's update counter: one per 30 Hz update while the sub-mode is 0
 * or -1 (verified: frame_draw_world note). */
/* Three analog axes the main menu reads for its idle clock (inferred). */
extern float pad_sticks[3] AT(0x34ff58);
extern unsigned int update_counter AT(0x410454);
/* 0 play, 2 a menu is up and the game is paused (verified: frontend-rules.md). */
extern int game_sub_mode AT(0x41045c);
/* The current game state (level) number (verified: continue_screen passes it
 * to level_request). */
extern int game_state AT(0x410488);
/* Set by the RAM checkpoint save; the continue screen restores it (verified). */
extern int checkpoint_present AT(0x4105bc);

int ui_sound_play(int sound);                 /* 0x1759f0: returns the sound's handle (inferred) */
int sound_stop_all(int a0);                   /* 0x15f090 */
int sound_frame_update(void);                 /* 0x15f1c8 */
int sound_sync(void);                         /* 0x15f208 */
void screen_push(int screen);                 /* 0x16eff0 */
void screen_push_enter(int screen, int a1);   /* 0x16ef78 */
void screen_pop(void);                        /* 0x16f018 */
void screen_pop_to_game(void);                /* 0x16ef40 */
void screen_pop_n(int count);                 /* 0x16f0f0: pops count screens (inferred: screen60_input pops 2) */
void screen63_input(void);                    /* 0x175818: the controller-removed check, run inside most screens' input */
void game_over_set(int flag, int reason, int frames);   /* 0x172ee0 */
/* 0x16ebf0: starts the screen tint toward a colour (r, g, b, frames, alpha, hold, a6):
 * argument roles inferred from frontend-rules.md. */
void game_over_set_state(int r, int g, int b, int frames, int alpha, int hold, int a6);
void level_request(unsigned int level);       /* 0x1931f0 */
int movie_play(const char *name, int a1);     /* 0x158b00: returns the playback's result, 0 when it doesn't start (verified) */
void message_box_set(int first, int second, int third, int fourth, int fifth);   /* 0x17b3f8 (verified: src/message_box_set.c) */
void receipt_set(void *items, int count);     /* 0x179120 (verified: src/receipt_set.c) */
void keypad_setup(struct Actor *target, int code);   /* 0x17ad60 (verified: src/keypad_setup.c) */

/* The sliding banner panel the options shell and the death banner share
 * (inferred; one per panel, used by screen_request_*, death_banner_step).
 * It slides between y 0x181 (shown) and 0x1b6 (hidden). */
#define BANNER_SHOWN  0x181
#define BANNER_HIDDEN 0x1b6
typedef struct BannerPanel {
    int screen;                  /* +0x00 the screen showing; 0 none (verified) */
    int queued;                  /* +0x04 the screen to swap in once hidden (verified) */
    unsigned short timer;        /* +0x08 updates left to display (verified) */
    char pad_0a[0x02];           /* +0x0a alignment */
    int timer_active;            /* +0x0c the timer counts down (verified) */
    int closing;                 /* +0x10 sliding out (verified) */
    short position;              /* +0x14 the slide, BANNER_SHOWN to BANNER_HIDDEN (verified) */
    char pad_16[0x02];           /* +0x16 rounds the record to 0x18 bytes (inferred) */
} BannerPanel;

int screen_request_push(BannerPanel *panel, int screen, unsigned short timer, int replace);
void screen_request_close(BannerPanel *panel, int screen);
void death_banner_step(BannerPanel *panel);

/* A menu model: an animation record then ten colour entries (inferred;
 * 0xd0 bytes, table at 0x2d4880). */
typedef struct MenuModelColour {
    unsigned char *colour;       /* +0x00 the RGBA record this entry fades: its byte 3 (+7) gets `current`; 0 none (verified: hud_death_hide_objects) */
    unsigned char fade_from;     /* +0x04 (open) */
    unsigned char fade_to;       /* +0x05 the value `current` moves toward (verified: hud_death_hide_objects) */
    unsigned char current;       /* +0x06 the fade's present value, written to colour[7] (verified) */
    unsigned char alpha;         /* +0x07 menu_model_alpha_fade writes it; hud_death_hide_objects uses it as the fade's step per update (verified use) */
} MenuModelColour;
typedef struct MenuModel {
    AnimState anim;              /* +0x00 (verified: passed to anim_set_clip and anim_update) */
    MenuModelColour colours[10]; /* +0x80 (verified offsets) */
} MenuModel;
extern MenuModel menu_models[] AT(0x2d4880);

MenuModel *menu_model(int index);              /* 0x169f00 */
MenuModel *hud_object(int index);              /* 0x169f28: indices 0x104-0x171, else 0 */
void menu_models_start_clips(int first, int last, int slow);   /* 0x169e28 */
void menu_models_update(int first, int last);                  /* 0x169e98 */
void menu_model_alpha_fade(int index, int fade, unsigned char alpha);   /* 0x169f68 */
void *model_for_each_material(struct RpAtomic *model, void *data);   /* 0x169d00: runs menu_model_add_material_cb over the model's geometry's materials with data; returns 0 (verified) */
void *menu_model_add_material_cb(void *material, MenuModel *model) AT_FN(0x169cb0);   /* RpGeometryForAllMaterials callback: stores the material pointer in the model's first free colour entry and sets that entry's three bytes (+4..+6) to the material's byte 7; always returns the material (verified from the words, role inferred) */
void menu_model_matrix_init(void);   /* 0x169d70 */
RwMatrix *menu_model_matrix(void);   /* 0x169e18 */

/* Main menu (screen 33) state (verified addresses; meanings inferred). */
extern unsigned int menu_idle_start AT(0x40fc1c);   /* update counter at the last input; 0 unset */
/* Packed 8-byte state at 0x40fc20: labels_shown (+0) and row (+4) share one small-data object, so row
 * accesses emit `main_menu_state+4` and stay out of branch delay slots (verified: screen33_input). */
typedef struct MainMenuState {
    int labels_shown;            /* +0x00 set by screen33_enter, cleared by its exit (verified) */
    signed char row;             /* +0x04 main menu cursor 0-2 (verified) */
} MainMenuState;
extern MainMenuState main_menu_state AT(0x40fc20);
extern int continue_cursor AT(0x40fc14);            /* 0 Yes, 1 No (verified) */
extern unsigned char black_tint[4] AT(0x40fc30);    /* the screen tint's colour bytes r, g, b and its alpha argument, as game_over_set_state takes them (verified uses; roles inferred) */
extern int brightness AT(0x410660);   /* the display brightness, 78 to 178 (the export's name; verified range) */
extern int continue_open AT(0x40fc50);              /* cleared when the continue screen closes (open) */
extern char attract_movie[] AT(0x3f81c0);           /* "fmv/Ch0/pro..." the attract movie's name (verified) */
/* The block as the brightness screen (screen 3) sees it (verified offsets from the words): its level 0-10 is a signed byte at +5,
 * and the brightness value the screen was entered with (screen03_enter) is the word at +8 (screen03_exit reads it with the
 * address of +8 built from lui). */
typedef struct BrightnessMenu {
    char unknown_00[5];          /* +0x00 the shared menu block's bytes this screen does not use (verified: screen03
                                  * code) */
    signed char level;           /* +0x05 the slider's level, 0 to 10; brightness = level * 10 + 78 (verified) */
    char pad_06[2];              /* +0x06 alignment */
    int saved;                   /* +0x08 the brightness on entering; restored on cancel (verified use) */
} BrightnessMenu;
/* The block as the sound options screen (4) uses it (offsets verified from the words;
 * roles inferred). */
typedef struct SoundMenu {
    char unknown_00[4];          /* +0x00 the shared menu block's bytes this screen does not use (verified: screen04
                                  * code) */
    signed char row;             /* +0x04 the cursor row: 0 volume slider, 1 output mode (inferred) */
    signed char level;           /* +0x05 the working value of the row (inferred) */
    signed char other;           /* +0x06 the other row's value, swapped with level on up/down (inferred) */
    char pad_07;                 /* +0x07 alignment before mode (verified: screen04 code does not touch it) */
    int mode;                    /* +0x08 the output mode as entered; written back by exit (inferred) */
    int volume;                  /* +0x0c the master volume as entered, 0 to 10 (verified: sound_set_master(volume / 10.0)) */
    int word_10;                 /* +0x10 screen06_enter writes player_arm_toggle over it through the same menu block; no sound-screen code reads it (verified) */
} SoundMenu;
/* The block as the controls options screen (6) sees it (offsets verified from the words; roles inferred from the pad fields it is
 * copied to and from). */
typedef struct ControlsMenu {
    char unknown_00[4];          /* +0x00 the shared menu block's bytes this screen does not use (verified: screen06
                                  * code) */
    signed char row;             /* +0x04 the cursor row, 0 to 2: 0 is the Done row (confirm pushes screen 7), 1 the control scheme, 2 the arm toggle (inferred) */
    signed char value;           /* +0x05 the flipped row's value, mirrored into the word below (verified use) */
    char pad_06[2];              /* +0x06 alignment */
    int scheme;                  /* +0x08 the control scheme byte (pad port 0 +0x1c0), as entered; written back on confirm (verified) */
    int vibration_off;           /* +0x0c row 1's value: pad port 0's vibration_off word (verified) */
    int arm_toggle;              /* +0x10 row 2's value: player_arm_toggle (verified) */
} ControlsMenu;
/* The block as the save and load lists (screens 39-41, 58, 59) use it. */
typedef struct CardListState {
    char unknown_00[0x04];       /* +0x00 the shared menu block's bytes the lists do not use (verified) */
    signed char row;             /* +0x04 the cursor's row in the shown rows (verified: screen39_input) */
    signed char choice;          /* +0x05 the Yes / No choice of the confirm prompt, 0 or 1 (verified: screen41_input, screen41_draw); screen40_input clears it when an entry is chosen */
    signed char top;             /* +0x06 the first entry shown (verified) */
    char unknown_07[0x29];       /* +0x07 the shared menu block's bytes the lists do not use (inferred) */
} CardListState;
/* The front end's menu block: 0x30 bytes at 0x2ef960, up to the save buffer at 0x2ef990 (extent inferred), which every menu screen
 * uses as its own working state, each in its own way (verified from the words: the offsets below; roles inferred). Most screens keep a
 * cursor row at +4 and a value at +5, and save the setting they change at +8 to put it back on cancel. The original reaches it with
 * the address built in a register, as for a global bigger than 8 bytes. One global with a view per screen: a union. */
typedef union MenuBlock {
    unsigned char bytes[0x30];   /* the main menu (screens 2, 33), the options and control screens (5, 7, 65): their own bytes; the main
                                    menu sets the word at +0 to 1 (screen02_enter) and clears it on leaving (open) */
    BrightnessMenu brightness;   /* screens 3 and 7 */
    SoundMenu sound;             /* screens 4 to 6 */
    ControlsMenu controls;       /* screen 6 */
    CardListState card_list;     /* the save and load lists */
} MenuBlock;
extern MenuBlock menu_block AT_ABS(0x2ef960);

void continue_screen(void);
void screen33_input(void);
void screen33_enter(void);
void screen33_exit(void);

/* The automap's camera (0x40fcb8: a pointer, 0 until first shown; open). */
extern void *automap_camera AT(0x40fcb8);
void *automap_camera_init(void *camera);       /* 0x16a3d8 */
void *game_alloc(int size);                    /* 0x1ae3b8 */
void *automap_show(void);
void automap_close_reset(void *view);
void automap_clear_flag(void);                 /* 0x165648 */
void message_box_show(char *text, int a1, int a2, int a3, int a4);   /* 0x16a2d8: passes its arguments to message_box_set; the five-argument form is verified from callers and the definition's untouched argument registers (inferred roles) */
void receipt_show(struct ContainerItem *items, int count);   /* 0x16a350: passes its arguments to receipt_set (inferred) */
void keypad_open(struct Actor *target, int code);   /* 0x16a390: passes its arguments to keypad_setup (inferred) */
/* The main menu's and the continue screen's draw state (verified addresses; roles inferred). */
extern unsigned char menu_label_colour[4] AT_ABS(0x40fc18);   /* the main menu labels' colour; its alpha byte is rewritten for each label */
extern unsigned char continue_colour[4] AT_ABS(0x40fc10);     /* the continue screen's text colour (alpha rewritten) */
extern int continue_message_id AT(0x40fc88);              /* the continue screen's message (a string_lookup id into continue_messages); 0 none */
extern char *continue_messages[] AT(0x3bdbe0);             /* the offset table string_lookup reads it from (open) */
void screen32_draw(void);                      /* 0x1695a0: the main menu's draw */
void screen35_draw(void);                      /* 0x169290: the continue screen's draw */

int inv_quick_slots_active(void);


/* The memory-card prompt (0x41e620; card_prompt fills it; roles open). */
typedef struct CardPrompt {
    int zero;                    /* +0x00 cleared by card_prompt (verified) */
    int clock;                   /* +0x04 clock_accumulate_elapsed's result at the call (verified) */
    char *text;                  /* +0x08 1st argument: screen62_enter passes a string-table offset 0x7069 (verified use) */
    int style;                   /* +0x0c 2nd argument; screen62_enter passes 2 (verified use) */
    int third;                   /* +0x10 3rd argument (verified) */
    int fourth;                  /* +0x14 4th argument (verified) */
} CardPrompt;
extern CardPrompt card_prompt_state AT(0x41e620);
/* The string table (0x410770: a pointer; verified: screen62_enter). */
extern char *strings_res AT(0x410770);

int sceCdReadClock(void *clock);              /* library: fills 8 bytes with the disc clock */
void screen_sprite_set(int slot, int x0, int y0, int x1, int y1, float u0, float v0, float u1, float v1);   /* 0x1d0f18: fills sprite slot's vertices over the rectangle, uv corners (inferred) */
void screen_sprite_draw(int index);           /* 0x1d1148: draws the sprite in table slot index (inferred) */
int screen_depth(void);                    /* 0x16f0e8: how many screens are stacked (inferred) */
void card_prompt(char *text, int style, int c, int d);   /* 0x17ba98 */
void screen46_draw(void);                      /* 0x17b5f0: the memory-card message's draw */
void screen37_input(void);
void screen37_enter(void);
void screen36_enter(void);
void screen36_exit(void);
void screen62_enter(void);
void screen38_input(void);   /* 0x17b530 */
void screen38_enter(void);   /* 0x17b588 */
void screen45_input(void);   /* 0x17ae20 */
void screen45_enter(void);   /* 0x17ae28 */
void list_statics_init(void);   /* 0x17b130 */
void screen46_enter(void);   /* 0x17bcd8 */
void screen47_enter(void);   /* 0x17bd38 */
void screen48_enter(void);   /* 0x17bd88 */
void screen50_enter(void);   /* 0x17bdd8 */
void screen51_enter(void);   /* 0x17be58 */
void screen52_enter(void);   /* 0x17bea8 */
void screen53_enter(void);   /* 0x17bf10 */
void screen54_enter(void);   /* 0x17bf58 */
void screen55_enter(void);   /* 0x17bc90 */
void screen56_enter(void);   /* 0x17bfa0 */
void screen58_enter(void);   /* 0x17c020 */
void screen59_enter(void);   /* 0x17c068 */
void screen60_enter(void);   /* 0x17c0b0 */
void screen61_enter(void);   /* 0x17c0f8 */
void screen63_enter(void);   /* 0x17c188 */
void screen64_enter(void);   /* 0x17c1c0 */
void screen66_enter(void);   /* 0x17c1e8 */
void screen67_enter(void);   /* 0x17c210 */
void screen68_enter(void);   /* 0x17c238 */
void screen49_enter(void);   /* 0x17c260 */
void screen46_input(void);   /* 0x17b930 */
void screen46_exit(void);   /* 0x17bb60 */
int screen_stack_position_of(int screen);   /* 0x16f080: where the screen is in the stack (inferred from the prompt screens' use) */

/* The screen stack and the front end's update state (addresses verified;
 * roles from the port's frontend-rules.md). */
extern unsigned char screen_count AT(0x40fc7c);      /* screens stacked (verified: screen_depth) */
extern int screen_top AT(0x40fc80);                  /* the top screen's number (verified: death_push tests it against 0x23 / 0x3f) */
extern int screen_stack[] AT(0x41dfe0);              /* the stacked screens' numbers, screen_count of them (verified: screen63_input) */
/* One entry of the screen table (0x30fa80, a pointer per screen number). */
typedef struct ScreenEntry {
    void (*draw)(void);          /* +0x00 run by frontend_draw each frame for the top screen; 0 none (verified: frontend_draw) */
    void (*input)(void);         /* +0x04 run every update while the screen is on top; 0 none (verified: death_push) */
    void (*enter)(void);         /* +0x08 run when the screen becomes the top; 0 none (verified: screen_run_enter) */
    void (*exit)(void);          /* +0x0c run when it stops being the top; 0 none (verified: screen_run_exit) */
    void (*init)(void);          /* +0x10 run once by screens_init; 0 none (verified: screens_init) */
    void (*unknown_14)(void);    /* +0x14 (open: never called in the words read) */
    void (*level_setup)(void);   /* +0x18 run by hud_level_setup after the HUD objects are built; 0 none (verified: hud_level_setup) */
    void (*leave)(void);         /* +0x1c run for every screen by screens_leave_all; 0 none (verified: screens_leave_all) */
    char unknown_20[0x08];       /* +0x20 two words, 0 in every static screen record; nothing calls them (verified: the
                                  * ELF's records, the screens_* loops) */
    void (*level_load)(void);    /* +0x28 run for every screen by screens_level_load; 0 none (verified: screens_level_load) */
} ScreenEntry;
extern ScreenEntry *screen_table[] AT(0x30fa80);
extern int game_over_flag AT(0x40fc84);              /* set by game_over_set (verified) */
extern int game_over_reason AT(0x40fc88);            /* game_over_set's 2nd argument (verified; role open) */
extern int game_over_frames AT(0x40fc8c);            /* game_over_set's 3rd argument (verified; role open) */
extern int screen_cinematic AT(0x40fc78);            /* screen_set_cinematic's value; nothing reads it (frontend-rules.md) */
extern int menu_request AT(0x40fc58);                /* the in-game menu was asked for (verified: ingame_menu_poll) */
extern int screen_camera_active AT(0x40fc5c);        /* screen_set_camera_active's value (verified; reader open) */
extern int pause_banner_screen AT(0x40fc4c);         /* the screen pause_poll shows on the banner panel (inferred) */
extern BannerPanel banner_panel AT(0x2e18a8);        /* the sliding banner panel (verified: pause_poll, death_push) */
extern int pad_check_hold AT(0x410304);              /* nonzero: screen63_input checks the controller during a fade (verified use; role open) */
extern int controller_state AT(0x40fedc);            /* 2: a removed controller was seen and play resumes when it is back (inferred) */
extern struct Actor *menu_weapon AT(0x40ff70);       /* the weapon remembered by the in-game menu (verified: ingame_menu_open stores the held weapon) */
extern int skip_trigger AT(0x410480);                /* a trigger number death_push sets in front-end mode 5, a dead branch (verified use; role open) */
/* The HUD's flash bookkeeping (screen00_input; frontend-rules.md: nothing reads the timers). */
extern float hud_weapon_timer AT(0x40fdb0);          /* 20.0 after the held weapon or its ammo total changes, counts down 1/30 (verified) */
extern float hud_health_timer AT(0x40fdb4);          /* 20.0 after the hit points change or are low (verified) */
extern struct Actor *hud_last_actor AT(0x40fe88);    /* the controlled actor at the last update (verified) */
extern struct Actor *hud_last_weapon AT(0x40fe8c);   /* the weapon last seen (verified) */
extern int hud_last_health AT(0x40fe90);             /* the hit points last seen (verified) */
extern int hud_last_ammo AT(0x40fe98);               /* loaded + reserve ammo last seen (verified) */

/* The screen tint game_over_set_state starts (0x41e030; verified offsets from the stores). */
typedef struct ScreenTint {
    unsigned char red;           /* +0x00 (verified) */
    unsigned char green;         /* +0x01 */
    unsigned char blue;          /* +0x02 */
    unsigned char alpha;         /* +0x03 the tint's present alpha (open: written by the tint's draw code) */
    unsigned short frames;       /* +0x04 game_over_set_state's 4th argument (verified) */
    unsigned short alpha_max;    /* +0x06 its 5th argument, low byte (verified) */
    unsigned short frames_left;  /* +0x08 the same 4th argument; fade_active tests it (verified) */
    char pad_0a[0x02];           /* +0x0a alignment */
    int hold;                    /* +0x0c 6th argument (verified; role open) */
    int seventh;                 /* +0x10 7th argument (verified; role open) */
} ScreenTint;
extern ScreenTint screen_tint AT(0x41e030);
void screen_run_enter(void);                  /* 0x16ee88 */
void screen_run_exit(void);                   /* 0x16ee48 */
int fade_active(void);                        /* 0x16ec20: nonzero while the banner/tint fade runs (inferred) */
int fade_idle(void);                          /* 0x1d1768 */
void screen_fade(float seconds);   /* 0x1d1708 */
int sound_resume_all(int a0);                 /* 0x15efc0 */
int sound_pause_all(int a0);                  /* 0x15eef8 */
void wait_vblank(void);                       /* 0x15c210 */
extern volatile int vblank_count AT(0x41066c);            /* counts up once per vblank (verified: wait_vblank waits for it to change) */
extern int vblank_handler_installed AT(0x410670);         /* 0 until the vblank handler is installed (verified: wait_vblank complains when 0) */
void death_push_hook(void);                   /* 0x16ee40: empty */
void hud_death_hide_objects(void);            /* 0x170738 */
void screen00_input(void);                    /* 0x1727e8 */
void screen00_cb6(void);                      /* 0x1729e8: clears the HUD's first-draw state */
void screen00_cb7(void);                      /* 0x172a00: frees the alternate scope's sway */
void screen05_enter(void);
void screen03_draw(void);                     /* 0x16c6b0 */
void video_slider_draw(void);                  /* 0x16c468: the brightness slider: ten ticks and the level marker */
void screen03_input(void);                    /* 0x16c888 */
void screen03_enter(void);                    /* 0x16c9b8 */
void screen03_exit(void);                     /* 0x16ca58 */
                    /* 0x16d7a8 */
void ingame_menu_open(void);                  /* 0x172a18 */
void ingame_menu_close(void);                 /* 0x172a90 */
void ingame_menu_close_on_button(void);       /* 0x16fff8 */
void screen_set_cinematic(int flag);          /* 0x172e68 */
void screen_flag_aim_fired(void);             /* 0x172e70 */
void screen_set_camera_active(int flag);   /* 0x172ed8 */
void ingame_menu_set_mode(struct Actor *weapon);       /* 0x175de8: remembers the weapon (menu_weapon) */
void ingame_menu_set_mode_alt(struct Actor *weapon);   /* 0x175e28: the same store */
void screen10_input(void);                    /* 0x178278 */
void screen14_input(void);                    /* 0x1790c0 */

/* Batch 15 additions (screens 30-34, game state 0). */
void screen30_enter(void);                    /* 0x1691d0 */
void screen30_input(void);                    /* 0x1691f8 */
void screen31_input(void);                    /* 0x169238 */
void screen31_enter(void);                    /* 0x169280 */
void screen32_enter(void);                    /* 0x169b00 */
void screen32_input(void);                    /* 0x169b20 */
void screen32_exit(void);                     /* 0x169b28 */
void screen34_enter(void);                    /* 0x169b30 */
void screen34_input(void);                    /* 0x169b38 */
void screen34_exit(void);                     /* 0x169b40 */
void gamestate00_cb0(void);                   /* 0x169b48 */
void gamestate00_cb3(void);                   /* 0x169b70 */

void death_banner_statics_init(void);        /* 0x169c98: zeroes the banner panel's screen and queued words (inferred); the export's range goes on into menu_model_add_material_cb at 0x169cb0, written in its file */

/* ---- Batch 16: the sound and controls options screens (4 to 6; their views of menu_block are above) ---- */
extern char toggle_separator_text[2] AT_ABS(0x40fd08);   /* "/" (verified: its bytes), drawn between the two choices of screen 5 */
void screen04_draw(void);                     /* 0x16cde8 */
void screen04_input(void);                    /* 0x16d1c0 */
void screen04_enter(void);                    /* 0x16d3a0 */
void screen04_exit(void);                     /* 0x16d418 */
void screen05_draw(void);                     /* 0x16d458 */
void screen05_input(void);                    /* 0x16d708 */
void screen05_exit(void);                     /* 0x16d7c0 */
void screen06_draw(void);                     /* 0x16dbb8 */
void screen06_input(void);                    /* 0x16e328 */
void screen06_enter(void);                    /* 0x16e538 */
void screen06_exit(void);                     /* 0x16e588 */
void audio_sliders_draw(void);                /* 0x16caa8 */

void screen07_input(void);                    /* 0x16eaa8: the control-scheme picker */
void screen07_enter(void);                    /* 0x16eba8 */
void screen07_exit(void);                     /* 0x16ebc0 */
void screen08_draw(void);                     /* 0x16f158: clears the view, draws the frontend debug text */
void view_clear(void);                        /* 0x1d0318 */
void screen08_input(void);                    /* 0x1704d8: the debug level-select screen's input */
/* The control-scheme screen's (screen 7) rows: 14 of them from 0x2ef7b8, 8 bytes each: where a row's text goes on the screen (inferred from
 * controls_rows_draw's use and the port's CONTROL_ROWS table; verified offsets). */
typedef struct ControlsRow {
    int x;                       /* +0x00 the text's left edge, in frame-buffer pixels (verified use) */
    int y;                       /* +0x04 its top edge (verified use) */
} ControlsRow;
extern ControlsRow controls_rows[14] AT(0x2ef7b8);
extern char *controls_row_prefixes[14] AT(0x2ef828);   /* each row's leading text (an icon code or a name, e.g. "left analog stick "; verified use) */
extern int *controls_scheme_actions[3] AT(0x2ef860);   /* per control scheme, the string-table action number of each row (verified use; the port's SCHEMES) */
extern char *controls_action_names[] AT(0x3bda48);      /* the offset table string_lookup reads the actions' names from (verified use) */
void controls_rows_draw(void);                /* 0x16e590: draws screen 7's 14 rows */
extern char *controls_scheme_names[] AT(0x3bda38);       /* the offset table string_lookup reads the control schemes' names from, by scheme 0 to 2 (verified use) */
void screen07_draw(void);                     /* 0x16e798 */
void screen42_draw(void);                     /* 0x141e58: draws screen 10 (verified) */
void screen42_input(void);                    /* 0x141e60 */
#endif
