extern int st, ii;
struct Pad { unsigned int pressed; };
#define PAD ((struct Pad *)0x34fec8)
void intro_skip(void) { if (PAD->pressed & 0x40) { st = 0; ii = 5; } }
