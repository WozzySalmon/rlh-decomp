/* cutscene.h: the cutscene subtitles (0x161128-0x161898). Labels: verified, inferred, open. */
#ifndef CUTSCENE_H
#define CUTSCENE_H
#include "rlh.h"

extern char *cutscene_subtitles[2000] AT(0x2ddb08);  /* subtitle text by number, pointing into the language text lines; 0 none (verified: 8000 bytes cleared) */
extern int cutscene_audio_index AT(0x40fb7c);        /* the current cutscene voice line / subtitle number (verified) */
extern void *cutscene_current_actor AT(0x40fb80);    /* the actor now speaking; -1 after loading the subtitles (type inferred) */

void cutscene_parse_subtitle(char *line);            /* 0x161128: the text after "Cutscene," */
void cutscene_load_subtitles(void);                  /* 0x161248 */
void cutscene_set_audio_index(int index);            /* 0x161860 */
void cutscene_set_current_actor(void *actor);        /* 0x161898 */

int sscanf(const char *s, const char *format, ...);  /* 0x28db00 */

#endif
