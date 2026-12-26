/* save_set_section_flag 0x1cccf0: Stores the flag number the next level sets on entry (the first argument is
 * unused). */
#include "save.h"

void save_set_section_flag(int unused, int flag)
{
    save_section_flag = flag;
}
