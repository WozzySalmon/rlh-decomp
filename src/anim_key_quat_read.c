/* anim_key_quat_read 0x1d1f58: reads animation key `index`'s rotation quaternion (four 16-bit values from +8 of the 0x18-byte key at +0x5c) as floats scaled by 1/16384. */
void anim_key_quat_read(float *out, char *anim, int index)
{
    short *q = (short *)(anim + 0x5c + index * 0x18);

    out[0] = q[4] * (1.0f / 16384.0f);
    out[1] = q[5] * (1.0f / 16384.0f);
    out[2] = q[6] * (1.0f / 16384.0f);
    out[3] = q[7] * (1.0f / 16384.0f);
}
