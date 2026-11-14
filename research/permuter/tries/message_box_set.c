/* message_box_set: decomp-permuter's try (2026-11-13): 2 words differ from the original's, where src/message_box_set.c has 4.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
void message_box_set(int first, int second, int third, int fourth, int fifth)
{
  message_box_matrix_init();
  message_box.first = first;
  message_box.second = second;
  message_box.fourth = fourth;
  message_box.fifth = fifth;
  message_box.third = third;
  message_box.first_copy = first;
  message_box.zero_08 = (message_box.zero_54 = 0);
}
