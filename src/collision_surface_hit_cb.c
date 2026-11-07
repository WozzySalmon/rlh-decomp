/* collision_surface_hit_cb 0x1a7c40: world line-intersect callback: for a hit nearer than the record's t (+0x20) it stores the triangle's surface word (+0x28) and, unless that surface's type is 3, the triangle's first vector (+0x00), the hit flag (+0x24) and the new t; returns the triangle (verified). */
#include "collision.h"

void *collision_surface_hit_cb(void *intersection, void *sector, void *triangle, float distance, void *data)
{
    LineHit *hit = data;
    char *tri = triangle;

    if (distance < hit->t) {
        char *base = *(char **)((char *)sector + 4);
        unsigned int index = *(unsigned short *)(base + *(int *)(tri + 24) * 8) + *(unsigned short *)((char *)sector + 140);
        int word = ((int *)*(int **)((char *)rw_world_find_owner_of_sector(sector) + 16))[index];

        hit->surface = word;
        if (hit_surface_word((int *)word) != 3) {
            hit->hit = 1;
            hit->tri_vec.x = ((float *)tri)[0];
            hit->tri_vec.y = ((float *)tri)[1];
            hit->tri_vec.z = ((float *)tri)[2];
            hit->t = distance;
        }
    }
    return triangle;
}
