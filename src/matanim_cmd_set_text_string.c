/* matanim_cmd_set_text_string 0x1507a0: byte for byte the original's (match_check.py: MATCH, 2026-11-12, adopted).
 * Matanim loader command: copies the text into a new menu buffer, kept for matanim_text_draw. */
#include "matanim.h"
#include "mem.h"
#include "system.h"
#include "card.h"

void matanim_cmd_set_text_string(void *material, char *text)
{
    if (material && text) {
        mem_layer_push(0, 0);
        matanim_text = menu_alloc(strlen(text) + 1);
        memset(matanim_text, 0, strlen(text) + 1);
        mem_layer_pop(0);
        strcpy(matanim_text, text);
    }
}
