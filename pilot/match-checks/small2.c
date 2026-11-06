extern int level_requested;
static int level_request_pending;
void screen_fade(float seconds);
void level_request(unsigned int level)
{
    if (level <= 100) {
        level_requested = level;
        level_request_pending = 1;
        screen_fade(0.5f);
    }
}
