/* fx_static_find_instance 0x181790: the registered growth-effect record whose key is the given atomic, or 0
 * (verified). */
#include "fx_static.h"

FxStaticInstance *fx_static_find_instance(void *key)
{
    int i;

    for (i = 0; i < fx_static_count; i++) {
        if (fx_static_instances[i].key == key)
            return &fx_static_instances[i];
    }
    return 0;
}
