/* anim_set_root_matrix 0x19d880: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * Copies the given matrix into a scratch frame matrix and applies it (replacing, combine 0) to the model's root
 * frame (the clump's frame). */
#include "renderware.h"
#include "anim.h"
#include "light.h"


void anim_set_root_matrix(AnimState *anim, RwMatrix *m)
{
    RwMatrix local;

    frame_set_matrix(m, &local);
    RwFrameTransform(*(void **)((char *)anim->clump + 4), &local, 0);
}
