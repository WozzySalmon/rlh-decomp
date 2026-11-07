/* anim_set_root_matrix 0x19d880: copies the given matrix into a scratch frame matrix and applies it (replacing, combine 0) to the model's root frame (the clump's frame). */
#include "anim.h"

void frame_set_matrix(RwMatrix *source, void *frame_matrix);                  /* 0x1cfc18 */
void RwFrameTransform(void *frame, RwMatrix *matrix, int combine);             /* 0x2431f0 */

void anim_set_root_matrix(AnimState *anim, RwMatrix *m)
{
    RwMatrix local;

    frame_set_matrix(m, &local);
    RwFrameTransform(*(void **)((char *)anim->clump + 4), &local, 0);
}
