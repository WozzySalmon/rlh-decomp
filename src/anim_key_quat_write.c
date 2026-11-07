/* anim_key_quat_write 0x1d1fd8: writes a quaternion into animation key `index` as four 16-bit values scaled by 16384 (truncated). */
void anim_key_quat_write(float *in, char *anim, int index)
{
    short *q = (short *)(anim + 0x5c + index * 0x18);

    q[4] = (int)(in[0] * 16384.0f);
    q[5] = (int)(in[1] * 16384.0f);
    q[6] = (int)(in[2] * 16384.0f);
    q[7] = (int)(in[3] * 16384.0f);
}
