/* message_box_init 0x102458: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Init of the message-box entity: a tail call of scriptent_init_common, which arms it (verified: disassembly). */
#include "scriptent.h"

void message_box_init(Actor *actor)
{
    scriptent_init_common(actor);
}
