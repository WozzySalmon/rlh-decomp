/* anim_key_quat_read 0x1d1f58: byte for byte the original's (match_check.py: MATCH, 2026-11-13, since the change
 * decomp-permuter found (2026-11-13; research/permuter/tries/anim_key_quat_read.c)).
 * Reads animation key `index`'s rotation quaternion (four 16-bit values from +8 of the 0x18-byte key at +0x5c) as
 * floats scaled by 1/16384. */
void anim_key_quat_read(float *out, char *anim, int index)
{
    char *keys;
    short *q;

    keys = anim + 0x5c;   /* nudge: the key's address built again for each read, as in the original */
    out[0] = ((short *)(keys + index * 0x18))[4] * (1.0f / 16384.0f);
    out[1] = ((short *)(keys + index * 0x18))[5] * (1.0f / 16384.0f);
    out[2] = ((short *)(keys + index * 0x18))[6] * (1.0f / 16384.0f);
    out[3] = ((short *)(keys + index * 0x18))[7] * (1.0f / 16384.0f);
}
