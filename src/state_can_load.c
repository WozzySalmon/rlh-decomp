/* state_can_load 0x1b6fa8: whether a game state can be entered: states 74,
 * 75 and 80 always; state 0 first picks its level file by progress; others
 * (up to 100) need a table row of their own number whose level file exists. */
#include "state.h"
#include "file.h"

int state_can_load(int state)
{
    GameStateRow *row;

    if ((unsigned int)(state - 74) < 2 || state == 80)
        return 1;
    if (state == 0)
        level_choice();
    if ((unsigned int)state > 100)
        return 0;
    row = &game_state_table[state];
    if (row->id != state)
        return 0;
    if (!row->file_name)
        return 0;
    return file_size(row->file_name) != 0;
}
