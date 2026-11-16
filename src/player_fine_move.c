/* player_fine_move 0x13d320: byte for byte the original's (match_check.py: MATCH, 2026-11-12, written; turn is
 * declared before step, which puts its 0.0 constant first).
 * The small steps and turns of the stick: picks the left / right turn or walk state from the buttons and turns the
 * player by his turn rate times 1/4 (1/2 with bit 1). */
#include "player.h"

void player_fine_move(Player *p, int flags)
{
    float turn = 0.0f;
    float step = 0.25f;

    if (flags & 2)
        step = 0.5f;
    if (flags & 0x1000)
        flags |= 4;
    if (flags & 0x10) {
        p->state = PLAYER_FINE_LEFT;
        turn = ((float *)p->stats)[4] * step;
    } else if (flags & 0x20) {
        p->state = PLAYER_FINE_RIGHT;
        turn = -((float *)p->stats)[4] * step;
    }
    if (flags & 8) {
        p->state = PLAYER_WALK_BACK;
    } else if ((flags & 6) == 6) {
        p->state = PLAYER_RUN_FORWARD;
    } else if (flags & 4) {
        p->state = PLAYER_WALK;
    }
    if (turn != 0.0f && (flags & 0xe))
        actor_rotate_y(&p->actor, (int)(turn * 2048.0f / 360.0f));
}
