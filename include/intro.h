/* intro.h: the intro sequence state (game state 0x4a; the port's function-notes: intro_skip, gamestate4a_cb2). */
#ifndef INTRO_H
#define INTRO_H
#include "rlh.h"
#include "screen.h"
#include "path.h"
#include "bitmap.h"

extern int intro_stage AT(0x411104);            /* 0..6: which part of the intro runs; advanced by gamestate4a_cb1 (verified) */
extern int intro_stage_seconds AT(0x41110c);    /* seconds the part lasts at most (verified) */
extern int intro_skip_seconds AT(0x411110);     /* seconds after which pad bit 0x40 skips it (verified) */
extern int intro_image AT(0x411108);            /* the intro image index shown by gamestate4a_cb2 (inferred) */
extern int intro_enabled AT(0x40fed8);          /* 0 stops the sequence from advancing (role open) */
#include "state.h"   /* state_frame_counter */
extern char intro_movie_a[] AT(0x3f4c80);       /* "fmv/Ch0/dm_intro.pss" (verified) */
extern char intro_movie_b[] AT(0x3f4c98);       /* "fmv/Ch0/ProA1In1.pss" (verified) */
extern int intro_unknown_100 AT(0x411100);      /* zeroed by gamestate4a_cb0; no other reader found (role open) */
void gamestate4a_cb0(void);                     /* 0x1000c8: the intro's enter */
void intro_skip(void);                          /* 0x100130: the pad bit 0x40 skip */
void gamestate4a_cb3(void);                     /* 0x100340: empty */
void intro_nothing(void) AT_FN(0x100160);          /* unnamed in the export: the empty routine (jr ra) between intro_skip and gamestate4a_cb1, which gamestate4a_cb2 tail-calls (verified: the words) */
void gamestate4b_cb0(void);                     /* 0x100348: plays the intro movie, then state 0x4a */
void gamestate4b_cb1(void);                     /* 0x100378: empty */
void gamestate4b_cb2(void);                     /* 0x100380: empty */
void gamestate4b_cb3(void);                     /* 0x100388: empty */
extern char intro_movie_c[] AT(0x3f5510);       /* "fmv/dm_intro.pss" (verified: the string symbol s_fmv/dm_intro.pss_003f5510) */

/* Game state 0x49 (the splash slides; the port's notes: gamestate49_cb0). */
extern int splash_slide AT(0x411118);           /* the slide shown, 2..5; 5 is the first (inferred) */
extern char splash_bitmap_name[] AT(0x40f530);  /* "title" (verified: the string symbol s_title_0040f530) */
void gamestate49_cb0(void);                     /* 0x1003a8 */
void gamestate49_cb1(void);                     /* 0x100410 */
void gamestate49_cb2(void);                     /* 0x100490 */
void gamestate49_cb3(void);                     /* 0x100498: empty */
#endif
