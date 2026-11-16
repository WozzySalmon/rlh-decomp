/* anim_find_atomic_by_tag_cb 0x19c868: byte for byte the original's (match_check.py: MATCH, 2026-11-12, since one
 * return atomic at the end with the tests in one && chain, the type kept in a local that anim_find_done reuses,
 * and the tag bytes read through a material+4 base).
 * Per-atomic callback of the frame search: an atomic (object type 1) whose first material's bytes at +4 match the
 * 3 bytes of `tag` has its flags 1 and 4 cleared, anim_find_done set, and ends the walk (returns 0); otherwise
 * returns the atomic. (The port's note calls the bytes a texture tag; in RpMaterial +4 is the colour: inferred.)
 */
#include "anim_frames.h"
#include "renderware.h"

RpAtomic *anim_find_atomic_by_tag_cb(RpAtomic *atomic, const unsigned char *tag)
{
    unsigned char *bytes;
    unsigned char *material;
    int type;

    if ((type = atomic->type) == 1 && atomic->geometry != 0) {
        bytes = (unsigned char *)*(void **)atomic->geometry->materials;
        if (bytes != 0) {
            material = (unsigned char *)&((RpMaterial *)bytes)->color;
            if (material[0] == tag[0] && material[1] == tag[1] && material[2] == tag[2]) {
                atomic->flags &= 0xfa;
                anim_find_done = type;
                return 0;
            }
        }
    }
    return atomic;
}
