class CPad { public: char pad[0x100]; unsigned int pressed; };
extern CPad g_pads[2];
extern int screen_timer[], intro_image[];
void intro_skip(void) { if (g_pads[1].pressed & 0x40) { screen_timer[0] = 0; intro_image[0] = 5; } }
