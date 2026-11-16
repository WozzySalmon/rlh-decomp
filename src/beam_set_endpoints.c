/* beam_set_endpoints 0x1c5978: byte for byte the original's (match_check.py: MATCH, 2026-11-12, since the beam's
 * address is bound in the condition's second operand, the start and end vectors are copied float by float, end
 * goes through its own pointer, and the colour is a 16-byte memcpy).
 * Moves a live beam (handle 0 to 32) to new start and end points and, when `refresh` is set, restores its life and
 * colour; returns 1, or 0 for a bad or dead beam. */
#include "fx.h"

int beam_set_endpoints(int handle, RwV3d *start, RwV3d *end, int refresh)
{
    Beam *beam;
    RwV3d *dst;

    /* Handle 32 is one past the ring, as the original allows (verified: sltiu 33). The beam's address is
     * bound inside the condition so the original's order holds: the range test, then the address, then the
     * life test (verified from the words: sltiu, beq, lui/mult/addiu/addu, lw 96, bgtzl). */
    if ((unsigned int)handle >= 33 || (beam = &beams[handle])->life <= 0)
        return 0;
    /* The three floats one at a time (lwc1/swc1), as the original copies them: a struct assignment would
     * be a 12-byte ldl/ldr block copy. */
    beam->start.x = start->x;
    beam->start.y = start->y;
    beam->start.z = start->z;
    /* Through its own pointer, as the original builds it: (base + 32) + the record's index (addiu t2,32;
     * addu t1) rather than as a displacement off the record's address. */
    dst = &beams[handle].end;
    dst->x = end->x;
    dst->y = end->y;
    dst->z = end->z;
    if (refresh) {
        /* These are the address forms the original has: life off the record's address, the colour as two
         * built addresses, and the 16-byte copy as two 8-byte words (ldl/ldr, sdl/sdr). */
        beam->life = beam->life_total;
        memcpy(beams[handle].colour, beams[handle].colour_start, 16);
    }
    return 1;
}
