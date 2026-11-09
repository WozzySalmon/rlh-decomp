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
void movie_play(const char *name, int a1);    /* 0x158b00 */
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
    char unknown_0a[0x02];
    int timer_active;            /* +0x0c the timer counts down (verified) */
    int closing;                 /* +0x10 sliding out (verified) */
    short position;              /* +0x14 the slide, BANNER_SHOWN to BANNER_HIDDEN (verified) */
    char unknown_16[0x02];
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
void *menu_model_add_material_cb(void *material, MenuModel *model) AT(0x169cb0);   /* RpGeometryForAllMaterials callback: stores the material pointer in the model's first free colour entry and sets that entry's three bytes (+4..+6) to the material's byte 7; always returns the material (verified from the words, role inferred) */
void menu_model_matrix_init(void);   /* 0x169d70 */
RwMatrix *menu_model_matrix(void);   /* 0x169e18 */

/* Main menu (screen 33) state (verified addresses; meanings inferred). */
extern unsigned int menu_idle_start AT(0x40fc1c);   /* update counter at the last input; 0 unset */
extern int menu_labels_shown AT(0x40fc20);          /* set by screen33_enter, cleared by its exit */
extern signed char menu_row AT(0x40fc24);           /* main menu cursor 0-2 */
extern int continue_cursor AT(0x40fc14);            /* 0 Yes, 1 No (verified) */
extern unsigned char black_tint[4] AT(0x40fc30);    /* the tint's colour bytes (inferred) */
extern int brightness AT(0x410660);   /* the display brightness, 78 to 178 (the export's name; verified range) */
extern int continue_open AT(0x40fc50);              /* cleared when the continue screen closes (open) */
extern char attract_movie[] AT(0x3f81c0);           /* "fmv/Ch0/pro..." the attract movie's name (verified) */
/* Two bytes cleared when the main menu's row 1 (Load) is chosen (open). */
extern unsigned char menu_load_state[8] AT_ABS(0x2ef960);
/* The same block as the brightness screen (screen 3) sees it (verified offsets from the words): its level 0-10 is a signed byte at +5
 * (menu_load_state[5]), and the brightness value the screen was entered with (screen03_enter) is the word at +8. brightness_saved is
 * that word read apart from the block; screen03_exit reads it with the address built from lui. */
typedef struct BrightnessMenu {
    char unknown_00[5];
    signed char level;           /* +0x05 the slider's level, 0 to 10; brightness = level * 10 + 78 (verified) */
    char unknown_06[2];
    int saved;                   /* +0x08 the brightness on entering; restored on cancel (verified use) */
} BrightnessMenu;
extern BrightnessMenu brightness_menu AT_ABS(0x2ef960);
extern int brightness_saved AT_ABS(0x2ef968);

void continue_screen(void);
void screen33_input(void);
void screen33_enter(void);
void screen33_exit(void);

/* The automap's camera (0x40fcb8: a pointer, 0 until first shown; open). */
extern void *automap_camera AT(0x40fcb8);
void *automap_camera_init(void *camera);       /* 0x16a3d8 */
void *game_alloc(int size);                    /* 0x1ae3b8 */
void *automap_show(void);
void automap_close_reset(void);
void automap_clear_flag(void);                 /* 0x165648 */
void message_box_show(char *text, int a1, int a2, int a3, int a4);   /* 0x16a2d8: passes its arguments to message_box_set; the five-argument form is verified from callers and the definition's untouched argument registers (inferred roles) */
void receipt_show(struct ContainerItem *items, int count);   /* 0x16a350: passes its arguments to receipt_set (inferred) */
void keypad_open(struct Actor *target, int code);   /* 0x16a390: passes its arguments to keypad_setup (inferred) */
/* The main menu's and the continue screen's draw state (verified addresses; roles inferred). */
extern unsigned char menu_label_colour[4] AT(0x40fc18);   /* the main menu labels' colour; its alpha byte is rewritten for each label */
extern unsigned char continue_colour[4] AT(0x40fc10);     /* the continue screen's text colour (alpha rewritten) */
extern int continue_message_id AT(0x40fc88);              /* the continue screen's message (a string_lookup id into continue_messages); 0 none */
extern char continue_messages[] AT(0x3bdbe0);             /* the offset table string_lookup reads it from (open) */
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
    char unknown_0a[0x02];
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

void death_banner_statics_init(void);        /* 0x169c98: zeroes the banner panel's screen and queued words (inferred); the export's range goes on into menu_model_add_material_cb at 0x169cb0 */

#endif
