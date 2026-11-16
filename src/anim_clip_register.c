/* anim_clip_register 0x19a9c8: byte for byte the original's (match_check.py: MATCH, 2026-11-14, since word 7 is
 * read before the clip test, into free_entry as well as set).
 * registers a level animation clip record in the clip registry (anim_clip_registry, 512
 * entries of 20 bytes) (verified from the words; roles inferred). Does nothing when the record has no clip (word 2 = 0)
 * or the clip of this model set is already registered (the key is set + clip x 0x10000, set from the record's group,
 * word 7). Otherwise takes the first free entry (no animation), raises clip_table_last to it, and under memory layer
 * 10 loads the animation: from the disc file named by word 0 when there is no chunk, else from the chunk's memory
 * stream (stream type 3, access 1, chunk 27); the entry keeps the record, the chunk length found (+8) and the
 * animation (+0). A found animation gets its key and, unless the set is 648, is replaced by its compressed copy (the
 * original destroyed); the entry's +0xc is the memory layer 10 used. */
#include "anim.h"
#include "file.h"
#include "mem.h"
#include "level_data.h"
#include "renderware.h"

void anim_clip_register(LevelRecord *record, LevelChunk *chunk)
{
    ClipEntry *entry;
    char path[112];
    void *file;
    void *stream;
    void *animation;
    int set;
    int key;
    int free_entry;
    int i;
    unsigned int mem_before;

    int clip = record->word[2];

    /* nudge: the record's word 7 is read before the test of the clip, into free_entry as well as set (free_entry
       is set to -1 below; this only changes how GCC shares registers, which is what the original's code shows) */
    free_entry = (set = record->word[7]);
    if (!clip)
        return;
    set = model_group_anim_set(set);
    key = set + (clip << 16);
    free_entry = -1;
    entry = anim_clip_registry;
    for (i = 0; i < 512; i++) {
        if (entry->key == key)
            return;
        if (free_entry == -1)
            if (entry->animation == 0)
                free_entry = i;
        entry++;
    }
    if (clip_table_last < free_entry)
        clip_table_last = free_entry;
    mem_before = mem_layer_push(10, 0);
    entry = &anim_clip_registry[free_entry];
    entry->record = record;
    if (!chunk) {
        cdrom_path_build((const char *)record->word[0], path);
        file = anim_clip_load_file(path);
        if (file) {
            stream = RwStreamOpen(3, 1, file);
            entry->size = RwStreamFindChunk(stream, 27, 0, 0);
            if (entry->size)
                entry->animation = RtAnimAnimationStreamRead(stream);
            RwStreamClose(stream, file);
            file_free_alloc(file);
        }
    } else {
        stream = RwStreamOpen(3, 1, chunk);
        entry->size = RwStreamFindChunk(stream, 27, 0, 0);
        if (entry->size)
            entry->animation = RtAnimAnimationStreamRead(stream);
        RwStreamClose(stream, chunk);
    }
    animation = entry->animation;
    if (animation) {
        entry->key = key;
        if (set != 648) {
            entry->animation = anim_compress_keys(animation);
            RtAnimAnimationDestroy(animation);
        }
    }
    entry->memory = (void *)(mem_layer_pop(10) - mem_before);
}
