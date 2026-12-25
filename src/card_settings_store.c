/* card_settings_store 0x1afff8: byte for byte the original's (match_check.py: MATCH, 2026-11-18, since reading
 * each toggle word through a pointer-typed lvalue gives its load the original's alias set).
 *
 * Fills the settings record `out` (CardSettings) from the live game: display brightness, the sound status block's
 * output mode (word at +60 of the 96-byte block sound_get_status_block fills; inferred) and master volume
 * ((float at +24 * 100 + 1) / 10, truncated to a step 0..10; inferred), the pad's control-scheme byte and
 * vibration word, and the two toggle words. The first parameter is not used (verified: the words never read a0;
 * card_write's caller passes the card object, inferred). The result is not set (no return statement). */
#include "card.h"
#include "input.h"
#include "level.h"
#include "player.h"
#include "screen.h"

int card_settings_store(CardObject *card, CardSettings *out)
{
    float status[28];    /* the sound status block (96 bytes) and the frame's other 16 bytes */
    int toggle;              /* screen05_toggle, kept in a1 as the original has it */
    int arm;                 /* player_arm_toggle, kept in a2 as the original has it */

    sound_get_status_block(status);
    out->brightness = brightness;
    out->sound_mode = ((int *)status)[15];
    out->volume = (int)((status[6] * 100.0f + 1.0f) / 10.0f);
    /* Read as a pointer-sized word (32 bits, as an int) and converted back: the value is the same, and the
     * load gets the alias set the original's has, so it is scheduled before the sound_mode store as in the
     * original. */
    toggle = (int)*(const int *const *)&screen05_toggle;
    out->subtitles = toggle;
    out->scheme = pad_ports[0].control_scheme;
    out->vibration = pad_ports[0].vibration_off;
    arm = (int)*(const int *const *)&player_arm_toggle;
    out->arm_toggle = arm;
}
