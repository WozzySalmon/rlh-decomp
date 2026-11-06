extern int st, ii;
extern unsigned int pressed[];
void intro_skip(void) { if (pressed[0] & 0x40) { st = 0; ii = 5; } }
