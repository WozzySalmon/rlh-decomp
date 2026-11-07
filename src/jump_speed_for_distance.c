/* jump_speed_for_distance 0x1168e8: a jump speed from height y0 to y1
 * (gravity g = 9.8066) with a second term `speed`: 0 when y0 is below y1;
 * with speed under 1e-6 (as a double), sqrt(2 (y0 - y1) * 0.5 * g);
 * otherwise (sqrt(speed^2 + 4 (y0 - y1) g) - speed) * 0.5 * g. Roots on
 * VU0 (operations verified; the meaning is inferred). */
#include "maths.h"
#include "system.h"
#include "creature.h"

float jump_speed_for_distance(float y0, float y1, float speed)
{
    const float g = 9.8066f;
    float dy, root;

    if (y0 < y1)
        return 0.0f;
    if (dpcmp(fptodp(speed), 1e-6) < 0) {
        dy = y0 - y1;
        dy = dy + dy;
        return vu0_sqrt(dy * 0.5f * g);
    }
    dy = y0 - y1;
    dy = dy + dy;
    dy = dy + dy;
    root = vu0_sqrt(speed * speed + dy * g);
    return (-speed + root) * 0.5f * g;
}
