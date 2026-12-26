/* scope_centre_lamp 0x170e50: Sets the alpha of the scope HUD's centre ring material (scope_ring_material, once
 * filed): the ring takes the lamp colour when `on` is nonzero, else the opaque colour, with alpha 64 when the offset
 * is above 1, else 64 + 191 times (1 - |offset|) (verified from the words; roles inferred). */
#include "hud.h"
#include "maths.h"
#include "colour.h"

OWN(0x40fdd8, unsigned char scope_opaque_colour[4]);
OWN(0x40fde0, unsigned char scope_lamp_colour[4]);   /* 255, 0, 0, 255 (verified bytes): the ring's colour when the gauge is on target */

void scope_centre_lamp(int on, float offset)
{
    unsigned char *ring = scope_ring_material;
    ColourRgba c;

    if (ring) {
        c = *(ColourRgba *)(on ? scope_lamp_colour : scope_opaque_colour);
        if (1.0f < offset)
            c.a = 64;
        else
            c.a = (int)((1.0f - fabsf(offset)) * 191.0f + 64.0f);
        *(ColourRgba *)(ring + 4) = c;
    }
}
