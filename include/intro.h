/* intro.h: the intro sequence state (game state 0x4a; the port's function-notes: intro_skip, gamestate4a_cb2). */
#ifndef INTRO_H
#define INTRO_H
#include "rlh.h"
#include "screen.h"
#include "path.h"

extern int intro_stage AT(0x411104);            /* 0..6: which part of the intro runs; advanced by gamestate4a_cb1 (verified) */
extern int intro_stage_seconds AT(0x41110c);    /* seconds the part lasts at most (verified) */
extern int intro_skip_seconds AT(0x411110);     /* seconds after which pad bit 0x40 skips it (verified) */
extern int intro_image AT(0x411108);            /* the intro image index shown by gamestate4a_cb2 (inferred) */
extern int intro_enabled AT(0x40fed8);          /* 0 stops the sequence from advancing (role open) */
#include "state.h"   /* state_frame_counter */
extern char intro_movie_a[] AT(0x3f4c80);       /* "fmv/Ch0/dm_intro.pss" (verified) */
extern char intro_movie_b[] AT(0x3f4c98);       /* "fmv/Ch0/ProA1In1.pss" (verified) */
#endif
