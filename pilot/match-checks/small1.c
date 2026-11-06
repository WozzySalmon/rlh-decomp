extern unsigned char trigger_flags[256];
int trigger_get(unsigned int flag)
{
    if (flag == 0)
        return 1;
    if (flag == 255)
        return 0;
    return trigger_flags[flag];
}
