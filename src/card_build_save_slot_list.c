/* card_build_save_slot_list 0x174220: UNCHECKED (match_check.py: NO MATCH, 201 words differ, ours 204 words, original 206; the frame is 176 bytes against 208 (the original keeps the name buffer pointer and the table's high half in s4 and s5), and the card_get inlines use the other registers). Builds the memory-card screens' list of eight entry texts (card_list_text, 39 bytes each; verified from the words, roles inferred):
 * clears the table, keeps the default text (string table offset 27000: the empty slot's) in a local, asks the card for the number of saves
 * (card_list_count) and a second number (the status word divided by a vtable value, card_list_limit), and when there are saves has the card
 * scan them (card_scan) and copies each one's name (vtable +8 entry: buffer, 39, index) into the table; then fills the entries from the
 * count up to the smaller of 8 and count + limit with the default text, and adds the count to the limit. */
#include "card_menu.h"
#include "system.h"

OWN(0x40fed0, int card_list_count);   /* screen39_input.c */
OWN(0x40fed4, int card_list_limit);   /* screen40_input.c */

void card_build_save_slot_list(void)
{
    char name[39];
    char empty[39];
    char *text;
    int k;
    CardSaveEntry *entry;
    int i;
    int status;

    text = (char *)strings_res + 27000;
    memset(card_list_text, 0, 312);
    for (k = 0; k < 39; k++)
        empty[k] = text[k];
    card_get();
    card_list_count = card_object->vtable->count.fn((char *)card_object + card_object->vtable->count.adjust, 0);
    card_get();
    status = card_get_status_result(card_object, 0);
    card_get();
    entry = (CardSaveEntry *)((char *)card_object->vtable + 0x28);
    card_list_limit = status / ((int (*)(void *))entry->fn)((char *)card_object + entry->adjust);
    if (card_list_count > 0) {
        card_get();
        card_scan(card_object);
        for (i = 0; i < card_list_count; i++) {
            card_get();
            entry = (CardSaveEntry *)((char *)card_object->vtable + 8);
            ((int (*)(void *, char *, int, int, int))entry->fn)((char *)card_object + entry->adjust, name, 39, i, 0);
            for (k = 0; k < 39; k++)
                card_list_text[i][k] = name[k];
        }
    }
    i = card_list_count;
    if (i < 8) {
        for (; i < 8 && i < card_list_limit + card_list_count; i++)
            for (k = 0; k < 39; k++)
                card_list_text[i][k] = empty[k];
    }
    card_list_limit = card_list_limit + card_list_count;
}
