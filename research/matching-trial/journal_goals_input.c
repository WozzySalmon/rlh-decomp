/* journal_goals_input 0x179d58: matching trial (MATCH, 2026-11-08; check.sh says LENGTH DIFFERS 57 vs 58 only because cmp.py drops our trailing delay-slot nop, which objdump shows at +0xe4). The goals page input: the right stick steps the
 * first shown row up or down one at a time (clamped 0..30); pad buttons 0x1000, 0x4, 0x8 send the journal back to the list. */
#include "screen.h"
#include "journal.h"
#include "input.h"

#define STICK_Y (pad_ports[0].analog[1])   /* +0x11c, the same word as STICK_Y */

static int goals_stick_fresh;    /* 0x40ffb4: this file's own copy of the stick-fresh flag (gp-relative) */
static int goals_stick_frames;   /* 0x40ffb8 */
static int goals_first_row;      /* 0x40ff84: first goals row shown */

void journal_goals_input(void)
{
    unsigned int pressed;

    if (STICK_Y == 0) {
        goals_stick_frames = 0;
        goals_stick_fresh = 1;
    }
    if (STICK_Y != 0 && goals_stick_fresh == 0)
        goals_stick_frames = goals_stick_frames + 1;

    if (goals_stick_fresh != 0) {
        if (STICK_Y < 0) {
            int row = goals_first_row;
            goals_stick_fresh = 0;
            goals_first_row = row - 1;
            if (goals_first_row < 0)
                goals_first_row = row;
        }
    }
    if (goals_stick_fresh != 0 && STICK_Y > 0) {
        int row = goals_first_row;
        goals_stick_fresh = 0;
        goals_first_row = row + 1;
        if (!(goals_first_row < 31))
            goals_first_row = row;
    }

    pressed = pad_ports[0].word_108;
    if (pressed & 0x1000)
        journal_view.substate = JOURNAL_LIST;
    if (pressed & 0x4)
        journal_view.substate = JOURNAL_LIST;
    if (pressed & 0x8)
        journal_view.substate = JOURNAL_LIST;
}
