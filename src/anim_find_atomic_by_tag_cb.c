/* anim_find_atomic_by_tag_cb 0x19c868: per-atomic callback of the frame search: an atomic (object type 1) whose first material's bytes at +4 match the 3 bytes of `tag` has its flags 1 and 4 cleared, anim_find_done set, and ends the walk (returns 0); otherwise returns the atomic. (The port's note calls the bytes a texture tag; in RpMaterial +4 is the colour: inferred.) */
#include "anim_frames.h"

typedef struct AtomicGeometry { char unknown_00[0x20]; unsigned char ***materials; } AtomicGeometry;   /* +0x20 the material list (inferred) */
typedef struct Atomic {
    unsigned char type;          /* +0x00 RwObject type: 1 = atomic (verified) */
    unsigned char sub_type;      /* +0x01 */
    unsigned char flags;         /* +0x02 render flags (verified use) */
    unsigned char private_flags; /* +0x03 */
    char unknown_04[0x14];
    AtomicGeometry *geometry;    /* +0x18 (verified use) */
} Atomic;

Atomic *anim_find_atomic_by_tag_cb(Atomic *atomic, const unsigned char *tag)
{
    unsigned char *material;

    if (atomic->type != 1 || !atomic->geometry)
        return atomic;
    material = (unsigned char *)*(void **)atomic->geometry->materials;
    if (!material)
        return atomic;
    if (material[4] != tag[0] || material[5] != tag[1] || material[6] != tag[2])
        return atomic;
    atomic->flags &= 0xfa;
    anim_find_done = atomic->type;
    return 0;
}
