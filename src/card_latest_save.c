/* card_latest_save 0x1b0098: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * The index of the most recent of the first `count` saves of port 0, comparing the time fields (year, month, day, hour, minute, second of
 * CardSaveInfo). The original's test is a plain chain of `best < this` for each field joined by OR (it does not compare the later fields
 * only on a tie), kept as it is (verified from the words). The export's range also holds two dead words and then
 * crlhmemcard_type_info (0x1b0168), written below. */

#include "card.h"
#include "card_type_info.h"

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

/* crlhmemcard_type_info 0x1b0168 (no export entry: the export folds it into card_latest_save's range, after two
 * dead words, so match_check.py compares it at its own address). CRLHMemCard's type-information function, as
 * g++ 2.x makes it: on first use builds the base class's record, then its own, naming CMemCard as the base;
 * returns the record (verified from the words). */
CxxSiTypeInfo *crlhmemcard_type_info(void)
{
    if (!crlhmemcard_type_info_record.vtable) {
        cmemcard_type_info();
        cxx_si_type_info_ctor(&crlhmemcard_type_info_record, "11CRLHMemCard", &cmemcard_type_info_record);
    }
    return &crlhmemcard_type_info_record;
}
