/* sound_handle_status 0x160ae0: 1 while the handle refers to a live voice, else 0; -4 when the sound system is not
 * initialised.
 * It leaves a1 = the voice (0 if none; &sound_system when not initialised) and the caller oneshot_prefetch prints that register with debug_printf's "%d" without passing it, so the debug text compares it (verified): reproduced with inline assembly. */
#include "sound.h"

int sound_handle_status(int handle)
{
    SoundVoice *v;

    if (!(sound_system.flags & 1)) {
        __asm__ __volatile__("move $5, %0" : : "r"(&sound_system) : "$5");
        return -4;
    }
    v = sound_voice_of_handle(handle);
    __asm__ __volatile__("move $5, %0" : : "r"(v) : "$5");
    return v != 0;
}
