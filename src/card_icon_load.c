/* card_icon_load 0x1aeb70: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Reads the save icon files from the disc (verified from the words): drivers/icon.sys (964 bytes into card->icon_sys) and, if that opened, converts the title to
 * Shift-JIS at icon_sys + 0xc0; then drivers/view.icn (at most 0x14000 bytes) into card_icon_data, and sets the first icon slot's name and data pointer and the three icon.sys
 * name fields to "view.icn". Returns 0, or -1 for a short read, an unopened view.icn or one that is too big.
 * The icon.sys offsets (the title at +0xc0, two of its file names at +0x144 and +0x184) are the uses below; the
 * rest of the file is not read here (inferred). */
#include "card.h"
#include "file.h"
#include "movie.h"
#include "system.h"

int card_icon_load(CardObject *card, char *title)
{
    char path[112];
    int fd;
    int size;
    int got;
    char *buffer;

    cdrom_path_build("drivers/icon.sys", path);
    fd = sceOpen(path, 1);
    if (fd >= 0) {
        got = sceRead(fd, card->icon_sys, 964);
        sceClose(fd);
        if (got != 964)
            return -1;
        memcard_string_to_sjis(title, (unsigned short *)(card->icon_sys + 0xc0));
    }
    cdrom_path_build("drivers/view.icn", path);
    fd = sceOpen(path, 1);
    if (fd >= 0) {
        size = sceLseek(fd, 0, 2);
        sceLseek(fd, 0, 0);
        buffer = card_icon_data;
        if (size > 0x14000) {
            sceClose(fd);
            return -1;
        }
        got = sceRead(fd, buffer, size);
        sceClose(fd);
        if (got != size)
            return -1;
        card->icons[0].icon_data = buffer;
        card->icons[0].info.size = size;
        strcpy(card->icons[0].info.name, "view.icn");
        strcpy(card->icon_sys + 0x144, "view.icn");
        strcpy(card->icon_sys + 0x184, "view.icn");
        return 0;
    }
    return -1;
}
