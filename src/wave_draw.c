/* wave_draw 0x1864c8: byte for byte the original's (match_check.py: MATCH, 2026-11-17, since the scale product and
 * the matrix position loads were named, the step decay multiply moved before the clamps while a nudge keeps the
 * wave-system address add in the __fixunssfsi call delay slot, and the scale stores were written z, y, x).
 * Draws one expanding shockwave ring as a run of copies of the ring-wave model, from w = 1 down to 0 in steps of 1/steps (shrunk by the decay factor each copy): each copy's colour has its alpha lerped between the start and end values and faded by the ring's progress (clamped 0..255, grey 0x808080), its scale lerped between the start and end values, grown with progress and wobbled by the sine table, and its position moved from the ring's position toward the ring's local point (0, -offset, 0) (verified words; roles inferred). */
#include "bolt.h"
#include "maths.h"
#include "model.h"
#include "renderware.h"
#include "joint_pose.h"

typedef struct WaveSystemX { char unknown[0x508]; void *model; } WaveSystemX;
#define wsx (*(WaveSystemX *)&wave_system)
OWN(0x4100d4, float wave_step_decay);

void wave_draw(WaveRing *wave_)
{
    register WaveRing *wave asm("$18") = wave_;   /* nudge: the original keeps the ring in $s2 and the wave
                                                     system's address in $s1; without the pin the two swap */
    WaveParams *ring = (WaveParams *)wave;
    RwV3d origin;
    RwV3d moved;
    RwMatrix m;
    RwV3d scale;
    float step, wobble, alpha_base, w, alpha, s, px, py, pz, g;
    unsigned int colour;

    origin.x = 0.0f;
    origin.y = -ring->offset;
    origin.z = 0.0f;
    RwV3dTransformPoints(&moved, &origin, 1, &ring->matrix);
    alpha_base = ring->alpha_start * 255.0f * ring->progress;
    wobble = 1.0f + ring->wobble_amp * sin_table[(int)(ring->progress * ring->wobble_rate * 2048.0f / 6.2831855f) & 0x7ff];
    step = 1.0f / ring->steps - 0.00001f;
    for (w = 1.0f; w >= 0.0f; w -= step) {
        alpha = (ring->alpha_end * 255.0f - ring->alpha_start * 255.0f) * w + ring->alpha_start * 255.0f - alpha_base;
        step = step * wave_step_decay;
        if (alpha < 0.0f)
            alpha = 0.0f;
        if (255.0f < alpha)
            alpha = 255.0f;
        asm volatile("" ::: "$17");   /* nudge: keep the wave-system address add in the __fixunssfsi call delay slot */
        colour = ((unsigned int)alpha << 24) | 0x808080;
        s = (ring->scale_end - ring->scale_start) * w + ring->scale_start;
        g = ring->scale_grow * ring->progress * s + s;
        scale.z = g * wobble;
        scale.y = g * wobble;
        scale.x = g * wobble;
        m = ring->matrix;
        RwMatrixScale(&m, &scale, 1);
        model_set_colour(wsx.model, colour);
        model_set_alpha(wsx.model, ring->model_alpha);
        px = ring->matrix.pos.x;
        py = ring->matrix.pos.y;
        pz = ring->matrix.pos.z;
        m.pos.x = (moved.x - px) * w + px;
        m.pos.y = (moved.y - py) * w + py;
        m.pos.z = (moved.z - pz) * w + pz;
        model_render(&m, wsx.model, 1);
    }
}
