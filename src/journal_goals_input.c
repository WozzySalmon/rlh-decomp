/* journal_goals_input 0x179d58: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ; from the
 * matching trial).
 * The goals page input: the right stick steps the
 * first shown row up or down one at a time (clamped 0..30); pad buttons 0x1000, 0x4, 0x8 send the journal back to the list. */
#include "screen.h"
#include "journal.h"
#include "input.h"

#define STICK_Y (pad_ports[0].analog[1])   /* +0x11c, the same word as STICK_Y */

OWN(0x40ffb4, int journal_stick_fresh);
OWN(0x40ffb8, int journal_stick_frames);
OWN(0x40ff84, int journal_goals_first_row);   /* the first goals row shown (verified use) */

void journal_goals_input(void)
{
    unsigned int pressed;

    if (STICK_Y == 0) {
        journal_stick_frames = 0;
        journal_stick_fresh = 1;
    }
    if (STICK_Y != 0 && journal_stick_fresh == 0)
        journal_stick_frames = journal_stick_frames + 1;

    if (journal_stick_fresh != 0) {
        if (STICK_Y < 0) {
            int row = journal_goals_first_row;
            journal_stick_fresh = 0;
            journal_goals_first_row = row - 1;
            if (journal_goals_first_row < 0)
                journal_goals_first_row = row;
        }
    }
    if (journal_stick_fresh != 0 && STICK_Y > 0) {
        int row = journal_goals_first_row;
        journal_stick_fresh = 0;
        journal_goals_first_row = row + 1;
        if (!(journal_goals_first_row < 31))
            journal_goals_first_row = row;
    }

    pressed = pad_ports[0].word_108;
    if (pressed & 0x1000)
        journal_view.substate = JOURNAL_LIST;
    if (pressed & 0x4)
        journal_view.substate = JOURNAL_LIST;
    if (pressed & 0x8)
        journal_view.substate = JOURNAL_LIST;
}
