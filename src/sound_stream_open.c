/* sound_stream_open 0x160cd8: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Claims a stream and starts streaming `sectors` sectors from `sector` (verified: disassembly; the roles of
 * the stream's two words and of the two commands' arguments are inferred). Walks every stream, and for each
 * whose flags & 5 == 4 and byte 0x11 is 0 sets flag bit 0 and remembers its index (the original does not stop at
 * the first; the last wins). -1 if none. Stores the SPU address (+0x30) and the length in bytes, sectors <<
 * 11 (+0x34) in it; -2 if the SPU address is 0. Then sets the stream SPU address, re-registers the file by
 * sector, starts the stream's channel (mode 126) and returns the stream's index. */
#include "sound.h"

int sound_stream_open(unsigned int sector, int sectors, unsigned int spu_address)
{
    unsigned int i;
    SoundStream *s;
    unsigned int bytes;
    int found = -1;

    i = 0;
    if (sound_system.stream_count != 0) {
        s = sound_streams;
        do {
            if ((s->flags & 5) == 4 && (unsigned char)s->unknown_00[0x11] == 0) {
                s->flags |= 1;
                found = i;
            }
            i++;
            s++;
        } while (i < sound_system.stream_count);
    }
    if (found == -1)
        return -1;
    bytes = sectors << 11;
    *(unsigned int *)&sound_streams[found].unknown_30[0] = spu_address;
    *(unsigned int *)&sound_streams[found].unknown_30[4] = bytes;
    if (spu_address == 0)
        return -2;
    sndcmd_set_stream_spu_address(spu_address, sectors);
    sndcmd_unregister_file(found);
    sndcmd_register_file_by_sector(found, sector, bytes, 1, 0);
    sound_stream_channel_start(found, sound_streams[found].channel, 0, 0, 0, 0, 0, 0, 126, 0, 0, 0);
    return found;
}
