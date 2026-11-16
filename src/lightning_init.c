/* lightning_init 0x1d3520: byte for byte the original's (match_check.py: MATCH, 2026-11-09 ).
 * The original loads the eight colour words into locals first and stores them word 21 first, then 14 to 20.
 * Initialises a Lightning actor's data: phase 0, window head 1000 and tail 999, the window
 * speed 1 / (the float at +0x70, unknown_70) or 1000 when that is 0 (compared with the phase
 * just cleared, as the words do), each of the eight colour words clamped to 255 when it is
 * 256 or more, and was_on cleared (verified from the words; roles open). */
#include "lightning.h"

void lightning_init(Actor *actor)
{
    LightningData *d = LIGHTNING(actor);
    float length = *(float *)d->unknown_70;   /* the word at +0x70, a float the header leaves unnamed (open) */
    int *word = (int *)d;   /* the colour words are words 14 to 21 */

    d->phase = 0;
    d->head = 1000.0f;
    d->tail = 999.0f;
    if (length != d->phase)
        d->window_speed = 1.0f / length;
    else
        d->window_speed = 1000.0f;
    {
        int c0 = word[14], c1 = word[15], c2 = word[16], c3 = word[17], c4 = word[18], c5 = word[19], c6 = word[20], c7 = word[21];

        if ((unsigned)c0 >= 256)
            c0 = 255;
        if ((unsigned)c1 >= 256)
            c1 = 255;
        if ((unsigned)c2 >= 256)
            c2 = 255;
        if ((unsigned)c3 >= 256)
            c3 = 255;
        if ((unsigned)c4 >= 256)
            c4 = 255;
        if ((unsigned)c5 >= 256)
            c5 = 255;
        if ((unsigned)c6 >= 256)
            c6 = 255;
        if ((unsigned)c7 >= 256)
            c7 = 255;
        /* the original's store order (verified: the words): word 21 first */
        word[21] = c7;
        word[14] = c0;
        word[15] = c1;
        word[16] = c2;
        word[17] = c3;
        word[18] = c4;
        word[19] = c5;
        word[20] = c6;
    }
    d->was_on = 0;
}
