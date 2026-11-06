extern int st, ii;
struct Pad { unsigned int pressed; unsigned int held; };
extern struct Pad pads[2];
static inline unsigned int pad_pressed(int n) { return pads[n].pressed; }
void intro_skip(void) { if (pad_pressed(0) & 0x40) { st = 0; ii = 5; } }
