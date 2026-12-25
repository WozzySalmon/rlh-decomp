/* matrix_multiply 0x1b8238: byte for byte the original's (match_check.py: MATCH, 2026-12-23, since each helper call
 * sits in a block of its own, so the calls share their stack temporaries, and the helpers read all three parts
 * first).
 * Out = b x a for affine 4x4 rows (verified): each row of out is a row of b turned by a (x times a's right row plus
 * y times its up row plus z times its at row), plus a's position for the position row; the w column is set to 0, 0,
 * 0, 1.0. When out is a or b, the original builds the result in a temporary matrix first and copies it (verified:
 * its second path). */
#include "maths.h"

void matrix_multiply(RwMatrix *out, RwMatrix *a, RwMatrix *b)
{
    if (out != a && out != b) {
        { rotate_vec3(&out->right, &b->right, a); }
        { rotate_vec3(&out->up, &b->up, a); }
        { rotate_vec3(&out->at, &b->at, a); }
        { transform_vec3(&out->pos, &b->pos, a); }
    } else {
        RwMatrix tmp;

        { rotate_vec3(&tmp.right, &b->right, a); }
        { rotate_vec3(&tmp.up, &b->up, a); }
        { rotate_vec3(&tmp.at, &b->at, a); }
        { transform_vec3(&tmp.pos, &b->pos, a); }
        copy_vec3(&out->right, &tmp.right);
        copy_vec3(&out->up, &tmp.up);
        copy_vec3(&out->at, &tmp.at);
        copy_vec3(&out->pos, &tmp.pos);
    }
    out->flags = 0;
    out->pad1 = 0;
    out->pad2 = 0;
    *(float *)&out->pad3 = 1.0f;
}
