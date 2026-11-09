/* card_icon_load 0x1aeb70: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Reads the save icon files from the disc (verified from the words): drivers/icon.sys (964 bytes into the card object at +0x52c) and, if that opened, converts the title to
 * Shift-JIS at +0x5ec; then drivers/view.icn (at most 0x14000 bytes) into card_icon_data, and sets the three icon name fields to "view.icn". Returns 0, or -1 for a short read,
 * an unopened view.icn or one that is too big. Roles of the card object's fields are inferred. */
#include "card.h"
#include "file.h"
#include "movie.h"
#include "system.h"

/* Fields of the card object the icon loader fills, past what CardObject spells out: offsets verified from the words, roles inferred. */
#define CARD_BYTES(card, offset) ((char *)(card) + (offset))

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
        got = sceRead(fd, CARD_BYTES(card, 0x52c), 964);
        sceClose(fd);
        if (got != 964)
            return -1;
        memcard_string_to_sjis(title, (unsigned short *)CARD_BYTES(card, 0x5ec));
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
        *(char **)CARD_BYTES(card, 0x4c8) = buffer;
        *(int *)CARD_BYTES(card, 0x4a0) = size;
        strcpy(CARD_BYTES(card, 0x4a8), "view.icn");
        strcpy(CARD_BYTES(card, 0x670), "view.icn");
        strcpy(CARD_BYTES(card, 0x6b0), "view.icn");
        return 0;
    }
    return -1;
}
