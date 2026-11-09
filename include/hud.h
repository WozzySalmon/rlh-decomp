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

void view_clear_depth(void);                                    /* 0x1cfc98: clears only the depth buffer of the game view's camera (function-notes) */
void ui_camera_begin(int a0, int a1, int a2, int a3, int a4);   /* 0x16f180: begins an overlay pass (argument roles open) */
void hud_end(void);                                              /* 0x16f498 */
void gs_reg_set(int setting, int value);                         /* 0x24de50: appends a GS register write for setting n (inferred) */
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
extern unsigned char hud_health_colour_full[4] AT(0x40fda0);   /* 255, 48, 0, 255 (red); hud_health_draw eases from it ... */
extern unsigned char hud_health_colour_low[4] AT(0x40fda8);    /* ... to 48, 255, 0, 255 (green) by the health fraction (inferred) */
extern unsigned char hud_armour_colour[4] AT(0x40fec8);        /* 163, 140, 49, 255 */
void hud_health_draw(float y);                                   /* 0x173898 */
void hud_armor_draw(float y);                                    /* 0x173ae8 */
void hud_email_icon_draw(float y);                               /* 0x173d08 */
void hud_weapon_draw(float y);                                   /* 0x172f88: y is the weapon panel height (inferred) */
void hud_health_frame_draw(float y);                             /* 0x1735e0: y is the panel height (inferred) */

#endif
