/* shadow_im2d_vertices_init 0x153438: UNCHECKED (match_check.py: NO MATCH, 6 words differ, ours 29 words, original
 * 29; the loop counter's decrement is scheduled among the six stores where the original has it after them
 * (pointer, do-while and count-down loops are further off); 2026-11-20: was a forced match, its empty asm dropped
 * by the owner's rule of 2026-11-19). The forced match's notes: an empty memory-clobber asm at the loop's end
 * keeps the counter's decrement after the stores (nudge).
 * Builds the shadow pipeline, then fills the five-vertex border template (64 bytes each): colour floats at
 * +0x20..+0x28 = 255.0, +0x2c and +0x00 and +0x04 = 0; then the corner coordinates 63.0 at vertex 1 +0, vertex 2
 * +0 and +4 and vertex 3 +4 (verified from the words; roles inferred). The loop's stores are in the original's order; the tail's statement
 * order is the order that makes this compiler emit the original's store sequence (inferred from the words). */
#include "shadow.h"

typedef struct BorderTemplateVertex {   /* 64 bytes (verified: the loop's stride); only the words the init writes are named */
    float x, y;                  /* +0x00 */
    char unknown_08[0x18];
    float r, g, b;               /* +0x20 */
    int w;                       /* +0x2c */
    char unknown_30[0x10];
} BorderTemplateVertex;

void shadow_im2d_vertices_init(void)
{
    int i;
    BorderTemplateVertex *v;

    shadow_pipeline_create();
    v = (BorderTemplateVertex *)shadow_border_vertices;
    for (i = 0; i < 5; i++) {
        v[i].r = 255.0f;
        v[i].g = 255.0f;
        v[i].b = 255.0f;
        v[i].w = 0;
        *(int *)&v[i].x = 0;
        *(int *)&v[i].y = 0;
    }
    v = (BorderTemplateVertex *)shadow_border_vertices + 1;
    v[0].x = 63.0f;
    v[1].x = 63.0f;
    v[1].y = 63.0f;
    v[2].y = 63.0f;
}
