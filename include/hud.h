/* hud.h: the in-game HUD's draw routines and state (the panels, bars and
 * the lock-on reticle). Addresses from the disassembly (verified); roles
 * from the port's function-notes.tsv unless said (inferred / open). */
#ifndef HUD_H
#define HUD_H
#include "rlh.h"
#include "screen.h"
#include "maths.h"

/* The update counter hud_reticle_set stored (verified: screen00_draw projects the reticle while it is under 2 updates old). */
extern unsigned int hud_reticle_frame AT(0x40fe78);

/* hud_panel_fade's state: the last hit points and armour charges it saw,
 * and the fade it counts down from 255 (verified use; roles inferred). */
extern int hud_panel_last_health AT(0x40fe9c);
extern int hud_panel_last_charges AT(0x40fea0);
extern int hud_panel_timer AT(0x40fea4);

/* The colour pulse hud_lerp_colour steps (phase 1-12 is the pulse's
 * ramp, the step flips its sign outside it; verified use, roles inferred). */
extern int hud_pulse_phase AT(0x40feac);
extern int hud_pulse_step AT(0x40feb0);

/* The health panel's flash (hud_health_frame_draw; verified use, roles inferred):
 * player_last_heal (0x40feb4) and player_last_ammo (0x40feb8, player.h) are
 * the two flashes' lengths, set elsewhere; these count them. */
extern int hud_flash_left AT(0x40febc);    /* updates left in the present step */
extern int hud_flash_phase AT(0x40fec0);   /* counts steps down; below 0 the rest colour shows */

/* Eases a colour (4 ints, RGBA) of a HUD object toward `target` in `steps` updates (0x173468; verified use). */
void hud_fade_colour(int object, int *target, int steps);
/* 0x173198: eases the colour `from` toward `to` by `amount` (0..1) into a work colour; with
 * `pulse` pulses its alpha near 0, writes it to `out` (if any) and, with
 * `update_sprite`, to HUD object `object`'s sprite colour (verified use). */
void hud_lerp_colour(float amount, unsigned char *from, unsigned char *to, int object, int pulse, int update_sprite, unsigned char *out);

void ui_camera_begin(int a0, int a1, int a2, int a3, int a4);   /* 0x16f180: begins an overlay pass (argument roles open) */
void hud_end(void);                                              /* 0x16f498 */
int gs_reg_set(int setting, int value);                          /* 0x24de50: appends a GS register write for setting n (inferred); returns 1 when it did, else 0 (verified: its exits set v0; declared void, frontend_draw is 8 words off) */
void hud_scope_draw(void);                                       /* 0x170ed8 */
void hud_scope_alt_draw(void);                                   /* 0x171538 */
void hud_missile_draw(void);                                     /* 0x171e60 */
void hud_reticle_project(void);                                  /* 0x172500 */
void hud_reticle_draw(void);                                     /* 0x172590 */
void hud_panel_draw(int a0);                                     /* 0x173d88 */
void screen00_draw(void);                                        /* 0x172698 */
int hud_panel_fade(void);                                        /* 0x172f00 */
/* The ammo text's colour (RGBA 191, 152, 67, 255; verified bytes). */
extern unsigned char hud_ammo_colour[4] AT_ABS(0x40fcf0);
int hud_weapon_flash(int object);                               /* 0x16a078: the flash byte (+0x86) of a HUD object (function-notes) */
void hud_weapon_flash_set(int object, int on, unsigned char steps);   /* 0x169ff8: for each of the object's ten colour entries: on sets current to 0 and fade_to to fade_from, else fade_to 0 and current fade_from; alpha = fade_from / steps (verified from the words; roles inferred) */
/* HUD colour records (RGBA bytes, verified from the bytes). */
extern unsigned char hud_health_colour_full[4] AT_ABS(0x40fda0);   /* 255, 48, 0, 255 (red); hud_health_draw eases from it ... */
extern unsigned char hud_health_colour_low[4] AT_ABS(0x40fda8);    /* ... to 48, 255, 0, 255 (green) by the health fraction (inferred) */
extern unsigned char hud_armour_colour[4] AT_ABS(0x40fec8);        /* 163, 140, 49, 255 */
/* The minigame HUD's colours (RGBA bytes, verified from the bytes). */
extern unsigned char minigame_track_colour[4] AT_ABS(0x40fd78);   /* 128, 0, 0, 255: a stage's track and the struggle's meter */
extern unsigned char minigame_frame_colour[4] AT_ABS(0x40fd80);   /* 128, 128, 0, 255: a stage's and the struggle bar's outline */
extern unsigned char minigame_zone_colour[4] AT_ABS(0x40fd88);    /* 0, 128, 0, 255: a stage's zone */
extern unsigned char minigame_cursor_colour[4] AT_ABS(0x40fd90);  /* 255, 255, 255, 255: a stage's cursor */
extern int minigame_button_sprite AT(0x40ff20);   /* the button the player pressed: the sprite the choice's flash draws (stored here by hud_minigame_draw; role inferred) */
void hud_health_draw(float y);                                   /* 0x173898 */
void hud_armor_draw(float y);                                    /* 0x173ae8 */
void hud_email_icon_draw(float y);                               /* 0x173d08 */
void hud_weapon_draw(float y);                                   /* 0x172f88: y is the weapon panel height (inferred) */
void hud_health_frame_draw(float y);                             /* 0x1735e0: y is the panel height (inferred) */
void hud_minigame_draw(void);                                    /* 0x16f5b8: the bars scene's stages, the struggle's bar or the choice's prompt, and the pressed button */


/* The sniper-scope HUD's model (record 372; the alternate scope's is 375): hud_scope_models_draw files the model's atomics by
 * their first material's name into these (verified from the words; roles inferred). */
