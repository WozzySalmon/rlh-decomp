/* mpps_relocate_offset_a 0x17cc10: Adds the base offset to the pointer word at +4 of a loaded mpps record (verified
 * from the words; the record's type is open, mpps_load uses it for several). */
#include "mem.h"
#include "level_data.h"

void mpps_relocate_offset_a(int *record, int offset)
{
    record[1] = offset + record[1];
}
