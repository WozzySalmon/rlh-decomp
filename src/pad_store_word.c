/* pad_store_word 0x1ab9a8: Stores a word through a pointer (verified). */
#include "input.h"

void pad_store_word(int *p, int value)
{
    *p = value;
}
