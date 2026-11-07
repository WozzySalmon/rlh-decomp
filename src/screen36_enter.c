/* screen36_enter 0x17b488: the message box screen opens; sets its active flag. */
#include "screen.h"
#include "message_box.h"

void screen36_enter(void)
{
    message_box.active = 1;
}
