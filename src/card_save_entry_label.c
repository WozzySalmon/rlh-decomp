/* card_save_entry_label 0x1aed40: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * The save list's row text for save `index` of `port` (vtable 0x3fa350 slot 0xc; the third parameter is unused): writes the save's name
 * ("%-.19s "), then its date in the console's order (sceScfGetDateNotation: 0 year/month/day, 1 month/day/year, anything else day/month/year),
 * then its time, 24-hour or with am/pm (sceScfGetTimeNotation). Returns -1 for an index past the port's count or a status 2 entry (nothing written), else 0
 * (all verified from the words). The `case 2:` label in front of `default:` is what makes GCC order the switch's tests as the original does. */

#include "card.h"
#include "system.h"

int card_save_entry_label(CardObject *card, char *text, int unused, int index, int port)
{
    int result = -1;
    int hour, pm;

    if (index < card->save_count[port] && card->saves[port][index].status != 2) {
        sprintf(text, "%-.19s ", card->saves[port][index].name);
        switch (sceScfGetDateNotation()) {
        case 0:
            sprintf(text, "%s%4d/%.2d/%.2d ", text, card->saves[port][index].year, card->saves[port][index].month, card->saves[port][index].day);
            break;
        case 1:
            sprintf(text, "%s%.2d/%.2d/%.4d ", text, card->saves[port][index].month, card->saves[port][index].day, card->saves[port][index].year);
            break;
        case 2:
        default:
            sprintf(text, "%s%.2d/%.2d/%.4d ", text, card->saves[port][index].day, card->saves[port][index].month, card->saves[port][index].year);
            break;
        }
        if (sceScfGetTimeNotation() == 0) {
            sprintf(text, "%s%.2d:%.2d:%.2d", text, card->saves[port][index].hour, card->saves[port][index].minute, card->saves[port][index].second);
            result = 0;
        } else {
            hour = card->saves[port][index].hour;
            pm = 0;
            if (hour == 0)
                hour = 12;
            else if (hour == 12)
                pm = 1;
            else if (hour > 12) {
                hour -= 12;
                pm = 1;
            }
            sprintf(text, "%s%.2d:%.2d:%.2d%s", text, hour, card->saves[port][index].minute, card->saves[port][index].second, !pm ? "am" : "pm");
            result = 0;
        }
    }
    return result;
}
