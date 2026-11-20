/* actions_mention_line 0x1cbe18: byte for byte the original's (match_check.py: MATCH, 2026-11-20, in plain C; a
 * forced match from 2026-11-08 to then).
 * scans `count` script actions (0x84 bytes each) for ones not marked done (mask +4 bit 0x20) of type 0x13, 0x3c,
 * 0x48, 0x49 or 0x5c whose argument names the line `*data`, and sets *reply to 1 when one does (inferred from the
 * words and the port's note). It takes a sixth argument, reply, in t1 (nodes_mention_line passes it; until
 * 2026-11-20 the prototype had five and the file read t1 through a register pin). */
#include "trigger.h"
#include "script.h"

/* args = action + 1; index the named ScriptAction argument words relative to it. */
#define ARG_INDEX(name) (((int)&((ScriptAction *)0)->name) / 4 - 1)

void actions_mention_line(void *actions, int count, Actor *sender, int message, int data, int *reply)
{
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
                if (args[ARG_INDEX(arg1)] == *line)
                    *reply = 1;
                break;
            case 0x13:
                if (args[ARG_INDEX(arg1)] == *line)
                    *reply = 1;
                else if (args[ARG_INDEX(arg2)] == *line)
                    *reply = 1;
                else if (args[ARG_INDEX(arg3)] == *line)
                    *reply = 1;
                break;
            case 0x3c:
                if (args[ARG_INDEX(arg3)] == *line)
                    *reply = 1;
                break;
            case 0x49:
                if (args[ARG_INDEX(arg1)] == *line)
                    *reply = 1;
                break;
            case 0x5c:
                if (args[ARG_INDEX(label)] == *line)
                    *reply = 1;
                break;
            }
        }
        action = (int *)((char *)action + sizeof(ScriptAction));
    }
}
