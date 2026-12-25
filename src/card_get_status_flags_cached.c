/* card_get_status_flags_cached 0x1a15d0: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 *
 * Asserts the port index (CMemCard.cpp line 483) and returns the flag word of the port and current slot without refreshing (verified: the words).
 * The export's range runs on past it: two dead words, then card_base_list_save_dirs, written below. */
#include "card.h"
#include "save.h"
#include "system.h"

unsigned int card_get_status_flags_cached(CardObject *card, int port)
{
    if (port >= card_port_count)
        __assert(memcard_source_file, 483, memcard_port_assertion);
    return card->status[port][card->slot].flags;
}

/* card_base_list_save_dirs 0x1a1648 (no export entry: the export folds it into the range above, so it is written here;
 * MATCH since 2026-12-25). The base class's version of card_list_save_dirs, and an older one (inferred): only the base
 * class's table points at it (0x3f9688 +0x14; verified), where the class the game uses has card_list_save_dirs. It lists
 * the game's save directories on a port into card->saves[port]: each one's name, and from its fifth entry the attribute,
 * size and save time (JST turned to local). It keeps no count: it returns the port's save_count, which it has set to 0
 * (verified from the words). */
int card_base_list_save_dirs(CardObject *card, int port)
{
    int result = -1;

    if (card_get_status_flags(card, port) & 4) {
        char dir_path[1023] = "/";
        char save_path[1023] = "0";
        unsigned char clock[8];      /* the console's clock record: 0, second, minute, hour, 0, day, month, year, in BCD */
        int i;
        int count;

        card->save_count[port] = 0;
        result = card_change_dir(card, port, 0, "/");
        if (result < 0)
            return result;
        strcat(dir_path, card_region_prefix);
        strcat(dir_path, card_game_code);
        strcat(dir_path, "*");
        result = card_list_dir(card, port, card->slot, dir_path, 10, card->dirs);
        count = result;
        if (result > 0) {
            for (i = 0; i < count; i++) {
                int prefix = strlen(card_region_prefix) + strlen(card_game_code);

                strcpy(card->saves[port][i].name, card->dirs[i].name + prefix);
                strcpy(save_path, card_region_prefix);
                strcat(save_path, card_game_code);
                strcat(save_path, card->dirs[i].name + prefix);
                strcat(save_path, "/*");
                if (card_list_dir(card, port, card->slot, save_path, 8, card->contents) > 0) {
                    clock[0] = 0;
                    clock[1] = to_bcd(card->contents[4].create_sec);
                    clock[2] = to_bcd(card->contents[4].create_min);
                    clock[3] = to_bcd(card->contents[4].create_hour);
                    clock[4] = 0;
                    clock[5] = to_bcd(card->contents[4].create_day);
                    clock[6] = to_bcd(card->contents[4].create_month);
                    clock[7] = to_bcd(card->contents[4].create_year - 2000);
                    scf_clock_jst_to_local(clock);
                    card->contents[4].create_year = from_bcd(clock[7]) + 2000;
                    card->contents[4].create_month = from_bcd(clock[6]);
                    card->contents[4].create_day = from_bcd(clock[5]);
                    card->contents[4].create_hour = from_bcd(clock[3]);
                    card->contents[4].create_min = from_bcd(clock[2]);
                    card->contents[4].create_sec = from_bcd(clock[1]);
                    card->saves[port][i].attr = card->contents[4].attr;
                    card->saves[port][i].size = card->contents[4].size;
                    card->saves[port][i].status = CARD_SAVE_GOOD;
                    card->saves[port][i].year = card->contents[4].create_year;
                    card->saves[port][i].month = card->contents[4].create_month;
                    card->saves[port][i].day = card->contents[4].create_day;
                    card->saves[port][i].hour = card->contents[4].create_hour;
                    card->saves[port][i].minute = card->contents[4].create_min;
                    card->saves[port][i].second = card->contents[4].create_sec;
                } else {
                    strcpy(card->saves[port][i].name, "CORRUPT");
                    card->saves[port][i].attr = card->contents[4].attr;
                    card->saves[port][i].status = CARD_SAVE_CORRUPT;
                }
            }
            result = card->save_count[port];
        } else {
            return count;
        }
    }
    return result;
}
