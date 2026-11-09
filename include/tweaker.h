/* tweaker.h: the tweaker script reader's text helpers (tweaker_process_script, 0x1e1350, calls them; the export's address). Each takes the address of
 * the script text pointer (`char **cursor`, verified) and advances it. */
#ifndef TWEAKER_H
#define TWEAKER_H
#include "rlh.h"
#include "cutscene.h"

/* The C library's character class table (newlib's _ctype_, inferred): entry c + 1 for character c; bit 8 is white space (verified from the words). */
extern const char ctype_flags[257] AT_ABS(0x40dd50);

#define TWEAKER_IS_SPACE(c) (((ctype_flags + 1)[c]) & 8)

int tweaker_token_kind(const char *text);        /* 0x1e10a0: of the first character: 0 for ';', 1 '=', 2 '{', 3 '}', 5 white space, else 4 a word (verified) */
int tweaker_read_int(char **cursor);             /* 0x1e1108: sscanf "%d", then skips the white space after the number; returns the value (verified) */
float tweaker_read_float(char **cursor);         /* 0x1e11a0: sscanf "%f", skips the white space after; returns the value (verified) */
int tweaker_read_string(char **cursor, char *out);   /* 0x1e1270: sscanf "%s" into out, steps over the word (by strlen of the result) and the white space after; returns sscanf's result (verified) */
void tweaker_skip_line(char **cursor);           /* 0x1e1320: advances past the next newline (verified) */
#endif
