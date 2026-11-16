/* save_restore 0x1ccfe8: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * Loads a saved game back into the level. The buffer is save_buffer's, or with mode bit 0x20 (a card save) the
 * front end's card_load_buffer of 0x1f400 bytes; nothing happens without a RAM checkpoint (checkpoint_size 0). It
 * reads the marker (must be 104), the inventory and the level's persistent data; for a card save it then reads
 * each persistence slot that follows (index below 6, state, size, bytes) up to the terminator. Arguments name and
 * size are unused (the first two words of the original's frame; verified from the words, roles of the others from
 * the callers). */
#include "save.h"
#include "card_menu.h"
#include "inventory.h"

OWN(0x4105b0, int checkpoint_size);

void save_restore(char *name, int size, int mode)
{
    int bytes;
    unsigned int slot;
    char *buffer, *p;

    buffer = save_buffer(&bytes, mode);
    if (buffer) {
        if (mode & 0x20) {
            bytes = 0x1f400;
            buffer = card_load_buffer;
        }
        if (checkpoint_size) {
            p = buffer;
            p += serialize_u32(&slot, p, mode);
            if (slot == 104) {
                p += inventory_load(p, mode);
                p += persist_data_size(p, bytes, mode);
                if (mode & 0x20) {
                    p += serialize_u32(&slot, p, mode);
                    while (slot < 6) {
                        p += serialize_u32(&persist_slots[slot].state, p, mode);
                        p += serialize_u32(&persist_slots[slot].size, p, mode);
                        p += save_bytes(persist_slots[slot].data, persist_slots[slot].size, p, mode);
                        p += serialize_u32(&slot, p, mode);
                    }
                }
            }
        }
    }
}
