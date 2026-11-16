/* flash_add 0x1bd520: byte for byte the original's (match_check.py: MATCH, 2026-11-12, since the file declares
 * particle_system_ready and flash_next OWN (the original reaches them gp-relative), the owner search is one loop
 * from slot 0 (GCC peels its first test off the top), the notes texture is bitmap_slots[68] (the original builds
 * the array base and loads at 0x110), a position pointer makes the member address, the round-robin stores
 * flash_next before the record's owner, and the six tail stores are in the source order that compiles to theirs).
 * Adds or refreshes the flash owned by actor (one of 16 records: position, strength, colour, the notes texture); a
 * new owner takes the slots round-robin. */
#include "burst.h"
#include "screen.h"
#include "bitmap.h"

OWN(0x4104f4, int particle_system_ready);
OWN(0x4104fc, int flash_next);

/* Stays here: a four-byte copy of the colour (a helper type; the compiler copies it as a word). */
typedef struct Rgba { unsigned char c[4]; } Rgba;

void flash_add(float strength, Actor *actor, RwV3d *at, unsigned char *colour)
{
    int slot;
    FlashRecord *flash;
    unsigned int now;
    int next;
    RwV3d *pos;

    if (particle_system_ready == 0)
        particle_burst_reset();
    slot = 0;
    while (slot < 16) {
        if (flash_records[slot].owner == actor)
            break;
        slot++;
    }
    now = update_counter;
    if (slot == 16) {
        slot = flash_next;
        next = slot + 1;
        flash_next = next % 16;
        flash_records[slot].owner = actor;
    }
    flash = &flash_records[slot];
    if (flash->stamp < now - 1)
        flash->fresh = 5;
    pos = &flash->position;
    pos->x = at->x;
    pos->y = at->y;
    pos->z = at->z;
    flash->strength = strength;
    *(Rgba *)flash->colour = *(Rgba *)colour;
    /* The six stores from here are in the order that comes out as the original's: GCC reorders independent stores. */
    flash->unknown_2c = 0;
    flash->unknown_30 = 0;
    flash->unknown_34 = 1.0f;
    flash->raster = *(void **)bitmap_slots[68];   /* slot 68 is the notes texture: its address is burst.h's notes_texture (verified) */
    flash->stamp = now;
    flash->unknown_38 = 1.0f;
}
