/* iris_door_blade_dirs 0x1b4a38: byte for byte the original's (match_check.py: MATCH, 2026-11-08). */
/* iris_door_blade_dirs 0x1b4a38: fills a deform record's 30 blade directions around a circle: point i is at the angle
 * i * 2 pi / 30 (in double arithmetic, as the soft-float calls show), looked up in the 2048-step tables: x = 0,
 * y = the sine times the record's ellipse ratio, z = cos (inferred: function-notes; the arithmetic and offsets verified
 * from the words). */
#include "iris_door.h"
#include "maths.h"

void iris_door_blade_dirs(IrisDoorDeform *deform)
{
    int i;
    float angle;
    int step;
    char *q;

    for (i = 0, q = (char *)deform; i < IRIS_RING_POINTS; i++) {
        angle = (double)i * 2 * 3.1415927f / 30.0;
        step = (int)(angle * 2048.0f / 6.2831855f) & TURN_MASK;
        *(float *)(q + 0x20) = 0;
        *(float *)(q + 0x24) = sin_table[step] * deform->ellipse_ratio;
        *(float *)(q + 0x28) = cos_table[step];
        q += 16;
    }
}
