/* card_build_save_slot_list 0x174220: UNCHECKED (match_check.py: NO MATCH, 3 words differ, ours 206 words,
 * original 206; the loop's i + 1 is formed two instructions after the original's byte-copy setup).
 * The create path stores the just-created object to card_object before loading its vtable into a local, which
 * gives the original's vtable in v1 and init entry in v0; the name-copy loop keeps i in s0 and forms i + 1 in
 * `next` after the name's bytes are copied.
 * Builds the memory-card screens' list of eight entry texts (card_list_text, 39 bytes each; verified from the
 * words, roles inferred):
 * clears the table, keeps the default text (string table offset 27000: the empty slot's) in a local, asks the card for the number of saves
 * (card_list_count) and a second number (the status word divided by a vtable value, card_list_limit), and when there are saves has the card
 * scan them (card_scan); then copies each save's name (vtable +8 entry: buffer, 39, index) into the table; then fills the entries from the
 * count up to 8 (only those below count + limit) with the default text, and adds the count to the limit. Matching notes:
 * - the name copies index the table (`card_list_text[i][j++]`), so GCC knows their stores don't touch card_list_count and keeps it in a register
 *   (a `*dst++` store through a plain pointer makes it reload the count after the loop); loop.c then makes them the original's count-down pointer loops;
 * - the `nameptr` local is a matching aid (it writes no instruction of its own) that puts the name buffer's address in the original's $s4;
 * - `next` is assigned once per pass, after the name's bytes are copied, so the induction step keeps its own register. */
#include "card_menu.h"
#include "system.h"

OWN(0x40fed0, int card_list_count);   /* screen39_input.c */
OWN(0x40fed4, int card_list_limit);   /* screen40_input.c */

static __inline__ CardObject *card_get3(void)
{
    if (!card_object) {
        CardObject *co = card_create();
        CardVtable *vt;
        card_object = co;
        vt = co->vtable;
        vt->init.fn((char *)co + vt->init.adjust);
    }
    return card_object;
}

void card_build_save_slot_list(void)
{
    char name[39];
    char empty[39];
    char *text;
    char *dst;
    char *nameptr;
    char *src;
    char *src3;
    int k;
    CardSaveEntry *entry;
    int i;
    int status;
    int j;
    int next;

    text = (char *)strings_res + 27000;
    memset(card_list_text, 0, 312);
    for (k = 0; k < 39; k++)
        empty[k] = text[k];
    nameptr = name;
    card_get3();
    card_list_count = card_object->vtable->count.fn((char *)card_object + card_object->vtable->count.adjust, 0);
    card_get3();
    status = card_get_status_result(card_object, 0);
    card_get3();
    entry = (CardSaveEntry *)((char *)card_object->vtable + (int)&((CardVtable *)0)->free_clusters);
    card_list_limit = status / ((int (*)(void *))entry->fn)((char *)card_object + entry->adjust);
    if (card_list_count > 0)
        card_scan(card_get3());
    for (i = 0; i < card_list_count; i = next) {
        card_get3();
        entry = (CardSaveEntry *)((char *)card_object->vtable + (int)&((CardVtable *)0)->name_copy);
        ((int (*)(void *, char *, int, int, int))entry->fn)((char *)card_object + entry->adjust, nameptr, 39, i, 0);
        k = 38;
        src3 = name;
        j = 0;
        do {
            card_list_text[i][j++] = *src3++;
        } while (--k != -1);
        next = i + 1;
    }
    i = card_list_count;
    for (; i < 8; i++) {
        if (i < card_list_limit + card_list_count) {
            k = 38;
            src = empty;
            dst = card_list_text[i];
            do {
                *dst++ = *src++;
            } while (--k != -1);
        }
    }
    card_list_limit = card_list_limit + card_list_count;
}
