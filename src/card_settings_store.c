/* card_settings_store 0x1afff8: UNCHECKED (match_check.py: NO MATCH, 12 words differ, ours 39 words, original 39;
 * the two loads of the other files' words screen05_toggle and player_arm_toggle sit earlier in ours, before the
 * first two stores, and take a1/a2 in another order; every other word matches).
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

    sound_get_status_block(status);
    out->brightness = brightness;
    out->sound_mode = ((int *)status)[15];
    out->volume = (int)((status[6] * 100.0f + 1.0f) / 10.0f);
    out->word_18 = screen05_toggle;
    out->scheme = (unsigned char)pad_ports[0].unknown_1c0[0];
    out->vibration = pad_ports[0].vibration_off;
    out->arm_toggle = player_arm_toggle;
}
