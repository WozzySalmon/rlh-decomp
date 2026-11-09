/* lightning_init 0x1d3520: UNCHECKED (match_check.py: NO MATCH, 8 words differ, ours 63 words, original 63; only the order of the eight colour stores differs: the original stores word 21 first). Initialises a Lightning actor's data: phase 0, window head 1000 and tail 999, the window speed 1 / (the float at +0x70) or 1000 when that is 0 (compared with the phase just cleared, as the words do), each of the eight colour words clamped to 255 when it is 256 or more, and was_on cleared (verified from the words; roles open). */
#include "lightning.h"

void lightning_init(Actor *actor)
{
    LightningData *d = LIGHTNING(actor);
    float length = *(float *)((char *)d + 0x70);   /* LightningData calls +0x70 unknown_70 (open) */
    int *word = (int *)d;   /* the colour words are words 14 to 21 */

    d->phase = 0;
    d->head = 1000.0f;
    d->tail = 999.0f;
    if (length != d->phase)
        d->window_speed = 1.0f / length;
    else
        d->window_speed = 1000.0f;
    {
        int c = word[14];

        if ((unsigned)c >= 256)
            c = 255;
        word[14] = c;
    }
    {
        int c = word[15];

        if ((unsigned)c >= 256)
            c = 255;
        word[15] = c;
    }
    {
        int c = word[16];

        if ((unsigned)c >= 256)
            c = 255;
        word[16] = c;
    }
    {
        int c = word[17];

        if ((unsigned)c >= 256)
            c = 255;
        word[17] = c;
    }
    {
        int c = word[18];

        if ((unsigned)c >= 256)
            c = 255;
        word[18] = c;
    }
    {
        int c = word[19];

        if ((unsigned)c >= 256)
            c = 255;
        word[19] = c;
    }
    {
        int c = word[20];

        if ((unsigned)c >= 256)
            c = 255;
        word[20] = c;
    }
    {
        int c = word[21];

        if ((unsigned)c >= 256)
            c = 255;
        word[21] = c;
    }
    d->was_on = 0;
}
