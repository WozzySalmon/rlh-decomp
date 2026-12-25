/* card_list_save_dirs 0x1af178: byte for byte the original's (match_check.py: MATCH, 2026-12-24, a plain for loop,
 * the retried card calls and the name test as inline functions, the save's status an enum).
 * Lists the game's save directories on a card port ("BASLUS-20037*", skipping the
 * "RLHSet" one) into card->saves[port]: for each, reads its contents (sceMcGetDir again) and records its
 * attribute, size, name and save time (converted from JST to local), or marks it corrupt when the contents are not the
 * expected 7 entries. Sets the port's good and corrupt counts; returns the good count, or a negative / zero listing
 * result (verified from the disassembly). The original writes "CORRUPT" over the name at the directory's number, not the
 * save's (verified: i where the other fields use j), which differ once "RLHSet" has been skipped. The
 * small inline functions are the original's own (inferred: their arguments are worked out the way this compiler does for
 * an inline call). */
#include "card.h"
#include "save.h"
#include "system.h"

/* the original reaches these gp-relative: this file's own data (OWN; scripts/own_fix.py, 2026-11-21) */
OWN(0x410334, char *card_region_prefix);
OWN(0x410338, char *card_game_code);

static __inline__ int is_set_dir(char *name)
{
    return strcmp(name, card_set_name) == 0;
}

int card_list_save_dirs(CardObject *card, int port)
{
    int result = -1;

    if (card_get_status_flags(card, port) & 4) {
        char dir_path[1023] = "/";
        char save_path[1023] = "0";
        unsigned char clock[8];      /* the console's clock record: 0, second, minute, hour, 0, day, month, year, in BCD */

        card->save_count[port] = 0;
        card->corrupt_count[port] = 0;
        result = card_change_dir(card, port, 0, "/");
        if (result < 0)
            return result;
        strcat(dir_path, card_region_prefix);
        strcat(dir_path, card_game_code);
        strcat(dir_path, "*");
        result = card_list_dir(card, port, card->slot, dir_path, 10, card->dirs);
        if (result > 0) {
            int j = 0;               /* saves recorded */
            int i;

            for (i = 0; i < result; i++) {
                int prefix = strlen(card_region_prefix) + strlen(card_game_code);

                if (!is_set_dir(card->dirs[i].name + prefix)) {
                    strcpy(card->saves[port][j].name, card->dirs[i].name + prefix);
                    strcpy(save_path, card_region_prefix);
                    strcat(save_path, card_game_code);
                    strcat(save_path, card->dirs[i].name + prefix);
                    strcat(save_path, "/*");
                    if (card_list_dir(card, port, card->slot, save_path, 8, card->contents) == 7) {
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
                            card->saves[port][j].status = CARD_SAVE_CORRUPT;
                        }
                        card->saves[port][j].attr = card->contents[5].attr;
                        card->saves[port][j].size = card->contents[5].size;
                        card->saves[port][j].status = CARD_SAVE_GOOD;
                        card->saves[port][j].year = card->contents[5].create_year;
                        card->saves[port][j].month = card->contents[5].create_month;
                        card->saves[port][j].day = card->contents[5].create_day;
                        card->saves[port][j].hour = card->contents[5].create_hour;
                        card->saves[port][j].minute = card->contents[5].create_min;
                        card->saves[port][j].second = card->contents[5].create_sec;
                    } else {
                        strcpy(card->saves[port][i].name, "CORRUPT");
                        card->saves[port][j].status = CARD_SAVE_CORRUPT;
                        card->saves[port][j].attr = card->contents[4].attr;
                        card->corrupt_count[port]++;
                    }
                    j++;
                }
            }
            card->save_count[port] = j - card->corrupt_count[port];
            result = card->save_count[port];
        }
    }
    return result;
}

/* card_save_clusters 0x1af7f8 (no export entry: the export folds it into the range above). How many clusters (1024 bytes) a
 * save takes on the card (verified: the words, and the class's table at 0x3fa350). */
int card_save_clusters(CardObject *card)
{
    return 200;
}
