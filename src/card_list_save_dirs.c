/* card_list_save_dirs 0x1af178: lists the game's save directories on a card port ("BASLUS-20037*", skipping the
 * "RLHSet" one) into card->saves[port]: for each, reads its contents (sceMcGetDir again) and records its
 * attribute, size, name and save time (converted from JST to local), or marks it "CORRUPT" (status 3) when the
 * contents are not the expected 7 entries. Sets the port's good and corrupt counts; returns the good count, or a
 * negative / zero listing result (verified from the disassembly). */
#include "card.h"
#include "save.h"
#include "system.h"

/* the original reaches these gp-relative: this file's own data (OWN; scripts/own_fix.py, 2026-11-21) */
OWN(0x410334, char *card_region_prefix);
OWN(0x410338, char *card_game_code);

/* 0..99 to packed BCD, and back (the card's clock) */
static unsigned char to_bcd(int v)
{
    return (unsigned char)((v / 10 << 4) + v % 10);
}

static int from_bcd(unsigned char b)
{
    return b / 16 * 10 + (b - b / 16 * 16);
}

int card_list_save_dirs(CardObject *card, int port)
{
    char dir_path[1024];
    char save_path[1024];
    unsigned char clock[8];
    int result = -1;
    int status, tries, n, i, j;

    if (!(card_get_status_flags(card, port) & 4))
        return result;
    dir_path[0] = '/';
    dir_path[1] = 0;
    memset(dir_path + 2, 0, 1021);
    save_path[0] = '0';
    save_path[1] = 0;
    memset(save_path + 2, 0, 1021);
    card->save_count[port] = 0;
    card->corrupt_count[port] = 0;
    status = -1;
    tries = card->retries;
    do {
        status = sceMcChdir(port, 0, "/", 0);
        if (status >= 0)
            sceMcSync(0, 0, &status);
    } while (status < 0 && --tries != 0);
    result = status;
    if (result < 0)
        return result;
    strcat(dir_path, card_region_prefix);
    strcat(dir_path, card_game_code);
    strcat(dir_path, "*");
    {
        int slot = card->slot;

        tries = card->retries;
        status = -1;
        do {
            status = sceMcGetDir(port, slot, dir_path, 0, 10, card);
            if (status >= 0)
                sceMcSync(0, 0, &status);
        } while (status < 0 && --tries != 0);
    }
    n = status;
    if (n <= 0)
        return n;
    j = 0;
    for (i = 0; i < n; i++) {
        int prefix_len;
        char *name;
        CardSaveInfo *info;
        int slot;

        prefix_len = strlen(card_region_prefix) + strlen(card_game_code);
        name = card->dirs[i].name + prefix_len;
        if (strcmp(name, card_set_name) == 0)
            continue;
        info = &card->saves[port][j];
        strcpy(info->name, name);
        strcpy(save_path, card_region_prefix);
        strcat(save_path, card_game_code);
        strcat(save_path, name);
        strcat(save_path, "/*");
        slot = card->slot;
        status = -1;
        tries = card->retries;
        do {
            status = sceMcGetDir(port, slot, save_path, 0, 8, &card->contents[0]);
            if (status >= 0)
                sceMcSync(0, 0, &status);
        } while (status < 0 && --tries != 0);
        if (status == 7) {
            McTable *t = &card->contents[5];

            if (t->size == 0) {
                /* the original writes the name at entry i, not j (verified) */
                memcpy(card->saves[port][i].name, "CORRUPT", 8);
                info->status = 3;
                info->attr = t->attr;
            } else {
                clock[0] = 0;
                clock[1] = to_bcd(t->create_sec);
                clock[2] = to_bcd(t->create_min);
                clock[3] = to_bcd(t->create_hour);
                clock[4] = 0;
                clock[5] = to_bcd(t->create_day);
                clock[6] = to_bcd(t->create_month);
                clock[7] = to_bcd(t->create_year - 2000);
                scf_clock_jst_to_local(clock);
                t->create_month = from_bcd(clock[6]);
                t->create_year = from_bcd(clock[7]) + 2000;
                t->create_day = from_bcd(clock[5]);
                t->create_hour = from_bcd(clock[3]);
                t->create_min = from_bcd(clock[2]);
                t->create_sec = from_bcd(clock[1]);
            }
            info->attr = t->attr;
            info->size = t->size;
            info->status = 1;
            info->year = t->create_year;
            info->month = t->create_month;
            info->day = t->create_day;
            info->hour = t->create_hour;
            info->minute = t->create_min;
            info->second = t->create_sec;
        } else {
            memcpy(card->saves[port][i].name, "CORRUPT", 8);
            info->status = 3;
            info->attr = card->contents[4].attr;
            card->corrupt_count[port]++;
        }
        j++;
    }
    result = j - card->corrupt_count[port];
    card->save_count[port] = result;
    return result;
}
