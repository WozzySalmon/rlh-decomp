/* screen_sprite.h: the screen-space sprite quad (0x1d0f18, 0x1d1148). Labels: verified, inferred, open. */
#ifndef SCREEN_SPRITE_H
#define SCREEN_SPRITE_H
#include "rlh.h"
#include "shadow.h"

/* The four vertices screen_sprite_set fills (0x40 bytes each, the immediate-mode vertex of shadow.h): the corners
 * in the order (x0, y1), (x1, y1), (x1, y0), (x0, y0) (verified). */
extern ShadowQuadVertex screen_sprite_vertices[4] AT(0x3bbc30);
#endif
