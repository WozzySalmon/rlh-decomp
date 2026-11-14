/* receipt_matrix_init: decomp-permuter's try (2026-11-14): 5 words differ from the original's, where src/receipt_matrix_init.c has 13.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
void receipt_matrix_init(void)
{
  receipt_state.model[(0x40 - 0x10) / 4] = 0.11f;
  receipt_state.model[(0x44 - 0x10) / 4] = -0.025f;
  receipt_state.model[(0x10 - 0x10) / 4] = 1.5f;
  receipt_state.model[(0x24 - 0x10) / 4] = 1.5f;
  receipt_state.model[(0x38 - 0x10) / 4] = 1.5f;
  receipt_state.model[(0x48 - 0x10) / 4] = -0.44f;
}
