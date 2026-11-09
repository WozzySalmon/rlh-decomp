/* sound_get_last_file_info 0x15bf78: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Copies the four words the IOP last reported about a file lookup (start sector, size, source type, file id;
 * verified: the port's note) into the caller's buffer. */
#include "sound.h"

OWN(0x40fab4, int sound_last_file_sector);   /* start sector (inferred from the port's note) */
OWN(0x40fab8, int sound_last_file_size);     /* size in bytes (inferred) */
OWN(0x40fabc, int sound_last_file_source);   /* 1 = CD, 0 = host (inferred) */
OWN(0x40fac0, int sound_last_file_id);       /* file id (inferred) */

void sound_get_last_file_info(SoundFileInfo *out)
{
    out->word[0] = sound_last_file_sector;
    out->word[1] = sound_last_file_size;
    out->word[2] = sound_last_file_source;
    out->word[3] = sound_last_file_id;
}
