/* texture_dictionary_destroy 0x1e0b80: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * Runs texture_reference_clamp over the dictionary's textures, destroys the dictionary and returns it (verified
 * from the words; the role of the clamp is inferred). */
#include "level_data.h"

void *texture_dictionary_destroy(void *dictionary)
{
    RwTexDictionaryForAllTextures(dictionary, (void *(*)(void *, void *))texture_reference_clamp, 0);
    RwTexDictionaryDestroy(dictionary);
    return dictionary;
}
