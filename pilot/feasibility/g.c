struct P{int a[4]; unsigned int pr;}; extern struct P pps[2];
extern int st[]; extern int ii[];
void intro_skip(void) { if (pps[1].pr & 0x40) { st[0] = 0; ii[0] = 5; } }
