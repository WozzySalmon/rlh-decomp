/* ammo_defaults 0x14a558: fills a projectile record with the defaults of its
 * type (the record's +0x0c): range, speed, flags and the type's other
 * parameters. Types 121 and 122 only set flags = 2; type 112 sets +0xa4 and
 * +0x64 to 291 and flags 2; the other types leave the record alone. (The
 * original's case bodies sit inside weapon_message's address range, reached
 * through a jump table at 0x3f6bc0; the stores are the same.) */
#include "ammo.h"

void ammo_defaults(AmmoRecord *r)
{
    switch (r->type) {
    case 110:
        r->range = 600;
        r->wac = 464;
        r->w1c = 250;
        r->w20 = 4;
        r->f2c = 4.0f;
        r->f30 = 1.0f;
        r->w34 = 20;
        r->speed = 25.0f;
        r->trail = -1;
        r->f54 = 5.0f;
        r->flags = 0x8500;
        r->w7c = 0;
        break;
    case 112:
        r->wa4 = 291;
        r->flags = 2;
        r->w64 = 291;
        break;
    case 121:
    case 122:
        r->flags = 2;
        break;
        r->range = 600;
        r->wac = 464;
        r->w1c = 250;
        r->w20 = 4;
        r->f2c = 4.0f;
        r->f30 = 1.0f;
        r->w34 = 20;
        r->speed = 25.0f;
        r->trail = -1;
        r->f54 = 5.0f;
        r->flags = 0x8500;
        r->w7c = 0;
        break;
    case 113:
        r->range = 150;
        r->wac = 157;
        r->w1c = 90;
        r->w20 = 4;
        r->f2c = 4.0f;
        r->f30 = 1.0f;
        r->w34 = 15;
        r->speed = 19.0f;
        r->f4c = 15.0f;
        r->flags = 0x8141;
        r->w7c = 0;
        break;
    case 114:
        r->range = 150;
        r->flags = 256;
        r->w20 = 1;
        r->speed = 30.0f;
        r->trail = -1;
        r->w1c = 0;
        r->f2c = 0;
        r->f30 = 0;
        r->w34 = 0;
        r->w7c = 0;
        break;
    case 115:
        r->range = 150;
        r->flags = 256;
        r->w20 = 4;
        r->f2c = 4.0f;
        r->f30 = 1.0f;
        r->w34 = 15;
        r->speed = 25.0f;
        r->trail = -1;
        r->w1c = 0;
        r->w7c = 0;
        break;
    case 116:
        r->range = 150;
        r->flags = 256;
        r->w20 = 10;
        r->speed = 25.0f;
        r->trail = -1;
        r->w1c = 0;
        r->f2c = 0;
        r->f30 = 0;
        r->w34 = 0;
        r->w7c = 0;
        break;
    case 117:
        r->range = 150;
        r->flags = 0x8000;
        r->w20 = 1;
        r->speed = 45.0f;
        r->trail = -1;
        r->w1c = 0;
        r->f2c = 0;
        r->f30 = 0;
        r->w34 = 0;
        r->w7c = 0;
        break;
    case 118:
        r->range = 150;
        r->flags = 0x8001;
        r->w20 = 4;
        r->f2c = 4.0f;
        r->f30 = 1.0f;
        r->w34 = 15;
        r->speed = 15.0f;
        r->f4c = 45.0f;
        r->trail = -1;
        r->w1c = 0;
        r->w7c = 0;
        break;
    case 119:
        r->range = 150;
        r->flags = 256;
        r->w1c = 10;
        r->w20 = 1;
        r->speed = 25.0f;
        r->trail = -1;
        r->f2c = 0;
        r->f30 = 0;
        r->w34 = 0;
        r->w7c = 0;
        break;
    case 120:
        r->f5c = 0.0500000007f;
        r->range = 150;
        r->w1c = 10;
        r->w20 = 1;
        r->speed = 15.0f;
        r->trail = -1;
        r->flags = 260;
        r->f58 = 0.25f;
        r->f2c = 0;
        r->f30 = 0;
        r->w34 = 0;
        r->w7c = 0;
        break;
    case 123:
        r->range = 150;
        r->flags = 0x8100;
        r->w1c = 10;
        r->w20 = 1;
        r->speed = 25.0f;
        r->trail = -1;
        r->f2c = 0;
        r->f30 = 0;
        r->w34 = 0;
        r->w7c = 0;
        break;
    case 125:
        r->range = 150;
        r->flags = 0x8100;
        r->w20 = 1;
        r->speed = 30.0f;
        r->trail = -1;
        r->w1c = 0;
        r->f2c = 0;
        r->f30 = 0;
        r->w34 = 0;
        r->w7c = 0;
        break;
    case 126:
        r->range = 150;
        r->wac = 466;
        r->w20 = 1;
        r->speed = 20.0f;
        r->trail = -1;
        r->flags = 0x8100;
        r->w1c = 0;
        r->f2c = 0;
        r->f30 = 0;
        r->w34 = 0;
        r->w7c = 0;
        break;
    case 127:
        r->range = 150;
        r->flags = 769;
        r->w20 = 11;
        r->f2c = 2.0f;
        r->f30 = 0.5f;
        r->w34 = 15;
        r->speed = 21.0f;
        r->f4c = 30.0f;
        r->w1c = 0;
        r->w7c = 0;
        break;
    case 128:
        r->f50 = 0.0299999993f;
        r->wb4 = 707;
        r->fbc = 1.5f;
        r->range = 150;
        r->w20 = 1;
        r->speed = 15.0f;
        r->trail = -1;
        r->flags = 0x150900;
        r->wb8 = 1;
        r->w1c = 0;
        r->f2c = 0;
        r->f30 = 0;
        r->w34 = 0;
        r->w7c = 0;
        break;
    case 129:
        r->range = 250;
        r->wac = 463;
        r->w20 = 4;
        r->f2c = 4.0f;
        r->f30 = 1.0f;
        r->w34 = 15;
        r->speed = 8.0f;
        r->trail = -1;
        r->f54 = 5.0f;
        r->flags = 0x7100;
        r->w1c = 0;
        r->w7c = 0;
        break;
    case 131:
        r->range = 150;
        r->wac = 462;
        r->w20 = 11;
        r->f2c = 2.0f;
        r->f30 = 0.5f;
        r->w34 = 15;
        r->speed = 19.0f;
        r->f4c = 15.0f;
        r->flags = 0x8301;
        r->w1c = 0;
        r->w7c = 0;
        break;
    case 133:
        r->range = 150;
        r->wac = 461;
        r->w1c = 10;
        r->w24 = 1;
        r->w28 = 12;
        r->speed = 15.0f;
        r->trail = -1;
        r->flags = 0x20000144;
        r->f58 = 3.0f;
        r->f5c = 0.600000024f;
        r->w20 = 1;
        r->f2c = 0;
        r->f30 = 0;
        r->w34 = 0;
        r->w7c = 0;
        break;
    case 293:
        r->range = 30;
        r->flags = 73;
        r->w1c = 90;
        r->w20 = 4;
        r->f2c = 4.0f;
        r->f30 = 1.0f;
        r->w34 = 15;
        r->speed = 10.0f;
        r->trail = -1;
        break;
    }
}
