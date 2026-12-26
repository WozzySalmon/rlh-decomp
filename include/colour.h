/* colour.h: a colour's four bytes, as the game passes and copies them. */
#ifndef COLOUR_H
#define COLOUR_H

/* As an array: byte-aligned, so a copy is lwl/lwr and swl/swr, as the original's are (verified). */
typedef struct Colour4 { unsigned char c[4]; } Colour4;

/* The same by name (the text drawing's and the scope's). */
typedef struct ColourRgba { unsigned char r, g, b, a; } ColourRgba;

#endif
