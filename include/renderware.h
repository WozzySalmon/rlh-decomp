/* renderware.h: what the game keeps about RenderWare objects. */
#ifndef RENDERWARE_H
#define RENDERWARE_H
#include "rlh.h"

/* The offset of the game's name plugin in a RenderWare object (gp-0x68e8,
 * set at startup; verified as an offset by model_name_get and
 * hit_surface_word). */
extern int name_plugin_offset AT(0x410688);

#endif
