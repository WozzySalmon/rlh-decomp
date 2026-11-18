/* card_settings_store 0x1afff8: UNCHECKED (match_check.py: NO MATCH, 6 words differ, ours 39 words, original 39;
 * two
 * scheduler swaps are left: ours stores the sound_mode word at +0x54 with the screen05_toggle load pair at +0x58 and
 * +0x5c, where the original loads the pair at +0x54 and +0x58 and stores the word at +0x5c; and ours loads
 * player_arm_toggle at +0x64 and +0x68 before the word_18 store at +0x6c, where the original stores word_18 at +0x64
 * and loads the pair at +0x68 and +0x6c. Every register, every address and the rest are the original's).
 *
 * Fills the settings record `out` (CardSettings) from the live game: display brightness, the sound status block's output mode (word at +60 of the
 * 96-byte block sound_get_status_block fills; inferred) and master volume ((float at +24 * 100 + 1) / 10, truncated to a step 0..10; inferred),
 * the pad's control-scheme byte and vibration word, and the two toggle words. The first parameter is not used (verified: the words never read a0;
 * card_write's caller passes the card object, inferred). The result is not set (no return statement). */
#include "card.h"
#include "input.h"
#include "level.h"
#include "player.h"
#include "screen.h"

int card_settings_store(CardObject *card, CardSettings *out)
{
    float status[28];    /* the sound status block (96 bytes) and the frame's other 16 bytes */
    register int bright asm("$2");   /* nudge: the brightness word in v0 as the original keeps it */
    register int toggle asm("$5");   /* nudge: screen05_toggle in a1 as the original keeps it */
    register int arm asm("$6");      /* nudge: player_arm_toggle in a2 as the original keeps it */

    sound_get_status_block(status);
    bright = brightness;
    *(int *)&out->brightness = bright;   /* nudge: through an int lvalue, as the original's RTL has it: without the
                                          * in-struct flag the store is a dependence of the two global loads and
                                          * they are not hoisted above it (8 words to 6) */
    out->sound_mode = ((int *)status)[15];
    out->volume = (int)((status[6] * 100.0f + 1.0f) / 10.0f);
    toggle = screen05_toggle;
    out->word_18 = toggle;
    out->scheme = pad_ports[0].control_scheme;
    out->vibration = pad_ports[0].vibration_off;
    arm = player_arm_toggle;
    out->arm_toggle = arm;
}
