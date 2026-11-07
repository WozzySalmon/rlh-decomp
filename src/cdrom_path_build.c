/* cdrom_path_build 0x1b36f8: turns a file name into a cdrom0: path in `out`.
 * A name with a ':' is copied as it is; else "cdrom0:\" + the name, with
 * ";1" added if it has no ';', and everything after the prefix upper-cased.
 * Finally '/' becomes '\'. A null name gives an empty string. */
#include "system.h"

void cdrom_path_build(const char *name, char *out)
{
    char *p;

    if (name != 0) {
        if (strchr(name, ':') != 0) {
            strcpy(out, name);
        } else {
            strcpy(out, "cdrom0:\\");
            strcat(out, name);
            if (strrchr(out, ';') == 0)
                strcat(out, ";1");
            strupr(out + 7);
        }
        p = out;
    } else {
        out[0] = 0;
        p = out;
    }
    while (*p != 0) {
        if (*p == '/')
            *p = '\\';
        p++;
    }
}
