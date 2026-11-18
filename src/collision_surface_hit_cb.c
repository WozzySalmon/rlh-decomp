/* collision_surface_hit_cb 0x1a7c40: byte for byte the original's (match_check.py: MATCH, 2026-11-13, since the
 * vector is also stored to a dead local after t (the 96-byte frame), with an empty asm memory barrier before the t
 * store).
 * World line-intersect callback: for a hit nearer than the record's t (+0x20) it stores the triangle's surface
 * word (+0x28) and, unless that surface's type is 3, the triangle's first vector (+0x00), the hit flag (+0x24) and
 * the new t; returns the triangle (verified). The surface word is the sector's surface table entry the triangle's
 * surface_index (+0x18) picks, plus the sector's surface base. */
#include "collision.h"

void *collision_surface_hit_cb(void *intersection, void *sector, void *triangle, float distance, void *data)
{
    LineHit *hit = data;
    char *tri = triangle;
    RwV3d dead;   /* the original stores the vector here too and never reads it (its frame is 96 bytes) */

    if (distance < hit->t) {
        WorldSector *sec = sector;
        unsigned short (*base)[4] = sec->surfaces;
        unsigned int index = base[((WorldTriangle *)tri)->surface_index][0] + sec->surface_base;
        int word = ((int *)*(int **)((char *)rw_world_find_owner_of_sector(sector) + 16))[index];

        hit->surface = word;
        if (hit_surface_word((int *)word) != 3) {
            float x = ((float *)tri)[0];
            float y = ((float *)tri)[1];
            float z = ((float *)tri)[2];

            hit->hit = 1;
            hit->tri_vec.x = x;
            hit->tri_vec.y = y;
            hit->tri_vec.z = z;
            asm volatile("" ::: "memory");   /* nudge: keeps the scheduler from moving the t store above the flag store */
            hit->t = distance;
            dead.x = x;
            dead.y = y;
            dead.z = z;
        }
    }
    return triangle;
}
