/* ambience_copy_default 0x1e8448: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Copies the 24-byte room ambient record at 0x517040 (room_ambient) into the caller's (verified: disassembly). */
#include "light.h"

void ambience_copy_default(RoomAmbient *out)
{
    *out = room_ambient;
}
