struct Intro { static int g_state, g_next, g_prev, g_flag, g_timer, g_x48c, g_image; };
extern unsigned int pp;
extern int gA, gB, gC, gD, gE;
extern "C" void intro_skip(void);
extern "C" void movie_play(const char *, int);
extern "C" void cb1(void)
{
    int s = Intro::g_state;
    int f;
    Intro::g_next = 5;
    gA = 0;
    if (s == 5) { Intro::g_prev = s; Intro::g_next = 10; }
    f = gB;
    if (s == 4) { Intro::g_next = 0; Intro::g_prev = 0; f = Intro::g_flag; }
    if (f == 0) return;
    if (s == 1) { Intro::g_state = 2; intro_skip(); return; }
    if (Intro::g_timer < gC * 30) {
        if (Intro::g_timer < gA * 30) return;
        if (!(pp & 0x40)) return;
    }
    gD = s + 1;
    Intro::g_timer = 0;
    switch (gD) {
    case 0: case 1: case 2: break;
    case 3: gE = 2; break;
    case 4: movie_play("fmv/Ch0/dm_intro.pss", 1); gE = 6; break;
    case 5: gE = 6; break;
    case 6: movie_play("fmv/Ch0/ProA1In1.pss", 1); Intro::g_x48c = 0; Intro::g_image = 0; break;
    }
}
