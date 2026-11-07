/* flash_add 0x1bd520: adds or refreshes the flash owned by actor (one of 16 records: position, strength, colour, the notes texture); a new owner takes the slots round-robin. */
#include "burst.h"
#include "screen.h"

/* Stays here: a four-byte copy of the colour (a helper type; the compiler copies it as a word). */
typedef struct Rgba { unsigned char c[4]; } Rgba;

void flash_add(float strength, Actor *actor, RwV3d *at, unsigned char *colour)
{
    int slot;
    FlashRecord *flash;
    unsigned int now;
    int next;

    if (particle_system_ready == 0)
        particle_burst_reset();
    slot = 0;
    if (flash_records[0].owner != actor) {
        slot = 1;
        while (slot < 16) {
            if (flash_records[slot].owner == actor)
                break;
            slot++;
        }
    }
    now = update_counter;
    if (slot == 16) {
        slot = flash_next;
        next = slot + 1;
        flash_records[slot].owner = actor;
        flash_next = next % 16;
    }
    flash = &flash_records[slot];
    if (flash->stamp < now - 1)
        flash->fresh = 5;
    flash->position.x = at->x;
    flash->position.y = at->y;
    flash->position.z = at->z;
    flash->strength = strength;
    *(Rgba *)flash->colour = *(Rgba *)colour;
    flash->unknown_38 = 1.0f;
    flash->stamp = now;
    flash->raster = *notes_texture;
    flash->unknown_2c = 0;
    flash->unknown_30 = 0;
    flash->unknown_34 = 1.0f;
}
