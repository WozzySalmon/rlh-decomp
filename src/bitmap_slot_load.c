/* bitmap_slot_load 0x1e0840: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * When slot `slot` of bitmap_slots is empty: in memory layer `flags` (the sixth argument is the layer:
 * bitmap_slot_load_default passes 7), with the image path "Textures/", reads the texture `name` (extension cut off
 * at its last dot) with the optional mask texture (the third argument, a char *: strrchr and strcpy take it as a
 * string; the header declares it int) through RwTextureRead into the slot, and logs "Can't load texture" when that
 * fails (verified from the words; roles inferred). The chunk and extra arguments are not used. */
#include "level_data.h"
#include "bitmap.h"
#include "matanim.h"
#include "system.h"

void bitmap_slot_load(char *name, LevelChunk *chunk, int a2, LevelChunk *extra, int slot, int flags)
{
    char texture_name[256];
    char mask_name[256];
    char *mask = (char *)a2;
    int mask_length;
    int length;

    if (!bitmap_slots[slot]) {
        mem_layer_push(flags, 0);
        RwImageSetPath("Textures/");
        if (strrchr(name, '.')) {
            length = strrchr(name, '.') - name;
            strncpy(texture_name, name, length);
            texture_name[length] = 0;
        } else
            strcpy(texture_name, name);
        if (mask) {
            if (strrchr(mask, '.')) {
                mask_length = strrchr(mask, '.') - mask;
                strncpy(mask_name, mask, mask_length);
                mask_name[mask_length] = 0;
            } else
                strcpy(mask_name, mask);
        }
        bitmap_slots[slot] = RwTextureRead(texture_name, mask ? mask_name : 0);
        if (!bitmap_slots[slot])
            debug_printf("Can't load texture: %s\n", name);
        mem_layer_pop(flags);
    }
}
