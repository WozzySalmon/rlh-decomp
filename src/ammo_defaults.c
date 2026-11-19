/* ammo_defaults 0x14a558: byte for byte the original's (match_check.py: MATCH, 2026-11-18, since the per-type
 * routines the switch tail-calls are written in src/weapon_message.c and named at their addresses in include/ammo.h,
 * and the cases are in the original's layout order; run r1129).
 * Fills a projectile record with the defaults of its type (the record's +0x0c). Its own arm is types 121 and
 * 122 (flags = 2); every other type tail-calls the routine that sets that type's fields, one routine a type
 * (ammo_defaults_110 and the rest, written in src/weapon_message.c), which the original keeps between weapon_message's end and
 * this function (verified: the jump table at 0x3f6bc0 and each routine's stores). The cases below are in the
 * original's block order, which is the order of its `j` stubs. */
#include "ammo.h"

void ammo_defaults(AmmoRecord *r)
{
    switch (r->type) {
    case 117: ammo_defaults_117(r); break;
    case 118: ammo_defaults_118(r); break;
    case 131: ammo_defaults_131(r); break;
    case 133: ammo_defaults_133(r); break;
    case 129: ammo_defaults_129(r); break;
    case 115: ammo_defaults_115(r); break;
    case 116: ammo_defaults_116(r); break;
    case 112: ammo_defaults_112(r); break;
    case 293: ammo_defaults_293(r); break;
    case 121:
    case 122:
        r->flags = 2;
        break;
    case 120: ammo_defaults_120(r); break;
    case 127: ammo_defaults_127(r); break;
    case 125: ammo_defaults_125(r); break;
    case 126: ammo_defaults_126(r); break;
    case 128: ammo_defaults_128(r); break;
    case 113: ammo_defaults_113(r); break;
    case 110: ammo_defaults_110(r); break;
    case 119: ammo_defaults_119(r); break;
    case 123: ammo_defaults_123(r); break;
    case 114: ammo_defaults_114(r); break;
    }
}
