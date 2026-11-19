/* sound_play_descriptor 0x155858: byte for byte the original's (match_check.py: MATCH, 2026-11-19).
 * Plays a sound descriptor for an owner through its sound group. First it drops finished sounds from the active
 * list (75 at most) and, with flag 4, returns the handle of a playing one with the same owner and key. With a bank,
 * a full group (max_playing) or a failed chance roll refuses (0); else the group's volume offset is added to the
 * descriptor's volume (clamped -46..6) for the play. A position is passed on to the sound; with flag 8 an existing
 * entry for the handle is re-owned and moved to the group, else the sound joins the active list (verified from the
 * words; roles inferred).
 *
 * The shape the match needed (each verified by match_check): the clean-up as an inner while inside the for loop,
 * with the owner test after it; the bank's branch first; the chance roll with rand() on the left (the original
 * reloads the chance after the call); the volume added in place and clamped in one store of a nested ?: ; a
 * pointer to the group's record; no separate count test before the flag-8 loop; one empty block (below). */
#include "sound.h"
#include "system.h"

/* The descriptor's key word: ActiveSound.key_low and .category together (verified: stored from descriptor +4,
 * compared with it). */
#define SLOT_KEY(s) (*(int *)&(s)->key_low)

OWN(0x40f9b8, int active_sound_count);

int sound_play_descriptor(SoundDescriptor *desc, int a1, RwV3d *position, int owner)
{
    SoundGroupRule *rules = 0;
    unsigned int i;
    int handle;
    ActiveSound *slot;

    if (sound_bank != 0)
        rules = sound_bank->rules;
    for (i = 0; i < (unsigned int)active_sound_count; i++) {
        while (i < (unsigned int)active_sound_count && sound_handle_status(active_sounds[i]->handle) == 0) {
            ActiveSound *last;

            sound_slot_unlink(active_sounds[i]);
            active_sound_count--;
            last = active_sounds[active_sound_count];
            active_sounds[active_sound_count] = active_sounds[i];
            active_sounds[i] = last;
        }
        if (i < (unsigned int)active_sound_count && (desc->flags & 4)) {
            slot = active_sounds[i];
            if (slot->owner == owner && SLOT_KEY(slot) == desc->key)
                return slot->handle;
        }
    }
    if (rules != 0) {
        SoundGroup *group = &sound_groups[desc->group];
        SoundGroupRule *rule = &rules[desc->group];
        short old;
        short volume;

        if ((unsigned int)group->count >= rule->max_playing)
            return 0;
        if (rule->chance != 0) {
            if (rand() % 100 > rule->chance)
                return 0;
        }
        old = desc->volume;
        desc->volume += rule->volume_offset;
        desc->volume = desc->volume < -46 ? -46 : (desc->volume < 7 ? desc->volume : 6);
        handle = sound_play(desc, a1);
        desc->volume = old;
    } else {
        handle = sound_play(desc, a1);
    }
    if (handle < 0)
        return 0;
    if (position != 0)
        sound_handle_set_param(handle, 3, position);
    if (desc->flags & 8) {
        for (i = 0; i < (unsigned int)active_sound_count;) {
            slot = active_sounds[i];
            do { } while (0);   /* nudge: an empty block; its loop notes keep the slot load ahead of i++, which gives
                                 * the original's registers (found by the permuter; it may be a compiled-out check
                                 * macro in the original: open) */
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
