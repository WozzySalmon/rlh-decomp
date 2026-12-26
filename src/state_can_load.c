/* state_can_load 0x1b6fa8: Whether a game state can be entered: states 74, 75 and 80 always; state 0 first picks its
 * level file by progress; others (up to 100) need a table row of their own number whose level file exists. The row is
 * read out of the table again for each use, and the answer is one local set at the end: the original's shape (inferred
 * from the words).
 * Written this way to match: the tests for the state range, the row's id and its file name written as one condition
 * with the answer in one local, and the row read out of the table again at each use. */
#include "state.h"
#include "file.h"

int state_can_load(int state)
{
    int ok;

    if ((unsigned int)(state - 74) < 2 || state == 80)
        return 1;
    if (state == 0)
        level_choice();
    ok = 0;
    if ((unsigned int)state <= 100 && game_state_table[state].id == state &&
        game_state_table[state].file_name)
        ok = file_size(game_state_table[state].file_name) != 0;
    return ok;
}
