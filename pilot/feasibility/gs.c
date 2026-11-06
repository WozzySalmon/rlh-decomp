extern int g_state[], g_next[], g_prev[], g_flag[], g_timer[], g_x48c[], g_image[];
extern unsigned int pp[];
extern int gA, gB, gC, gD, gE;
void intro_skip(void);
void movie_play(const char *, int);
void cb1(void)
{
    int s = g_state[0];
    int f;
    g_next[0] = 5;
    gA = 0;
    if (s == 5) { g_prev[0] = s; g_next[0] = 10; }
    f = gB;
    if (s == 4) { g_next[0] = 0; g_prev[0] = 0; f = g_flag[0]; }
    if (f == 0) return;
    if (s == 1) { g_state[0] = 2; intro_skip(); return; }
    if (g_timer[0] < gC * 30) {
        if (g_timer[0] < gA * 30) return;
        if (!(pp[0] & 0x40)) return;
    }
    gD = s + 1;
    g_timer[0] = 0;
    switch (gD) {
    case 0: case 1: case 2: break;
    case 3: gE = 2; break;
    case 4: movie_play("fmv/Ch0/dm_intro.pss", 1); gE = 6; break;
    case 5: gE = 6; break;
    case 6: movie_play("fmv/Ch0/ProA1In1.pss", 1); g_x48c[0] = 0; g_image[0] = 0; break;
    }
}
