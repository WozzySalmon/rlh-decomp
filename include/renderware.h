/* renderware.h: what the game keeps about RenderWare objects. */
#ifndef RENDERWARE_H
#define RENDERWARE_H
#include "rlh.h"

/* The offset of the game's name plugin in a RenderWare object (gp-0x68e8,
 * set at startup; verified as an offset by model_name_get and
 * hit_surface_word). */
extern int name_plugin_offset AT(0x410688);

/* The offset of the effects material plugin's 8 bytes in a material (gp-0x6f00,
 * set when fx_material_plugin_register runs; verified as an offset). */
extern int fx_material_plugin_offset AT(0x410070);
/* The plugin's data in a material: a word, then four colour bytes at +4 (inferred). */
typedef struct FxMaterialData {
    int word;                    /* +0x00 cleared by the constructor (verified); the alpha setting (inferred) */
    unsigned char colour[4];     /* +0x04 set to 0x80 each (verified) */
} FxMaterialData;
void *fx_material_plugin_data(void *material);   /* 0x1804d8 */
void *fx_material_plugin_ctor(void *material);   /* 0x180480 */

#endif
