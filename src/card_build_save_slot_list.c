/* card_build_save_slot_list 0x174220: UNCHECKED (match_check.py: NO MATCH, 26 words differ, ours 206 words,
 * original 206; at each card call the card table pointer and the called function's address swap registers (ours v0
 * and v1, the original v1 and v0), and i + 1 is formed later in another register; 2026-11-20: was a forced match,
 * its two register pins dropped by the owner's rule of 2026-11-19). The forced match's notes: the name copies
 * index card_list_text (in-struct stores, so card_list_count stays in t0), the for loop sits outside the if (count
 * > 0) scan, the fill loop is for (; i < 8; i++) if (i < limit + count), the table is named directly so GCSE keeps
 * its high half in s5, the vtable and one loop value are pinned.
 * Builds the memory-card screens' list of eight entry texts (card_list_text, 39 bytes each; verified from the
 * words, roles inferred):
 * clears the table, keeps the default text (string table offset 27000: the empty slot's) in a local, asks the card for the number of saves
 * (card_list_count) and a second number (the status word divided by a vtable value, card_list_limit), and when there are saves has the card
 * scan them (card_scan); then copies each save's name (vtable +8 entry: buffer, 39, index) into the table; then fills the entries from the
 * count up to 8 (only those below count + limit) with the default text, and adds the count to the limit. Matching notes:
 * - the name copies index the table (`card_list_text[i][j++]`), so GCC knows their stores don't touch card_list_count and keeps it in a register
 *   (a `*dst++` store through a plain pointer makes it reload the count after the loop); loop.c then makes them the original's count-down pointer loops;
 * - the `nameptr` local is a matching aid (it writes no instruction of its own) that puts the name buffer's address in the original's $s4. */
#include "card_menu.h"
#include "system.h"

OWN(0x40fed0, int card_list_count);   /* screen39_input.c */
OWN(0x40fed4, int card_list_limit);   /* screen40_input.c */

/* card_get with the vtable pointer pinned to $3 (the original loads the vtable into v1 and the init function into v0; ours otherwise swaps
 * them, as in card_startup_check). nudge: the pin is set and used with no call between, so it is safe in a caller-saved register. */
static __inline__ CardObject *card_get3(void)
{
    if (!card_object) {
        CardVtable *vt;
        card_object = card_create();
        vt = card_object->vtable;
        vt->init.fn((char *)card_object + vt->init.adjust);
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
        next = i + 1;
        k = 38;
        src3 = name;
        j = 0;
        do {
            card_list_text[i][j++] = *src3++;
        } while (--k != -1);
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
