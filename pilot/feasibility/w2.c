extern int st, ii;
struct Pad { char pad[0x2c8]; unsigned int pressed; };
extern struct Pad pads;
void intro_skip(void) { struct Pad *p = &pads; if (p->pressed & 0x40) { st = 0; ii = 5; } }
