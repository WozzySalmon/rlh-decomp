/* card_write 0x1afbf8: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Writes a save called `name` on `port`: refreshes the card status, makes the directory, writes the 40-byte header file (size, version 10, the game
 * state, the settings from card_settings_store), then the "Data" file (`size` bytes of `data`), raising the card's saved progress to the game state's
 * journal chapter, and pads the card with card_pad. Returns the data bytes written when all went well, else the last negative result or the
 * failing write's result (verified from the words; the argument roles are inferred). */

#include "card.h"
#include "state.h"

int card_write(CardObject *card, char *name, int size, char *data, int port)
{
    CardSaveHeader header;
    int written = 0;
    int header_made = 0;
    int result;

    card_refresh_status(card);
    result = card_create_dir(card, name, port);
    if (result >= 0) {
        header.size = size;
        header.version = 10;
        header.level = game_state;
        card_settings_store(card, &header.settings);
        header_made = 1;
        result = card_write_file_chunked(card, &header, 40);
        card_close_handle_retry(card);
    }
    if (header_made && result == 40) {
        result = card_open_file(card, name, card_data_name, 514, port);
        if (result >= 0) {
            int chapter;

            written = card_write_file_chunked(card, data, size);
            chapter = game_state_table[game_state].journal_chapter;
            if (card->saved_progress < chapter)
                card->saved_progress = chapter;
            card_close_handle_retry(card);
        } else {
            header_made = 0;
        }
    }
    if (header_made && written > 0) {
        result = card_pad(card, name, 0);
        if (result >= 0)
            return written;
    }
    return result;
}
