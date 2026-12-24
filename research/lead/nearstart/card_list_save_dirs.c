/* card_list_save_dirs 0x1af178: UNCHECKED (match_check.py: NO MATCH, 122 words differ, ours 416 words, original 418;
 * two instructions short. Four spots differ: the save path's address is kept in s1 where the original works it out
 * again, and three orders of stores; the outer loop is not optimised as a loop in the original, so it is a goto
 * here).
 * Lists the game's save directories on a card port ("BASLUS-20037*", skipping the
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

static __inline__ unsigned char to_bcd(int v)
{
    return ((v / 10) << 4) + (v % 10);
}

static __inline__ int from_bcd(int b)
{
    return b / 16 * 10 + b % 16;
}

int card_list_save_dirs(CardObject *card, int port)
{
    int result = -1;

    if (card_get_status_flags(card, port) & 4) {
        char dir_path[1023] = "/";
        char save_path[1023] = "0";
        unsigned char clock[8];
        int chdir_status;
        int list_status;
        int save_status;
        int slot;
        int save_slot;
        int tries;
        int j;
        int i;
        int count;
        char *path;
        char *root;
        McTable *table;

        card->save_count[port] = 0;
        card->corrupt_count[port] = 0;
        root = "/";
        chdir_status = -1;
        tries = card->retries;
        do {
            chdir_status = sceMcChdir(port, 0, root, 0);
            if (chdir_status >= 0)
                sceMcSync(0, 0, &chdir_status);
            tries--;
            if (chdir_status >= 0)
                break;
        } while (tries != 0);
        result = chdir_status;
        if (result < 0)
            return result;

        strcat(dir_path, card_region_prefix);
        strcat(dir_path, card_game_code);
        strcat(dir_path, "*");
        slot = card->slot;
        list_status = -1;
        tries = card->retries;
        path = dir_path;
        table = card->dirs;
        do {
            count = sceMcGetDir(port, slot, path, 0, 10, table);
            list_status = count;
            if (count >= 0) {
                sceMcSync(0, 0, &list_status);
                count = list_status;
            }
            tries--;
            if (count >= 0)
                break;
        } while (tries != 0);
        result = count;
        if (result <= 0)
            return result;
        j = 0;
        i = 0;
        if (i < count) {
            DEBUG_STUB();     /* the original pads the loop's top, as after a loop note */
next:
            {
                int prefix = strlen(card_region_prefix) + strlen(card_game_code);

                if (strcmp((char *)&card->dirs[i] + prefix + 32, card_set_name) != 0) {
                    strcpy(card->saves[port][j].name, card->dirs[i].name + prefix);
                    strcpy(save_path, card_region_prefix);
                    strcat(save_path, card_game_code);
                    strcat(save_path, card->dirs[i].name + prefix);
                    strcat(save_path, "/*");
                    save_status = -1;
                    tries = card->retries;
                    save_slot = card->slot;
                    table = card->contents;
                    do {
                        save_status = sceMcGetDir(port, save_slot, save_path, 0, 8, table);
                        if (save_status >= 0)
                            sceMcSync(0, 0, &save_status);
                        tries--;
                        if (save_status >= 0)
                            break;
                    } while (tries != 0);
                    if (save_status == 7) {
                        if (card->contents[5].size != 0) {
                            clock[0] = 0;
                            clock[1] = to_bcd(card->contents[5].create_sec);
                            clock[2] = to_bcd(card->contents[5].create_min);
                            clock[3] = to_bcd(card->contents[5].create_hour);
                            clock[4] = 0;
                            clock[5] = to_bcd(card->contents[5].create_day);
                            clock[6] = to_bcd(card->contents[5].create_month);
                            clock[7] = to_bcd(card->contents[5].create_year - 2000);
                            scf_clock_jst_to_local(clock);
                            card->contents[5].create_year = from_bcd(clock[7]) + 2000;
                            card->contents[5].create_month = from_bcd(clock[6]);
                            card->contents[5].create_day = from_bcd(clock[5]);
                            card->contents[5].create_hour = from_bcd(clock[3]);
                            card->contents[5].create_min = from_bcd(clock[2]);
                            card->contents[5].create_sec = from_bcd(clock[1]);
                        } else {
                            strcpy(card->saves[port][i].name, "CORRUPT");
                            card->saves[port][j].attr = card->contents[5].attr;
                            card->saves[port][j].status = 3;
                        }
                        card->saves[port][j].attr = card->contents[5].attr;
                        card->saves[port][j].size = card->contents[5].size;
                        card->saves[port][j].status = 1;
                        card->saves[port][j].year = card->contents[5].create_year;
                        card->saves[port][j].month = card->contents[5].create_month;
                        card->saves[port][j].day = card->contents[5].create_day;
                        card->saves[port][j].hour = card->contents[5].create_hour;
                        card->saves[port][j].minute = card->contents[5].create_min;
                        card->saves[port][j].second = card->contents[5].create_sec;
                    } else {
                        strcpy(card->saves[port][i].name, "CORRUPT");
                        card->corrupt_count[port]++;
                        card->saves[port][j].status = 3;
                        card->saves[port][j].attr = card->contents[4].attr;
                    }
                    j++;
                }
            }
            i++;
            if (i < count)
                goto next;
        }
        card->save_count[port] = j - card->corrupt_count[port];
        result = card->save_count[port];
    }
    return result;
}
