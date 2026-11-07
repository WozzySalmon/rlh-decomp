/* screen.h: the front end's screens (the screen stack, the banner panel,
 * the continue screen, the main menu, the HUD and menu models). Addresses
 * from the disassembly (gp = 0x416f70); meanings from the port's
 * frontend-rules.md. Labels: verified, inferred, open. */
#ifndef SCREEN_H
#define SCREEN_H
#include "rlh.h"
#include "anim.h"
#include "maths.h"

/* Pad bits that came down this update (named by the export); bit 0x40 is
 * Cross, 0x1000 / 0x4000 are the D-pad's up / down (verified). */
extern unsigned int pad_pressed;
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
void sound_stop_all(int a0);                  /* 0x15f090 */
void sound_frame_update(void);                /* 0x15f1c8 */
void sound_sync(void);                        /* 0x15f208 */
int sound_handle_status(int handle);          /* 0x160ae0: 0 once the sound is done (inferred) */
void screen_push(int screen);                 /* 0x16eff0 */
void screen_push_enter(int screen, int a1);   /* 0x16ef78 */
void screen_pop(void);                        /* 0x16f018 */
void screen_pop_to_game(void);                /* 0x16ef40 */
void screen63_input(void);                    /* 0x175818: the controller-removed check, run inside most screens' input */
void game_over_set(int flag, int reason, int frames);   /* 0x172ee0 */
/* 0x16ebf0: starts the screen tint toward a colour (r, g, b, frames, alpha, hold, a6):
 * argument roles inferred from frontend-rules.md. */
void game_over_set_state(int r, int g, int b, int frames, int alpha, int hold, int a6);
void save_set_load_mode(int mode);            /* 0x1cc758 */
void level_request(unsigned int level);       /* 0x1931f0 */
void movie_play(const char *name, int a1);    /* 0x158b00 */
void message_box_set(void);                   /* 0x17b3f8 */
void receipt_set(void);                       /* 0x179120 */
void keypad_setup(void);                      /* 0x17ad60 */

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
    char unknown_00[0x04];
    unsigned char fade_from;     /* +0x04 (open) */
    unsigned char fade_to;       /* +0x05 (open) */
    char unknown_06[0x01];
    unsigned char alpha;         /* +0x07 (open) */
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

/* Main menu (screen 33) state (verified addresses; meanings inferred). */
extern unsigned int menu_idle_start AT(0x40fc1c);   /* update counter at the last input; 0 unset */
extern int menu_labels_shown AT(0x40fc20);          /* set by screen33_enter, cleared by its exit */
extern signed char menu_row AT(0x40fc24);           /* main menu cursor 0-2 */
extern int continue_cursor AT(0x40fc14);            /* 0 Yes, 1 No (verified) */
extern unsigned char black_tint[4] AT(0x40fc30);    /* the tint's colour bytes (inferred) */
extern int continue_open AT(0x40fc50);              /* cleared when the continue screen closes (open) */
extern char attract_movie[] AT(0x3f81c0);           /* "fmv/Ch0/pro..." the attract movie's name (verified) */
/* Two bytes cleared when the main menu's row 1 (Load) is chosen (open). */
extern unsigned char menu_load_state[8] AT(0x2ef960);

void continue_screen(void);
void screen33_input(void);
void screen33_enter(void);
void screen33_exit(void);

/* The automap's camera (0x40fcb8: a pointer, 0 until first shown; open). */
extern void *automap_camera AT(0x40fcb8);
void *automap_camera_init(void *camera);       /* 0x16a3d8 */
void *game_alloc(int size);                    /* 0x1ae3b8 */
void mem_layer_push(int layer, int a1);        /* 0x1bc7f0 */
void mem_layer_pop(int layer);                 /* 0x1bc848 */
void *automap_show(void);
void automap_close_reset(void);
void automap_clear_flag(void);                 /* 0x165648 */
void message_box_show(void);
void receipt_show(void);
void keypad_open(void);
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
extern char *strings_res __attribute__((section(".data")));

int sceCdReadClock(void *clock);              /* library: fills 8 bytes with the disc clock */
int clock_accumulate_elapsed(void);           /* 0x1b36b8 */
int screen_depth(void);                       /* 0x16f0e8: how many screens are stacked (inferred) */
void card_prompt(char *text, int style, int c, int d);   /* 0x17ba98 */
void screen37_input(void);
void screen37_enter(void);
void screen36_enter(void);
void screen36_exit(void);
void screen62_enter(void);

#endif
