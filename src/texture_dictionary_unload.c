/* texture_dictionary_unload 0x1e0bc0: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * With a level dictionary loaded: in layer 7, frees the bitmap slots, destroys every dictionary
 * (texture_dictionary_destroy) and clears level_texture_dictionary (verified from the words). */
#include "level_data.h"
#include "bitmap.h"
#include "mem.h"

OWN(0x4107b0, void *level_texture_dictionary);   /* the dictionary texture_dictionary_load made, 0 when none (verified) */

void texture_dictionary_unload(void)
{
    if (level_texture_dictionary) {
        mem_layer_push(7, 0);
        bitmap_slots_free_all();
        rw_tex_dictionary_for_all_dictionaries(texture_dictionary_destroy, 0);
        level_texture_dictionary = 0;
        mem_layer_pop(7);
    }
}
