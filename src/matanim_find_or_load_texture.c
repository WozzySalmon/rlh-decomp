/* matanim_find_or_load_texture 0x14fff0: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * looks the texture up by name in the current texture dictionary; if absent reads it from "Textures/" and adds it
 * to the dictionary; returns the texture's first word (its raster), 0 when the read fails (verified from the
 * words; the export's note mentions an error message, the words have none). */
#include "matanim.h"

void *matanim_find_or_load_texture(char *name)
{
    void **texture = RwTexDictionaryFindNamedTexture(RwTexDictionaryGetCurrent(), name);

    if (texture == 0) {
        RwImageSetPath("Textures/");
        texture = RwTextureRead(name, 0);
        if (texture == 0)
            return 0;
        RwTexDictionaryAddTexture(RwTexDictionaryGetCurrent(), texture);
    }
    return *texture;
}
