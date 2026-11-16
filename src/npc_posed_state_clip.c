/* npc_posed_state_clip 0x132398: byte for byte the original's (match_check.py: MATCH, 2026-11-12, since the clip
 * is a register variable pinned to $2).
 * The clip of a posed command: NPC_CMD_POSE_104 -> 0x68, NPC_CMD_POSE_106 -> 0x6a,
 * NPC_CMD_POSE_182 -> 0xb6, NPC_CMD_POSE_105 -> 0x69, any other 1.
 * The clip is a register variable pinned to $2, the return register, as the original computes it: with a plain
 * local the compiler put it in a1 and copied it to $2 at the end, where the original materialises both the 0xb6 and
 * the 1 or 0x69 straight into $2. The pin writes no instruction. */
#include "npc.h"

int npc_posed_state_clip(int state)
{
    register int clip asm("$2");

    if (state == NPC_CMD_POSE_104)
        return 0x68;
    if (state == NPC_CMD_POSE_106)
        return 0x6a;
    if (state == NPC_CMD_POSE_182)
        clip = 0xb6;
    else
        clip = state == NPC_CMD_POSE_105 ? 0x69 : 1;
    return clip;
}
