/* message_box_message 0x1023f8: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Message handler of the message-box entity: 0x29 shows the text string_lookup finds in script_texts for the id at
 * data +0x38 in a message box (returns 1); anything else is the common script entity's (verified: disassembly). */
#include "scriptent.h"
#include "script_actions.h"
#include "strings.h"
#include "screen.h"

int message_box_message(Actor *actor, Actor *sender, int message, int *data, int *reply)
{
    MessageBoxEntData *d = (MessageBoxEntData *)ACTOR_DATA(actor);

    if (message == 0x29) {
        message_box_show(string_lookup(script_texts, d->text_id), 0, 0, 0, 0);
        return 1;
    }
    return scriptent_use_message(actor, (int)sender, message, data, reply);
}
