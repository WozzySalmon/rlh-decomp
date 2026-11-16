/* boss58_phase_value 0x109ae0: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * A 0 to 1 blend value for boss 0x58's hide phase from its two timers (boss58_point_y, then boss58_point_x; the
 * port's note, inferred): 0 while the y timer is under 2.0; (y - 2)^2 while it is under 3.0; then x^2 while x is
 * under 1.0, else 1.0 (verified: the branches and arithmetic; roles of the globals open). */
#include "creature_update.h"

OWN(0x40f594, float boss58_point_y);

float boss58_phase_value(void)
{
    float y = boss58_point_y;
    float v;

    if (y < 2.0f)
        return 0.0f;
    if (y < 3.0f) {
        v = y - 2.0f;
        return v * v;
    }
    v = boss58_point_x;
    if (v < 1.0f)
        return v * v;
    return 1.0f;
}
