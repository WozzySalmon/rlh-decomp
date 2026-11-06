extern int st, ii;
struct Pad { char pad[0x2c8]; unsigned int pressed; };
extern struct Pad pads[];
void intro_skip(void) { if (pads[0].pressed & 0x40) { st = 0; ii = 5; } }
