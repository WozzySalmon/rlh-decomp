/* movie_subtitle_printf 0x162480: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Formats the message into a 2 KB buffer with vsprintf (the argument slots t1-t3 are saved for it, as debug_printf
 * does) and draws it (verified: disassembly; roles inferred). A text shorter than 50 characters is drawn as one line
 * at (x, y). A longer one is split in two: the last space at or before the 50th character (searched backwards from
 * 50) ends the first part, which is drawn on a copy one point size above y (the font's +0x18 field), and the rest,
 * from that space on, is drawn at y. Each draw uses the screen size, colour, font and scales set by the other
 * movie_subtitle_ functions, and takes the previous draw's result as its packet. Returns the last draw's result. */
#include "movie_subtitle.h"
#include "system.h"

OWN(0x40fb54, float movie_subtitle_scale_x);
OWN(0x40fb58, float movie_subtitle_scale_y);

int movie_subtitle_printf(int state, int x, int y, int flags, const char *format, ...)
{
    char text[2048];
    char first[2048];
    int out_a;
    int out_b;
    int split = 50;
    char *args = (char *)__builtin_next_arg(format) - 24;
    signed char c = flags;
    int packet = state;

    vsprintf(text, format, args);
    if (strlen(text) < 50)
        return movie_subtitle_draw_text_line(packet, x, y, movie_subtitle_screen_width, movie_subtitle_screen_height,
                                             movie_subtitle_colour, c, movie_subtitle_font, movie_subtitle_scale_x,
                                             movie_subtitle_scale_y, text, &out_a, &out_b, 1);
    strcpy(first, text);
    if (first[split] != ' ') {
        do {
            split--;
        } while (first[split] != ' ');
    }
    first[split] = 0;
    packet = movie_subtitle_draw_text_line(packet, x, y - movie_subtitle_fonts[movie_subtitle_font].point_size,
                                           movie_subtitle_screen_width, movie_subtitle_screen_height,
                                           movie_subtitle_colour, c, movie_subtitle_font, movie_subtitle_scale_x,
                                           movie_subtitle_scale_y, first, &out_a, &out_b, 1);
    return movie_subtitle_draw_text_line(packet, x, y, movie_subtitle_screen_width, movie_subtitle_screen_height,
                                         movie_subtitle_colour, c, movie_subtitle_font, movie_subtitle_scale_x,
                                         movie_subtitle_scale_y, text + split, &out_a, &out_b, 1);
}
