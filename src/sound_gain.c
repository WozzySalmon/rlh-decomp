/* sound_gain 0x15e8f0: byte for byte the original's (match_check.py: MATCH, 2026-11-15, since the table is indexed
 * flat, (row * 10 + column), with the decibel step's +40 kept in its own local).
 * The gain in the table for a decibel step (-40 to 6) and a column of ten. */
#include "sound.h"

float sound_gain(int db, int column)
{
    int row = db + 40;   /* the table's rows are ten floats: indexed flat, as the original's multiply by 10 shows */

    return ((float *)sound_gain_table)[row * 10 + column];
}
