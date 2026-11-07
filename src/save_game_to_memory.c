/* save_game_to_memory 0x1ccdc0: builds a save in memory. Mode 0x49 is the
 * automatic checkpoint (marker 0x68, inventory, the persistent data; its
 * size kept in checkpoint_size; returns 1). Any other mode is the card
 * save: a copy of the last checkpoint, then each persistence slot that
 * holds data (index, state, size, bytes), then the terminator 6, handed to
 * the card object to write; returns its result. */
#include "save.h"
#include "card.h"

int save_game_to_memory(int unused, int mode)
{
    char name[0x70];
    int size;
    int index;
    char *buffer, *p;
    CardObject *card;
    int i;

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
    card = card_get();
    return card->vtable->save.fn((char *)card + card->vtable->save.adjust, name, size, buffer, 0);
}
