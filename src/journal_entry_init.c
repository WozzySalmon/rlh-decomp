/* journal_entry_init 0x102be8: Init of the journal entry's scripted entity: a tail call of scriptent_init_common
 * (verified: disassembly). */
#include "scriptent.h"

void journal_entry_init(Actor *actor)
{
    scriptent_init_common(actor);
}
