#include "ammo.h"

static void ammo_default_117(AmmoRecord *r)
{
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
}

static void ammo_default_118(AmmoRecord *r)
{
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
}

static void ammo_default_131(AmmoRecord *r)
{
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
}

static void ammo_default_133(AmmoRecord *r)
{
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
}

static void ammo_default_129(AmmoRecord *r)
{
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
}

static void ammo_default_115(AmmoRecord *r)
{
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
}

static void ammo_default_116(AmmoRecord *r)
{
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
}

static void ammo_default_293(AmmoRecord *r)
{
        r->range = 30;
        r->flags = 73;
        r->w1c = 90;
        r->w20 = 4;
        r->f2c = 4.0f;
        r->f30 = 1.0f;
        r->w34 = 15;
        r->speed = 10.0f;
        r->trail = -1;
}

static void ammo_default_120(AmmoRecord *r)
{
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
}

static void ammo_default_127(AmmoRecord *r)
{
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
}

static void ammo_default_125(AmmoRecord *r)
{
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
}

static void ammo_default_126(AmmoRecord *r)
{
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
}

static void ammo_default_113(AmmoRecord *r)
{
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
}

static void ammo_default_110(AmmoRecord *r)
{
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
}

static void ammo_default_119(AmmoRecord *r)
{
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
}

static void ammo_default_128(AmmoRecord *r)
{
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
}

static void ammo_default_123(AmmoRecord *r)
{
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
}

static void ammo_default_114(AmmoRecord *r)
{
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
}

static void ammo_default_112(AmmoRecord *r)
{
        r->wa4 = 291;
        r->flags = 2;
        r->w64 = 291;
}
