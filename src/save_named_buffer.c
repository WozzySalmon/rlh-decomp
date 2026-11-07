/* save_named_buffer 0x1ccd80: picks the card name for this save, then sizes the save buffer. */
#include "save.h"

char *save_named_buffer(int unused, char *name, int *size, int flags)
{
    save_card_name(unused, name);
    return save_buffer(size, flags);
}
