typedef struct Actor { int pad0[2]; unsigned int flags8; char pad[208 - 12]; void *anim; } Actor;
void anim_set_clip(void *anim, int clip, int mode);
void actor_start_clip(Actor *a, int clip, int mode)
{
    int m = mode;
    if (clip >= 272 && clip <= 300)
        m |= 0x80;
    anim_set_clip(a->anim, clip, m);
    if (m & 2) {
        if (m & 0x80)
            return;
        a->flags8 |= 0x400000;
    }
}
