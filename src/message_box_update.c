/* message_box_update 0x102450: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Update of the message-box entity: a tail call of scriptent_update_common (verified: disassembly). */
#include "scriptent.h"

void message_box_update(Actor *actor)
{
    scriptent_update_common(actor);
}
