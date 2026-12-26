/* anim_key_quat_write 0x1d1fd8: Writes a quaternion into animation key `index` as four 16-bit values scaled by 16384
 * (truncated). */
void anim_key_quat_write(float *in, char *anim, int index)
{
    char *keys;
    float scale;
    int size;

    keys = anim + 0x5c;   /* nudge: the key's address built again for each store */
    ((short *)(keys + index * 0x18))[4] = (int)(in[0] * 16384.0f);
    scale = 16384.0f;
    size = 0x18;
    ((short *)(keys + index * size))[5] = (int)(in[1] * scale);
    ((short *)(keys + index * 0x18))[6] = (int)(in[2] * scale);
    ((short *)(keys + index * 0x18))[7] = (int)(in[3] * 16384.0f);
}
