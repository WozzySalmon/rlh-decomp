/* card_latest_save 0x1b0098: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * The index of the most recent of the first `count` saves of port 0, comparing the time fields (year, month, day, hour, minute, second of
 * CardSaveInfo). The original's test is a plain chain of `best < this` for each field joined by OR (it does not compare the later fields
 * only on a tie), kept as it is (verified from the words). The export's range runs 22 words past the function (the next routine, a static
 * initialiser): not compared. */

#include "card.h"

int card_latest_save(CardObject *card, int count)
{
    unsigned int year = 0, month = 0, day = 0, hour = 0, minute = 0, second = 0;
    int latest = 0;
    int i;

    for (i = 0; i < count; i++) {
        unsigned int y = card->saves[0][i].year;
        unsigned int mo = card->saves[0][i].month;
        unsigned int d = card->saves[0][i].day;
        unsigned int h = card->saves[0][i].hour;
        unsigned int mi = card->saves[0][i].minute;
        unsigned int s = card->saves[0][i].second;

        if (year < y || month < mo || day < d || hour < h || minute < mi || second < s) {
            year = y;
            month = mo;
            day = d;
            hour = h;
            minute = mi;
            second = s;
            latest = i;
        }
    }
    return latest;
}
