/* tweaker_dispatch_command 0x1e0c38: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * Runs a tweaker command by its kind word: 0 sets a creature stat, 1 loads the special effects table, else
 * nothing; returns the callee's result or 0 (verified from the words). */
#include "creature.h"
#include "special_fx.h"

int tweaker_dispatch_command(TweakerCommand *command)
{
    int result = 0;

    switch (*(int *)command) {
    case 0:
        result = tweaker_set_creature_stat(command);
        break;
    case 1:
        result = special_fx_table_load(command);
        break;
    }
    return result;
}
