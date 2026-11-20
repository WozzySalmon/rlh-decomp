/* save_game_to_memory 0x1ccdc0: UNCHECKED (match_check.py: NO MATCH, 4 words differ, ours 137 words, original 137;
 * in the card's virtual call the table pointer and the function's address swap registers (ours v0 and v1, the
 * original v1 and v0), as in level_choice; 2026-11-20: was a forced match, its register pin dropped by the owner's
 * rule of 2026-11-19). The forced match's notes: checkpoint_size is the file's own gp-relative data (OWN), the
 * loop index is unsigned (sltiu), and card_get's body is written out with its vtable pinned to $3, which gives the
 * init call the original's v1/v0.
 * Builds a save in memory. Mode 0x49 is the
 * automatic checkpoint (marker 0x68, inventory, the persistent data; its
 * size kept in checkpoint_size; returns 1). Any other mode is the card
 * save: a copy of the last checkpoint, then each persistence slot that
 * holds data (index, state, size, bytes), then the terminator 6, handed to
 * the card object to write; returns its result. */
#include "save.h"
#include "card.h"

OWN(0x4105b0, int checkpoint_size);   /* save.h names it */

int save_game_to_memory(int unused, int mode)
{
    char name[0x70];
    int size;
    unsigned int index;
    char *buffer, *p;
    CardObject *card;

    buffer = save_named_buffer(unused, name, &size, mode);
    if (mode == 0x49) {
        index = 0x68;
        p = buffer;
        p += serialize_u32(&index, p, 0x49);
        p += inventory_serialize(p, 0x49);
        p += persist_data_size(p, size, 0x49);
        checkpoint_size = p - buffer;
        return 1;
    }
    memcpy(buffer, checkpoint_image, checkpoint_size);
    p = buffer + checkpoint_size;
    for (index = 0; index < 6; index++) {
        if (persist_slots[index].size) {
            p += serialize_u32(&index, p, mode);
            p += serialize_u32(&persist_slots[index].state, p, mode);
            p += serialize_u32(&persist_slots[index].size, p, mode);
            p += save_bytes(persist_slots[index].data, persist_slots[index].size, p, mode);
        }
    }
    index = 6;
    p += serialize_u32(&index, p, mode);
    size = p - buffer;
    if (!card_object) {
        CardVtable *vt;
        card_object = card_create();
        vt = card_object->vtable;
        vt->init.fn((char *)card_object + vt->init.adjust);
    }
    card = card_object;
    return card->vtable->save.fn((char *)card + card->vtable->save.adjust, name, size, buffer, 0);
}
