/* actor_declaration_excluded 0x1b7070: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * Stub filter: returns 1 only when its fourth argument is 0 (verified from the
 * disassembly: sltiu v0,a3,1); the caller passes 1, so every declaration is created (inferred; the port's notes). */
#include "level_data.h"

int actor_declaration_excluded(int a0, int a1, int a2, int a3)
{
    return a3 == 0;
}
