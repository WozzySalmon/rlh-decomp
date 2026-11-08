/* sound_voice_get_channel 0x15ba70: matching trial (MATCH, 2026-11-08). Looks up a byte in a 49-entry table (0x2ddad8): -2 if index out of range, -1 if the entry is 0xff, else the entry. */
extern unsigned char sound_channel_table[49];   /* 0x2ddad8 */

int sound_voice_get_channel(unsigned int index)
{
    int v;
    if (index > 48)
        return -2;
    v = sound_channel_table[index];
    if (v == 0xff)
        return -1;
    return v;
}
