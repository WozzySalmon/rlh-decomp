/* save_vec3 0x1cc1f0: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * Saves or loads three consecutive words through
 * save_word; returns the bytes used. */
#include "save.h"

int save_vec3(void *vector, char *buffer, int mode)
{
    float *v = (float *)vector;
    char *start = buffer;

    buffer += save_word(&v[0], buffer, mode);
    buffer += save_word(&v[1], buffer, mode);
    buffer += save_word(&v[2], buffer, mode);
    return buffer - start;
}
