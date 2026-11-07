/* sound_play_descriptor 0x155858: plays a sound descriptor for an owner
 * through its sound group. First it drops finished sounds from the active
 * list (75 at most) and, with flag 4, returns the handle of a playing one
 * with the same owner and key. With a bank, a full group (max_playing) or a
 * failed chance roll refuses (0); else the group's volume offset is added
 * to the descriptor's volume (clamped -46..6) for the play. A position is
 * passed on to the sound; with flag 8 an existing entry for the handle is
 * re-owned and moved to the group, else the sound joins the active list. */
#include "sound.h"
#include "system.h"

/* ActiveSound +8 is a word here: the descriptor's key, whose high half is
 * the category (verified: stored from descriptor +4, compared with it). */
#define SLOT_KEY(s) (*(int *)((char *)(s) + 8))

int sound_play_descriptor(SoundDescriptor *desc, int a1, RwV3d *position, int owner)
{
    SoundGroupRule *rules = 0;
    unsigned int i;
    int handle;
    ActiveSound *slot;

    if (sound_bank != 0)
        rules = sound_bank->rules;
    i = 0;
    while (i < (unsigned int)active_sound_count) {
        slot = active_sounds[i];
        if (sound_handle_status(slot->handle) == 0) {
            ActiveSound *last;

            sound_slot_unlink(active_sounds[i]);
            active_sound_count = active_sound_count - 1;
            last = active_sounds[active_sound_count];
            active_sounds[active_sound_count] = active_sounds[i];
            active_sounds[i] = last;
            continue;
        }
        if ((desc->flags & 4) && slot->owner == owner && SLOT_KEY(slot) == desc->key)
            return slot->handle;
        i++;
    }
    if (rules == 0) {
        handle = sound_play(desc, a1);
    } else {
        SoundGroupRule *rule = &rules[desc->group];
        short old;
        short volume;

        if ((unsigned int)sound_groups[desc->group].count >= rule->max_playing)
            return 0;
        if (rule->chance != 0) {
            if (rule->chance < rand() % 100)
                return 0;
        }
        old = desc->volume;
        volume = old + rule->volume_offset;
        desc->volume = volume;
        if (volume < -0x2e)
            volume = -0x2e;
        else if (volume > 6)
            volume = 6;
        desc->volume = volume;
        handle = sound_play(desc, a1);
        desc->volume = old;
    }
    if (handle < 0)
        return 0;
    if (position != 0)
        sound_handle_set_param(handle, 3, position);
    if ((desc->flags & 8) && active_sound_count != 0) {
        for (i = 0; i < (unsigned int)active_sound_count;) {
            slot = active_sounds[i];
            i++;
            if (slot->handle == handle) {
                slot->owner = owner;
                if (slot->group == desc->group)
                    return handle;
                sound_slot_unlink(slot);
                sound_slot_link(slot, desc->group);
                return handle;
            }
        }
    }
    if ((unsigned int)active_sound_count < 0x4b) {
        slot = active_sounds[active_sound_count];
        active_sound_count = active_sound_count + 1;
        slot->owner = owner;
        slot->handle = handle;
        SLOT_KEY(slot) = desc->key;
        sound_slot_link(slot, desc->group);
    }
    return handle;
}
