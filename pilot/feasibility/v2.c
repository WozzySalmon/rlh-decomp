struct Pad { int pad[100]; unsigned int pressed; };
extern struct Pad g_pad;
extern int screen_timer[], intro_image[];
void intro_skip(void) { if (g_pad.pressed & 0x40) { screen_timer[0] = 0; intro_image[0] = 5; } }
