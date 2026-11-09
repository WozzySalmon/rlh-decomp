/* cutscene.h: the cutscene subtitles (0x161128-0x161898). Labels: verified, inferred, open. */
#ifndef CUTSCENE_H
#define CUTSCENE_H
#include "rlh.h"
#include "text.h"

extern char *cutscene_subtitles[2000] AT(0x2ddb08);  /* subtitle text by number, pointing into the language text lines; 0 none (verified: 8000 bytes cleared) */
extern int cutscene_audio_index AT(0x40fb7c);        /* the current cutscene voice line / subtitle number (verified) */
extern void *cutscene_current_actor AT(0x40fb80);    /* the actor now speaking; -1 after loading the subtitles (type inferred) */

extern int cutscene_audio_index_abs AT(0x40fb7c);    /* the same word as cutscene_audio_index: cutscene_draw_subtitle's first read of it is lui + lw, its later ones gp-relative, so the original's file saw it as another file's word and its own (verified, matching trial) */
int voice_line_alive(void *actor);                   /* 0x155d78: nonzero while the actor's voice line plays (inferred from cutscene_draw_subtitle) */
void cutscene_draw_subtitle(void);                   /* 0x161328 */

void cutscene_parse_subtitle(char *line);            /* 0x161128: the text after "Cutscene," */
void cutscene_load_subtitles(void);                  /* 0x161248 */
void cutscene_set_audio_index(int index);            /* 0x161860 */
void cutscene_set_current_actor(void *actor);        /* 0x161898 */

int ceil_log2(unsigned int x);                       /* 0x1610d0: log2 rounded up; 0 ends the program (verified: the port's note) */

/* A movie subtitle record (16 bytes), table of them at 0x2dfa48 (verified: subtitle_parse_times, movie_draw_subtitle). */
typedef struct MovieSubtitle {
    char *text;                  /* +0x00 the subtitle's text, inside the language text line; 0 none (verified) */
    int minutes;                 /* +0x04 start minute (verified: parse_times scans two characters into it) */
    int seconds;                 /* +0x08 start second (verified) */
    int last;                    /* +0x0c 0, but 1 on the final record: no later one to wait for (inferred: movie_load_subtitles sets it, movie_draw_subtitle tests it) */
} MovieSubtitle;
extern MovieSubtitle movie_subtitles[] AT(0x2dfa48);
extern int movie_subtitle_current AT(0x40fb50);      /* index of the movie subtitle shown now; -1 none (verified) */
void movie_subtitle_set_scale(float x, float y);     /* 0x161dc0: inferred from movie_load_subtitles' tail call (0.75, 0.75) */
void movie_subtitle_set_font(int font);               /* 0x161db0: stores the font (word at gp 0x411244; verified) */
void movie_subtitle_set_colour(unsigned long colour); /* 0x161db8: stores the 64-bit colour (gp 0x411248; verified) */
int movie_subtitle_printf(int state, int a1, int a2, int a3, const char *format, ...);   /* 0x162480: draws formatted text; returns the new state (inferred from movie_draw_subtitle; a3 is read as a signed char) */
void movie_draw_subtitle(unsigned long time_ms, int *state);   /* 0x1616a0 */
void movie_load_subtitles(const char *movie);        /* 0x161590 */
void subtitle_parse_times(char *line, int index);    /* 0x161458: "mm:ss text" into movie_subtitles[index] */

int sscanf(const char *s, const char *format, ...);  /* 0x28db00 */

#endif
