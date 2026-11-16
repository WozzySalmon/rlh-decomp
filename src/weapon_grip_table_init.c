/* weapon_grip_table_init 0x140850: byte for byte the original's (match_check.py: MATCH, 2026-11-11, each row's
 * offset is written through a local &row->offset pointer (one addiu per row) and each vector's y before z).
 * static constructor: fills the weapon grip fallback table (player_grip_table, 0x2b85d0: one GripRow per weapon
 * type 0x11f-0x131) with constants (verified from the disassembly). Types 0x122, 0x123 and 0x125 are all zero.
 * Each row is built in two 16-byte stack vectors (x stored directly, y then z through a pointer taken at the top)
 * and copied member by member; the row's own offset goes through a local pointer (&row->offset), taken once per
 * row. */
#include "player.h"

typedef struct { float x, y, z, w; } GripVec;   /* a 16-byte stack vector (the original's frame has them 16 apart) */

void weapon_grip_table_init(void)
{
    GripRow *row = (GripRow *)player_grip_table;
    GripVec a0;
    GripVec b0;
    GripVec a1;
    GripVec b1;
    GripVec a2;
    GripVec b2;
    GripVec a3;
    GripVec b3;
    GripVec a4;
    GripVec b4;
    GripVec a5;
    GripVec b5;
    GripVec a6;
    GripVec b6;
    GripVec a7;
    GripVec b7;
    GripVec a8;
    GripVec b8;
    GripVec a9;
    GripVec b9;
    GripVec a10;
    GripVec b10;
    GripVec a11;
    GripVec b11;
    GripVec a12;
    GripVec b12;
    GripVec a13;
    GripVec b13;
    GripVec a14;
    GripVec b14;
    GripVec a15;
    GripVec b15;
    GripVec a16;
    GripVec b16;
    GripVec a17;
    GripVec b17;
    GripVec a18;
    GripVec b18;
    GripVec *pb0 = &b0;
    GripVec *pa1 = &a1;
    GripVec *pb1 = &b1;
    GripVec *pa2 = &a2;
    GripVec *pb2 = &b2;
    GripVec *pa5 = &a5;
    GripVec *pb5 = &b5;
    GripVec *pa7 = &a7;
    GripVec *pb7 = &b7;
    GripVec *pa8 = &a8;
    GripVec *pb8 = &b8;
    GripVec *pa9 = &a9;
    GripVec *pb9 = &b9;
    GripVec *pa10 = &a10;
    GripVec *pb10 = &b10;
    GripVec *pa11 = &a11;
    GripVec *pb11 = &b11;
    GripVec *pa12 = &a12;
    GripVec *pb12 = &b12;
    GripVec *pa13 = &a13;
    GripVec *pb13 = &b13;
    GripVec *pa14 = &a14;
    GripVec *pb14 = &b14;
    GripVec *pa15 = &a15;
    GripVec *pb15 = &b15;
    GripVec *pa16 = &a16;
    GripVec *pb16 = &b16;
    GripVec *pa17 = &a17;
    GripVec *pb17 = &b17;
    GripVec *pa18 = &a18;
    GripVec *pb18 = &b18;

    /* type 0x11f */
    {
        RwV3d *o = &row->offset;
        a0.x = 8.29f; a0.y = -6.25f; a0.z = 92.27f;
        b0.x = 0.06f; pb0->y = 0.03f; pb0->z = 0.05f;
        row->angles.x = a0.x; row->angles.y = a0.y; row->angles.z = a0.z;
        o->x = b0.x; o->y = b0.y; o->z = b0.z;
    }
    row++;
    /* type 0x120 */
    {
        RwV3d *o = &row->offset;
        a1.x = 27.1f; pa1->y = 81.94f; pa1->z = 65.9f;
        b1.x = 0.04f; pb1->y = 0.04f; pb1->z = 0.03f;
        row->angles.x = a1.x; row->angles.y = a1.y; row->angles.z = a1.z;
        o->x = b1.x; o->y = b1.y; o->z = b1.z;
    }
    row++;
    /* type 0x121 */
    {
        RwV3d *o = &row->offset;
        a2.x = 27.1f; pa2->y = 81.94f; pa2->z = 65.9f;
        b2.x = 0.04f; pb2->y = 0.04f; pb2->z = 0.03f;
        row->angles.x = a2.x; row->angles.y = a2.y; row->angles.z = a2.z;
        o->x = b2.x; o->y = b2.y; o->z = b2.z;
    }
    row++;
    /* type 0x122 */
    {
        RwV3d *o = &row->offset;
        a3.x = 0.0f; a3.y = 0.0f; a3.z = 0.0f;
        b3.x = 0.0f; b3.y = 0.0f; b3.z = 0.0f;
        row->angles.x = a3.x; row->angles.y = a3.y; row->angles.z = a3.z;
        o->x = b3.x; o->y = b3.y; o->z = b3.z;
    }
    row++;
    /* type 0x123 */
    {
        RwV3d *o = &row->offset;
        a4.x = 0.0f; a4.y = 0.0f; a4.z = 0.0f;
        b4.x = 0.0f; b4.y = 0.0f; b4.z = 0.0f;
        row->angles.x = a4.x; row->angles.y = a4.y; row->angles.z = a4.z;
        o->x = b4.x; o->y = b4.y; o->z = b4.z;
    }
    row++;
    /* type 0x124 */
    {
        RwV3d *o = &row->offset;
        a5.x = 27.5f; pa5->y = 82.8f; pa5->z = 65.8f;
        b5.x = 0.16f; pb5->y = 0.04f; pb5->z = 0.05f;
        row->angles.x = a5.x; row->angles.y = a5.y; row->angles.z = a5.z;
        o->x = b5.x; o->y = b5.y; o->z = b5.z;
    }
    row++;
    /* type 0x125 */
    {
        RwV3d *o = &row->offset;
        a6.x = 0.0f; a6.y = 0.0f; a6.z = 0.0f;
        b6.x = 0.0f; b6.y = 0.0f; b6.z = 0.0f;
        row->angles.x = a6.x; row->angles.y = a6.y; row->angles.z = a6.z;
        o->x = b6.x; o->y = b6.y; o->z = b6.z;
    }
    row++;
    /* type 0x126 */
    {
        RwV3d *o = &row->offset;
        a7.x = 16.0f; pa7->y = 82.5f; pa7->z = 76.4f;
        b7.x = 0.73f; pb7->y = -0.06f; pb7->z = 0.26f;
        row->angles.x = a7.x; row->angles.y = a7.y; row->angles.z = a7.z;
        o->x = b7.x; o->y = b7.y; o->z = b7.z;
    }
    row++;
    /* type 0x127 */
    {
        RwV3d *o = &row->offset;
        a8.x = 27.5f; pa8->y = 81.0f; pa8->z = 65.7f;
        b8.x = 0.39f; pb8->y = 0.03f; pb8->z = 0.05f;
        row->angles.x = a8.x; row->angles.y = a8.y; row->angles.z = a8.z;
        o->x = b8.x; o->y = b8.y; o->z = b8.z;
    }
    row++;
    /* type 0x128 */
    {
        RwV3d *o = &row->offset;
        a9.x = 2e+01f; pa9->y = 82.4f; pa9->z = 72.4f;
        b9.x = 0.5f; pb9->y = 0.05f; pb9->z = 0.06f;
        row->angles.x = a9.x; row->angles.y = a9.y; row->angles.z = a9.z;
        o->x = b9.x; o->y = b9.y; o->z = b9.z;
    }
    row++;
    /* type 0x129 */
    {
        RwV3d *o = &row->offset;
        a10.x = 23.75f; pa10->y = 82.4f; pa10->z = 68.8f;
        b10.x = 0.37f; pb10->y = 0.03f; pb10->z = 0.03f;
        row->angles.x = a10.x; row->angles.y = a10.y; row->angles.z = a10.z;
        o->x = b10.x; o->y = b10.y; o->z = b10.z;
    }
    row++;
    /* type 0x12a */
    {
        RwV3d *o = &row->offset;
        a11.x = 24.6f; pa11->y = 82.25f; pa11->z = 68.0f;
        b11.x = 0.09f; pb11->y = 0.07f; pb11->z = -0.01f;
        row->angles.x = a11.x; row->angles.y = a11.y; row->angles.z = a11.z;
        o->x = b11.x; o->y = b11.y; o->z = b11.z;
    }
    row++;
    /* type 0x12b */
    {
        RwV3d *o = &row->offset;
        a12.x = 27.21f; pa12->y = 81.9f; pa12->z = 65.5f;
        b12.x = 0.21f; pb12->y = 0.02f; pb12->z = -0.02f;
        row->angles.x = a12.x; row->angles.y = a12.y; row->angles.z = a12.z;
        o->x = b12.x; o->y = b12.y; o->z = b12.z;
    }
    row++;
    /* type 0x12c */
    {
        RwV3d *o = &row->offset;
        a13.x = 28.5f; pa13->y = 85.27f; pa13->z = 63.5f;
        b13.x = 0.1f; pb13->y = 0.03f; pb13->z = 0.04f;
        row->angles.x = a13.x; row->angles.y = a13.y; row->angles.z = a13.z;
        o->x = b13.x; o->y = b13.y; o->z = b13.z;
    }
    row++;
    /* type 0x12d */
    {
        RwV3d *o = &row->offset;
        a14.x = 29.0f; pa14->y = 81.27f; pa14->z = 63.5f;
        b14.x = 0.45f; pb14->y = 0.01f; pb14->z = 0.06f;
        row->angles.x = a14.x; row->angles.y = a14.y; row->angles.z = a14.z;
        o->x = b14.x; o->y = b14.y; o->z = b14.z;
    }
    row++;
    /* type 0x12e */
    {
        RwV3d *o = &row->offset;
        a15.x = 23.55f; pa15->y = 82.27f; pa15->z = 69.0f;
        b15.x = 0.49f; pb15->y = 0.03f; pb15->z = 0.12f;
        row->angles.x = a15.x; row->angles.y = a15.y; row->angles.z = a15.z;
        o->x = b15.x; o->y = b15.y; o->z = b15.z;
    }
    row++;
    /* type 0x12f */
    {
        RwV3d *o = &row->offset;
        a16.x = 24.9f; pa16->y = 82.5f; pa16->z = 67.3f;
        b16.x = 0.59f; pb16->y = 0.02f; pb16->z = 0.13f;
        row->angles.x = a16.x; row->angles.y = a16.y; row->angles.z = a16.z;
        o->x = b16.x; o->y = b16.y; o->z = b16.z;
    }
    row++;
    /* type 0x130 */
    {
        RwV3d *o = &row->offset;
        a17.x = 27.1f; pa17->y = 81.94f; pa17->z = 65.9f;
        b17.x = 0.04f; pb17->y = 0.04f; pb17->z = 0.03f;
        row->angles.x = a17.x; row->angles.y = a17.y; row->angles.z = a17.z;
        o->x = b17.x; o->y = b17.y; o->z = b17.z;
    }
    row++;
    /* type 0x131 */
    {
        RwV3d *o = &row->offset;
        a18.x = 1.8f; pa18->y = -7.65f; pa18->z = 85.75f;
        b18.x = 0.46f; pb18->y = 0.07f; pb18->z = -0.13f;
        row->angles.x = a18.x; row->angles.y = a18.y; row->angles.z = a18.z;
        o->x = b18.x; o->y = b18.y; o->z = b18.z;
    }
}
