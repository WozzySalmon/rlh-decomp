/* camera_serialize 0x115880: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * Saves or loads a scene camera: its flags 5
 * and 6; with mode bit 8 also words 44, 41, 24, 8 and floats 21 and 42;
 * a camera loaded (mode bit 2) in state 1 comes back in state 3 (forced
 * re-activation). Returns the bytes used. */
#include "camera_actor.h"
#include "save.h"

int camera_serialize(CameraActor *camera, int mode, char *buffer)
{
    CameraWords *words = &camera->words;
    char *start = buffer;

    buffer += serialize_u32(&words->flag_a, buffer, mode);
    buffer += serialize_u32(&words->flag_b, buffer, mode);
    if (mode & 8) {
        buffer += serialize_u32(&words->word44, buffer, mode);
        buffer += serialize_u32(&words->word41, buffer, mode);
        buffer += serialize_u32(&words->cinematic, buffer, mode);
        buffer += serialize_u32(&words->state, buffer, mode);
        buffer += save_word(&words->blend, buffer, mode);
        buffer += save_word(&words->word42, buffer, mode);
        if ((mode & 2) && words->state == 1)
            words->state = 3;
    }
    return buffer - start;
}
