struct Creature { char pad[0x270]; unsigned int state; };
int creature_is_down(struct Creature *c)
{
    int r = 0;
    unsigned int s = c->state;
    if (s == 0x8000008 || s == 0x8000027 || s == 0x1800000b) r = 1;
    return r;
}
