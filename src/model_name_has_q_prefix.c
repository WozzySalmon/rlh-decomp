/* model_name_has_q_prefix 0x18a498: byte for byte the original's (match_check.py: MATCH, 2026-11-12, written).
 * 1 when the object's model name starts with "q_" or "Q_", else 0 (verified from
 * the words: it keeps 'q' or 'Q', then tests whether the next byte is '_'); an object with no name is not one. */
#include "model.h"

int model_name_has_q_prefix(void *object)
{
    char *name = model_name_get(object);
    int result = 0;

    if (name != 0 && (*name == 'q' || *name == 'Q'))
        result = name[1] == '_';
    return result;
}
