/* texture_dictionary_load 0x1e0a88: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ; it returns
 * whether a dictionary is loaded).
 * Opens the stream (a memory stream over chunk when it has a size, else the file name from the disc), in layer 7
 * frees the bitmap slots, reads the dictionary chunk (type 22) and makes the dictionary current and kept in
 * level_texture_dictionary (verified from the words; roles inferred). The 7 words from +0xd8 are
 * texture_reference_clamp (unnamed, merged into this range). */
#include "level_data.h"
#include "bitmap.h"
#include "mem.h"
#include "engine_init.h"
#include "renderware.h"

OWN(0x4107b0, void *level_texture_dictionary);   /* the loaded dictionary, 0 when none (verified) */

int texture_dictionary_load(const char *name, LevelChunk *chunk)
{
    void *stream;
    void *dictionary;

    if (chunk && chunk->size)
        stream = RwStreamOpen(3, 1, chunk);
    else {
        stream = stream_open_cdrom_path((char *)name, 1);
        chunk = 0;
    }
    if (stream) {
        mem_layer_push(7, 0);
        bitmap_slots_free_all();
        dictionary = 0;
        if (RwStreamFindChunk(stream, 22, 0, 0))
            dictionary = RwTexDictionaryStreamRead(stream);
        RwStreamClose(stream, chunk);
        if (dictionary) {
            RwTexDictionarySetCurrent(dictionary);
            level_texture_dictionary = dictionary;
        }
        mem_layer_pop(7);
    }
    return level_texture_dictionary != 0;
}

/* texture_reference_clamp 0x1e0b60 (no export entry: in texture_dictionary_load's range): a texture's
 * reference count (+0x50) of 2 or more goes back to 1; returns the texture, so the walk goes on (verified from
 * the words). */
void *texture_reference_clamp(void *texture)
{
    if (*(int *)((char *)texture + 0x50) >= 2)
        *(int *)((char *)texture + 0x50) = 1;
    return texture;
}
