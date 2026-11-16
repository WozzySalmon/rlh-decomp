/* player_posed_state_clip 0x139208: byte for byte the original's (match_check.py: MATCH, 2026-11-12, the
 * `if (state == PLAYER_CMD_POSE_OPEN_WHEEL) return 0x69; else return 1;` case is the if-converted `movn`, which
 * shares PLAYER_CMD_POSE_PUSH's return).
 * The clip of a posed command: PLAYER_CMD_POSE_OPEN -> 0x68, _OPEN_CABINET -> 0x6a,
 * _PUSH -> 0xb6, _OPEN_WHEEL -> 0x69, else 1. */
#include "player.h"

int player_posed_state_clip(int state)
{
    if (state == PLAYER_CMD_POSE_OPEN)
        return 0x68;
    if (state == PLAYER_CMD_POSE_OPEN_CABINET)
        return 0x6a;
    if (state == PLAYER_CMD_POSE_PUSH)
        return 0xb6;
    if (state == PLAYER_CMD_POSE_OPEN_WHEEL)
        return 0x69;
    else
        return 1;
}
