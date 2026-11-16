/* wave_draw 0x1864c8: UNCHECKED (match_check.py: NO MATCH, 71 words differ, ours 190 words, original 190; the ring
 * pointer and the wave-system address swap callee-saved registers (s1/s2) because our compile hoists the address
 * add to the top of the loop where the original has it in the call's delay slot, and some float registers and the
 * order of the three scale stores differ).
 * Draws one expanding shockwave ring as a run of copies of the ring-wave model, from w = 1 down to 0 in steps of 1/steps (shrunk by the decay factor each copy): each copy's colour has its alpha lerped between the start and end values and faded by the ring's progress (clamped 0..255, grey 0x808080), its scale lerped between the start and end values, grown with progress and wobbled by the sine table, and its position moved from the ring's position toward the ring's local point (0, -offset, 0) (verified words; roles inferred). */
#include "bolt.h"
#include "maths.h"
#include "model.h"
#include "renderware.h"
#include "joint_pose.h"

typedef struct WaveSystemX { char unknown[0x508]; void *model; } WaveSystemX;
#define wsx (*(WaveSystemX *)&wave_system)
OWN(0x4100d4, float wave_step_decay);

void wave_draw(WaveRing *wave)
{
    WaveParams *ring = (WaveParams *)wave;
    RwV3d origin;
    RwV3d moved;
    RwMatrix m;
    RwV3d scale;
    float step, wobble, alpha_base, w, alpha, s;
    unsigned int colour;

    origin.x = 0.0f;
    origin.y = -ring->offset;
    origin.z = 0.0f;
    RwV3dTransformPoints(&moved, &origin, 1, &ring->matrix);
    wobble = 1.0f + ring->wobble_amp * sin_table[(int)(ring->progress * ring->wobble_rate * 2048.0f / 6.2831855f) & 0x7ff];
    alpha_base = ring->alpha_start * 255.0f * ring->progress;
    step = 1.0f / ring->steps - 0.00001f;
    for (w = 1.0f; w >= 0.0f; w -= step) {
        alpha = (ring->alpha_end * 255.0f - ring->alpha_start * 255.0f) * w + ring->alpha_start * 255.0f - alpha_base;
        if (alpha < 0.0f)
            alpha = 0.0f;
        if (255.0f < alpha)
            alpha = 255.0f;
        step = step * wave_step_decay;
        colour = ((unsigned int)alpha << 24) | 0x808080;
        s = (ring->scale_end - ring->scale_start) * w + ring->scale_start;
        s = (ring->scale_grow * ring->progress * s + s) * wobble;
        scale.z = s;
        scale.x = s;
        scale.y = s;
        m = ring->matrix;
        RwMatrixScale(&m, &scale, 1);
        model_set_colour(wsx.model, colour);
        model_set_alpha(wsx.model, ring->model_alpha);
        m.pos.x = (moved.x - ring->matrix.pos.x) * w + ring->matrix.pos.x;
        m.pos.y = (moved.y - ring->matrix.pos.y) * w + ring->matrix.pos.y;
        m.pos.z = (moved.z - ring->matrix.pos.z) * w + ring->matrix.pos.z;
        model_render(&m, wsx.model, 1);
    }
}
