extern unsigned int pad_pressed[];
extern int screen_timer[];
extern int intro_image[];
void intro_skip(void) {
    if (pad_pressed[0] & 0x40) {
        screen_timer[0] = 0;
        intro_image[0] = 5;
    }
}
void empty_fn(void) {}
