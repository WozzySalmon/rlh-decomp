/* bfg_ready 0x1070f0: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Whether the BFG may fire in its current mode: mode 0 (beam) when both the charge and the overcharge are 1.0 or
 * more, mode 1 (darts) when the charge is at least 1 / (the int at data +0x2c, the number of darts per full charge;
 * inferred), modes 2 and 3 (shot, missile) when the charge is 0 or less; any other mode 0 (verified: disassembly). */
#include "bfg.h"

int bfg_ready(Actor *actor)
{
    BfgData *d = BFG(actor);

    switch (d->mode) {
    case 0:
        return d->charge >= 1.0f && d->overcharge >= 1.0f;
    case 1:
        return d->charge >= 1.0f / (float)*(int *)((char *)d + 0x2c);
    case 2:
    case 3:
        return d->charge <= 0.0f;
    }
    return 0;
}
