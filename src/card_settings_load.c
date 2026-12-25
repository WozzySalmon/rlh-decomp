/* card_settings_load 0x1afef0: byte for byte the original's (match_check.py: MATCH, 2026-11-16, the vibration word
 * stored through a pointer view, so the two pad stores keep the source order).
 *
 * Applies the settings record of save number `index` (0..7) in the card object (CardSettings at card +0xc10 + index * 0x28, copied to the stack first)
 * to the live game: display brightness, sound output mode, master volume (volume / 10), the pad's control-scheme byte and vibration word,
 * the open toggle word at 0x40fd04 and player_arm_toggle (both kept as 0 or 1). An index of 8 or more resets every one to its default
 * (brightness 128, output mode 1, volume 1.0, the rest 0). All of this is verified from the words; the roles of the fields are
 * inferred (see CardSettings in card.h). The return value is not set by the original (its caller ignores it; verified: screen58_input),
 * so there is no return statement. */
#include "card.h"
#include "input.h"
#include "player.h"
#include "screen.h"
#include "sound.h"

int card_settings_load(CardObject *card, int index)
{
    CardSettings s;

    if ((unsigned int)index < 8) {
        s = *(CardSettings *)((char *)card + CARD_SETTINGS_OFFSET + index * CARD_SETTINGS_STRIDE);
        brightness = s.brightness;
        sound_set_output_mode(s.sound_mode);
        sound_set_master(s.volume / 10.0f);
        screen05_toggle = s.subtitles != 0;
        pad_ports[0].control_scheme = s.scheme;
        /* The vibration word stored through a pointer view: as an int store the
         * two pad stores are an independent pair at adjacent offsets, and
         * sched1 emits a tied pair in the reverse of its input order, which put
         * the word first; with the word's alias set no longer the int one the
         * pair keeps the source order (the value is the settings word, bit for
         * bit; batch 160). */
        *(void **)&pad_ports[0].vibration_off = (void *)(unsigned int)s.vibration;
        player_arm_toggle = s.arm_toggle != 0;
    } else {
        brightness = 128;
        sound_set_output_mode(1);
        sound_set_master(1.0f);
        screen05_toggle = 0;
        player_arm_toggle = 0;
        pad_ports[0].control_scheme = 0;
        pad_ports[0].vibration_off = 0;
    }
}