extern unsigned char *scope_power_materials[8] AT(0x41e048);     /* "PowerMat1".."PowerMat8": the ready bar's segments' materials (scope_ready_bar) */
extern unsigned char *scope_bearing_materials[12] AT(0x41e068);  /* "BearingMat1".."BearingMat12": the offset gauge's segments' materials (scope_offset_gauge) */
extern int scope_power_geometry AT(0x40fdc4);           /* the geometry of the last PowerMat atomic; nonzero once the model is filed (open) */
extern int scope_bearing_geometry AT(0x40fdc8);         /* the geometry of the last BearingMat atomic (open) */
extern int scope_ring_geometry AT(0x40fdcc);            /* the geometry of the "CenterRingMat" atomic (open) */
extern unsigned char *scope_ring_material AT(0x411254); /* that atomic's material: scope_centre_lamp writes its colour (+4) */
extern unsigned char scope_transparent_colour[4] AT(0x40fdd0);   /* the "Transparent" material's colour (+4), copied (verified) */
extern unsigned char scope_opaque_colour[4] AT(0x40fdd8);        /* the "Opaque" material's colour (verified) */
/* The missile HUD's model (records 373 and 374): hud_missile_models_draw files the model's materials by name into these (verified from the words; roles inferred). */
extern unsigned char *missile_spinners[12] AT_ABS(0x41e098);   /* "Spinner1".."Spinner12": the heading lamps (the first three from the second model); missile_heading_lamps writes their alpha (+7) */
extern unsigned char *missile_centre_ring AT(0x411258);        /* "CenterRing": a lock lamp (missile_lock_lamps) */
extern unsigned char *missile_pointer AT(0x41125c);            /* "Pointer" */
extern unsigned char *missile_outer_ring AT(0x411260);         /* "OuterRing": the range lamp (missile_range_lamp) */
extern unsigned char *missile_inner_ring AT(0x411264);         /* "InnerRing": the second lock lamp */
/* The two brightness levels of the missile HUD's lamps, each a material's alpha. One record, not two words (inferred: the
 * original never moves the load of the second into a branch's delay slot, which this compiler does with a small variable of
 * its own, but not with a small record's second field; it is the same in all four functions that use them). */
typedef struct MissileLampAlpha {
    int dim;                     /* +0x00 the "Transparent" material's (verified: hud_missile_models_draw) */
    int bright;                  /* +0x04 the "Opaque" material's (verified: the same) */
} MissileLampAlpha;
extern MissileLampAlpha missile_lamp_alpha AT(0x40fe58);
void missile_heading_lamps(int selected, float blend);   /* 0x171b60 */
void missile_lock_lamps(int locked, float progress);     /* 0x171c30 */
void missile_range_lamp(float range);                    /* 0x171d50 */
void hud_missile_models_draw(void);                      /* 0x171828 */
void hud_scope_models_draw(void);   /* 0x170a48 */
void scope_ready_bar(float fill);   /* 0x170c08 */
void scope_offset_gauge(float offset);   /* 0x170cd0 */
void scope_centre_lamp(int on, float offset);    /* 0x170e50 */
void hud_scope_alt_models_draw(void);   /* 0x1714a0 */
extern void *scope_alt_shaft AT(0x40fe20);   /* the alternate scope's "HUDshaft" atomic (hud_scope_alt_models_draw; verified store) */
/* The scope view's readouts (the block at 0x2b8980, which also holds scope_forward at +0x10; offsets verified from the HUD draws, roles inferred). */
typedef struct ScopeView {
    RwV3d eye;                   /* +0x00 where the scope looks from (verified: player_fire_shot) */
    char pad_0c[0x04];           /* +0x0c the vector's unused fourth word */
    RwV3d forward;               /* +0x10 the scope's forward unit vector (player.h's scope_forward, 0x2b8990; verified: player_fire_shot reads it off scope_view's base) */
    char pad_1c[0x04];           /* +0x1c the vector's unused fourth word */
    RwV3d right;                 /* +0x20 the camera's right unit vector (verified: player_fire_shot) */
    char pad_2c[0x04];           /* +0x2c the vector's unused fourth word */
    RwV3d hit;                   /* +0x30 copied to a shot's second vector (verified; role inferred) */
    char pad_3c[0x04];           /* +0x3c the vector's unused fourth word */
    RwV3d normal;                /* +0x40 copied to a shot's third vector (verified; role inferred) */
    char pad_4c[0x04];           /* +0x4c the vector's unused fourth word */
    float range;                 /* +0x50 the distance to the target, metres: shown as "%6.2fm" below 1000, else "999.99m" */
    struct Actor *target;        /* +0x54 the actor in the sights; 0 none */
    char unknown_58[0x04];       /* +0x58 nothing in the game's code touches it by name or cast (inferred) */
    float zoom;                  /* +0x5c the magnification shown as "...x" */
    float fov;                   /* +0x60 the view angle, radians (verified: player_fire_shot) */
    float angle_a;               /* +0x64 an angle readout (shown negated) */
    float angle_b;               /* +0x68 an angle readout */
    float ready;                 /* +0x6c the ready bar's fill 0 to 1 (passed to scope_ready_bar) */
} ScopeView;
extern ScopeView scope_view AT(0x2b8980);
void text_draw_hud_string(char *text, int x, int y, unsigned char *colour, int a4);   /* 0x1b23f0 (argument roles inferred: the last is 0 or 1 at the calls) */
void sway_add_scope(void *clump, void *shaft, float a, float b, float c);   /* 0x19f960: the floats are in f12 to f14, the pointers in a0 and a1 (verified; the order of the two kinds is free for the compiler, this one gives the original's scheduling); roles open */
void sway_apply_scope(void *clump);   /* 0x19fab8 */
#endif
