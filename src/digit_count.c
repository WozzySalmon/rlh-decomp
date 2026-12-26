/* digit_count 0x17aba0: The number of decimal digits in n (0 for 0) (verified). */
#include "keypad.h"

int digit_count(int n)
{
    int count = 0;

    while (n != 0) {
        n = n / 10;
        count++;
    }
    return count;
}
