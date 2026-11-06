extern int screen_timer[], intro_image[];
void intro_skip(void) { if (*(volatile unsigned int*)0x34fec8 & 0x40) { screen_timer[0] = 0; intro_image[0] = 5; } }
