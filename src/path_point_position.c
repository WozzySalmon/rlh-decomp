/* path_point_position 0x192970: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * The matrix of an attached actor in the
 * world: its own when it follows directly (mode 4), else the worked-out
 * one (the caller's `attach` is the attachment record). */
#include "attach.h"

RwMatrix *path_point_position(void *record)
{
    Attach *attach = record;

    if (attach->flags & ATTACH_FOLLOW)
        return (RwMatrix *)&attach->child->right;
    attach_world_matrix(attach);
    return &attach->world;
}
