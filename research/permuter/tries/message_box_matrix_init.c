/* message_box_matrix_init: decomp-permuter's try (2026-11-14): 0 words differ from the original's, where src/message_box_matrix_init.c has 12.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
void message_box_matrix_init(void)
{
  float new_var;
  matrix_identity(&message_box.matrix);
  new_var = 0.07f;
  message_box.matrix.pos.z = -0.44f;
  message_box.matrix.pos.x = new_var;
  message_box.matrix.right.x = 1.2f;
  message_box.matrix.up.y = 1.2f;
  message_box.matrix.pos.y = 0;
  message_box.matrix.at.z = 1.2f;
}
