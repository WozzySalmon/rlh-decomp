/* message_box_set 0x17b3f8: byte for byte the original's (match_check.py: MATCH, 2026-11-16, since the text
 * pointer at +0 is stored through a void * view and the two cleared words are written zero_54 first: as the
 * header's int the store shares an alias set with the other fields' stores and lands in front of the base's
 * addiu).
 * Sets up the message box's model matrix and stores its five arguments. */
#include "message_box.h"


void message_box_set(int first, int second, int third, int fourth, int fifth)
{
    message_box_matrix_init();
    /* +0x00 holds the message text pointer (screen36_draw casts it to char *). Stored as a pointer the way
     * the original does: read as an int (as message_box.h declares it) the store shares an alias set with the
     * other fields' stores and the scheduler puts it before the base's addiu instead of after (verified). */
    *(void **)&message_box.first = (void *)first;
    message_box.second = second;
    message_box.fourth = fourth;
    message_box.fifth = fifth;
    message_box.third = third;
    message_box.first_copy = first;
    message_box.zero_54 = 0;
    message_box.next_page = 0;
}
