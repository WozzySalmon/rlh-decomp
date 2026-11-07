/* message_box_set 0x17b3f8: sets up the message box's model matrix and stores its five arguments. */
#include "message_box.h"

void message_box_matrix_init(void);   /* 0x17b160 */

void message_box_set(int first, int second, int third, int fourth, int fifth)
{
    message_box_matrix_init();
    message_box.first = first;
    message_box.second = second;
    message_box.fourth = fourth;
    message_box.fifth = fifth;
    message_box.third = third;
    message_box.first_copy = first;
    message_box.zero_08 = 0;
    message_box.zero_54 = 0;
}
