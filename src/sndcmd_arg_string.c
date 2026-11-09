/* sndcmd_arg_string 0x15a838: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Copies a C string into the open sound command's argument buffer at the current word and moves the word count on past
 * the string and its terminator, rounded up to whole 16-bit words: (length + 2) / 2 (verified: the words; the extra
 * store of the terminator after strcpy is the original's). The count is this file's own gp-relative word. */
#include "sound.h"
#include "system.h"

OWN(0x40fadc, int sndcmd_arg_count);

void sndcmd_arg_string(const char *text)
{
    char *dest;
    int length;

    dest = (char *)sndcmd_args;
    dest += sndcmd_arg_count * 2;
    strcpy(dest, text);
    length = strlen(text);
    dest[length] = 0;
    length += 2;
    sndcmd_arg_count += length / 2;
}
