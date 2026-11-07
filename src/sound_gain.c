/* sound_gain 0x15e8f0: the gain in the table for a decibel step (-40 to 6) and a column of ten. */
#include "sound.h"

float sound_gain(int db, int column)
{
    return sound_gain_table[db + 40][column];
}
