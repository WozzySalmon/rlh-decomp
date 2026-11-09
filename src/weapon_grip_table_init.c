/* weapon_grip_table_init 0x140850: UNCHECKED (match_check.py: NO MATCH, 572 words differ, ours 591 words, original 610; same constants and table, but scheduling, register choice and the original's pointer spills differ). static constructor: fills the weapon grip fallback table (player_grip_table, 0x2b85d0: one GripRow per weapon type 0x11f-0x131) with constants (verified from the disassembly). Types 0x122, 0x123 and 0x125 are all zero. Each row is built in two stack vectors (x directly, z and y through a pointer taken at the top) and then copied member by member. */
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
    a0.x = 8.29f; a0.y = -6.25f; a0.z = 92.27f;
    b0.x = 0.06f; pb0->z = 0.05f; pb0->y = 0.03f;
    row->angles.x = a0.x; row->angles.y = a0.y; row->angles.z = a0.z;
    row->offset.x = b0.x; row->offset.y = b0.y; row->offset.z = b0.z;
    row++;
    /* type 0x120 */
    a1.x = 27.1f; pa1->z = 65.9f; pa1->y = 81.94f;
    b1.x = 0.04f; pb1->z = 0.03f; pb1->y = 0.04f;
    row->angles.x = a1.x; row->angles.y = a1.y; row->angles.z = a1.z;
    row->offset.x = b1.x; row->offset.y = b1.y; row->offset.z = b1.z;
    row++;
    /* type 0x121 */
    a2.x = 27.1f; pa2->z = 65.9f; pa2->y = 81.94f;
    b2.x = 0.04f; pb2->z = 0.03f; pb2->y = 0.04f;
    row->angles.x = a2.x; row->angles.y = a2.y; row->angles.z = a2.z;
    row->offset.x = b2.x; row->offset.y = b2.y; row->offset.z = b2.z;
    row++;
    /* type 0x122 */
    a3.x = 0.0f; a3.y = 0.0f; a3.z = 0.0f;
    b3.x = 0.0f; b3.y = 0.0f; b3.z = 0.0f;
    row->angles.x = a3.x; row->angles.y = a3.y; row->angles.z = a3.z;
    row->offset.x = b3.x; row->offset.y = b3.y; row->offset.z = b3.z;
    row++;
    /* type 0x123 */
    a4.x = 0.0f; a4.y = 0.0f; a4.z = 0.0f;
    b4.x = 0.0f; b4.y = 0.0f; b4.z = 0.0f;
    row->angles.x = a4.x; row->angles.y = a4.y; row->angles.z = a4.z;
    row->offset.x = b4.x; row->offset.y = b4.y; row->offset.z = b4.z;
    row++;
    /* type 0x124 */
    a5.x = 27.5f; pa5->z = 65.8f; pa5->y = 82.8f;
    b5.x = 0.16f; pb5->z = 0.05f; pb5->y = 0.04f;
    row->angles.x = a5.x; row->angles.y = a5.y; row->angles.z = a5.z;
    row->offset.x = b5.x; row->offset.y = b5.y; row->offset.z = b5.z;
    row++;
    /* type 0x125 */
    a6.x = 0.0f; a6.y = 0.0f; a6.z = 0.0f;
    b6.x = 0.0f; b6.y = 0.0f; b6.z = 0.0f;
    row->angles.x = a6.x; row->angles.y = a6.y; row->angles.z = a6.z;
    row->offset.x = b6.x; row->offset.y = b6.y; row->offset.z = b6.z;
    row++;
    /* type 0x126 */
    a7.x = 16.0f; pa7->z = 76.4f; pa7->y = 82.5f;
    b7.x = 0.73f; pb7->z = 0.26f; pb7->y = -0.06f;
    row->angles.x = a7.x; row->angles.y = a7.y; row->angles.z = a7.z;
    row->offset.x = b7.x; row->offset.y = b7.y; row->offset.z = b7.z;
    row++;
    /* type 0x127 */
    a8.x = 27.5f; pa8->z = 65.7f; pa8->y = 81.0f;
    b8.x = 0.39f; pb8->z = 0.05f; pb8->y = 0.03f;
    row->angles.x = a8.x; row->angles.y = a8.y; row->angles.z = a8.z;
    row->offset.x = b8.x; row->offset.y = b8.y; row->offset.z = b8.z;
    row++;
    /* type 0x128 */
    a9.x = 2e+01f; pa9->z = 72.4f; pa9->y = 82.4f;
    b9.x = 0.5f; pb9->z = 0.06f; pb9->y = 0.05f;
    row->angles.x = a9.x; row->angles.y = a9.y; row->angles.z = a9.z;
    row->offset.x = b9.x; row->offset.y = b9.y; row->offset.z = b9.z;
    row++;
    /* type 0x129 */
    a10.x = 23.75f; pa10->z = 68.8f; pa10->y = 82.4f;
    b10.x = 0.37f; pb10->z = 0.03f; pb10->y = 0.03f;
    row->angles.x = a10.x; row->angles.y = a10.y; row->angles.z = a10.z;
    row->offset.x = b10.x; row->offset.y = b10.y; row->offset.z = b10.z;
    row++;
    /* type 0x12a */
    a11.x = 24.6f; pa11->z = 68.0f; pa11->y = 82.25f;
    b11.x = 0.09f; pb11->z = -0.01f; pb11->y = 0.07f;
    row->angles.x = a11.x; row->angles.y = a11.y; row->angles.z = a11.z;
    row->offset.x = b11.x; row->offset.y = b11.y; row->offset.z = b11.z;
    row++;
    /* type 0x12b */
    a12.x = 27.21f; pa12->z = 65.5f; pa12->y = 81.9f;
    b12.x = 0.21f; pb12->z = -0.02f; pb12->y = 0.02f;
    row->angles.x = a12.x; row->angles.y = a12.y; row->angles.z = a12.z;
    row->offset.x = b12.x; row->offset.y = b12.y; row->offset.z = b12.z;
    row++;
    /* type 0x12c */
    a13.x = 28.5f; pa13->z = 63.5f; pa13->y = 85.27f;
    b13.x = 0.1f; pb13->z = 0.04f; pb13->y = 0.03f;
    row->angles.x = a13.x; row->angles.y = a13.y; row->angles.z = a13.z;
    row->offset.x = b13.x; row->offset.y = b13.y; row->offset.z = b13.z;
    row++;
    /* type 0x12d */
    a14.x = 29.0f; pa14->z = 63.5f; pa14->y = 81.27f;
    b14.x = 0.45f; pb14->z = 0.06f; pb14->y = 0.01f;
    row->angles.x = a14.x; row->angles.y = a14.y; row->angles.z = a14.z;
    row->offset.x = b14.x; row->offset.y = b14.y; row->offset.z = b14.z;
    row++;
    /* type 0x12e */
    a15.x = 23.55f; pa15->z = 69.0f; pa15->y = 82.27f;
    b15.x = 0.49f; pb15->z = 0.12f; pb15->y = 0.03f;
    row->angles.x = a15.x; row->angles.y = a15.y; row->angles.z = a15.z;
    row->offset.x = b15.x; row->offset.y = b15.y; row->offset.z = b15.z;
    row++;
    /* type 0x12f */
    a16.x = 24.9f; pa16->z = 67.3f; pa16->y = 82.5f;
    b16.x = 0.59f; pb16->z = 0.13f; pb16->y = 0.02f;
    row->angles.x = a16.x; row->angles.y = a16.y; row->angles.z = a16.z;
    row->offset.x = b16.x; row->offset.y = b16.y; row->offset.z = b16.z;
    row++;
    /* type 0x130 */
    a17.x = 27.1f; pa17->z = 65.9f; pa17->y = 81.94f;
    b17.x = 0.04f; pb17->z = 0.03f; pb17->y = 0.04f;
    row->angles.x = a17.x; row->angles.y = a17.y; row->angles.z = a17.z;
    row->offset.x = b17.x; row->offset.y = b17.y; row->offset.z = b17.z;
    row++;
    /* type 0x131 */
    a18.x = 1.8f; pa18->z = 85.75f; pa18->y = -7.65f;
    b18.x = 0.46f; pb18->z = -0.13f; pb18->y = 0.07f;
    row->angles.x = a18.x; row->angles.y = a18.y; row->angles.z = a18.z;
    row->offset.x = b18.x; row->offset.y = b18.y; row->offset.z = b18.z;

}
