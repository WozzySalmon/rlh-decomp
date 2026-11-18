/* actions_mention_line 0x1cbe18: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * scans `count` script actions (0x84 bytes each) for ones not marked done (mask +4 bit 0x20) of type 0x13, 0x3c,
 * 0x48, 0x49 or 0x5c whose argument names the line `*data`, and sets *reply to 1 when one does (inferred from the
 * words and the port's note). The original takes a sixth argument, reply, in t1 (nodes_mention_line passes it);
 * the prototype in trigger.h has five, so the file reads t1 itself (the brief's rule for a register the caller
 * left). */
#include "trigger.h"
#include "script.h"

void actions_mention_line(void *actions, int count, Actor *sender, int message, int data)
{
    register int *reply asm("$9");
    int *action;
    int *args;
    int *line;

    line = (int *)data;
    action = (int *)actions;
    while (count--) {
        if (!(((ScriptAction *)action)->mask & 0x20)) {
            args = action + 1;
            switch ((unsigned int)((ScriptAction *)action)->id) {
            case 0x48:
                if (args[3] == *line)
                    *reply = 1;
                break;
            case 0x13:
                if (args[3] == *line)
                    *reply = 1;
                else if (args[4] == *line)
                    *reply = 1;
                else if (args[5] == *line)
                    *reply = 1;
                break;
            case 0x3c:
                if (args[5] == *line)
                    *reply = 1;
                break;
            case 0x49:
                if (args[3] == *line)
                    *reply = 1;
                break;
            case 0x5c:
                if (args[2] == *line)
                    *reply = 1;
                break;
            }
        }
        action = (int *)((char *)action + sizeof(ScriptAction));
    }
}
