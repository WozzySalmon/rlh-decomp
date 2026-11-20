/* npc_posed_state_clip 0x132398: byte for byte the original's (match_check.py: MATCH, 2026-11-20, in plain C: one
 * if/return per command; it was a forced match before, the clip a local pinned to $2).
 * The clip of a posed command: NPC_CMD_POSE_104 -> 0x68, NPC_CMD_POSE_106 -> 0x6a,
 * NPC_CMD_POSE_182 -> 0xb6, NPC_CMD_POSE_105 -> 0x69, any other 1. */
#include "npc.h"

int npc_posed_state_clip(int state)
{
    if (state == NPC_CMD_POSE_104)
        return 0x68;
    if (state == NPC_CMD_POSE_106)
        return 0x6a;
    if (state == NPC_CMD_POSE_182)
        return 0xb6;
    if (state == NPC_CMD_POSE_105)
        return 0x69;
    return 1;
}
