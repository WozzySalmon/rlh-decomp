typedef struct Actor { int pad0[2]; unsigned int flags8; char pad[208 - 12]; void *anim; } Actor;
void anim_set_clip(void *anim, int clip, int mode);
void actor_start_clip(Actor *a, int clip, int mode)
{
    int m = mode | 0x80;
    if ((unsigned int)(clip - 272) > 28)
        m = mode;
    anim_set_clip(a->anim, clip, m);
    if ((m & 2) && !(m & 0x80))
        a->flags8 |= 0x400000;
}
