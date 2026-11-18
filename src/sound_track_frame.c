/* sound_track_frame 0x1915c8: plays the sounds a clip's event track has for
 * one frame. The track is a list of frame records (u16 frame, u16 count,
 * then count 0x20-byte sound descriptors), ending with frame 0; the record
 * for `frame` is found by walking. Entries with group 0 play at once (when
 * their sound word is set); entries with a group (descriptor byte +0x17)
 * are alternatives: one is picked at random per group (groups 7 and up are
 * not played when any entry has flags bit 10, the footstep case). With a
 * nonzero `volume` each descriptor's byte +0x1a is set to it. Afterwards
 * the OR of the descriptors' footstep codes (+0x1e) goes to the owner as message 0x33
 * (the camera shakes by distance for owner +0x174 == 0x19 and value 3).
 * Written from the disassembly; roles inferred. */
#include "actor.h"
#include "attach.h"
#include "camera.h"
#include "gameplay.h"
#include "rand.h"
#include "sound.h"

#define DESC_SIZE 0x20
#define DESC_GROUP(e) (((unsigned char *)&((SoundDescriptor *)(e))->flags)[3])   /* alternative group, 0 plays at once (verified) */
#define DESC_SOUND(e) (*(unsigned short *)&((SoundDescriptor *)(e))->sound)   /* unsigned: the original loads it with lhu (verified) */
#define DESC_FLAGS(e) (((SoundDescriptor *)(e))->flags)
#define DESC_FOOTSTEP(e) (((SoundDescriptor *)(e))->footstep_code)   /* ORed into the owner's message 0x33 (verified use) */

static void play_entry(char *e, void *owner, RwV3d *pos, int sound, int flag, float volume, int footstep)
{
    SoundDescriptor desc;

    desc = *(SoundDescriptor *)e;
    if (volume != 0.0f) {
        if (footstep)
            desc.flags = (((desc.flags & ~0x1800) | 0x800 | 0x20) & ~0x8000) | ((flag & 1) << 15);
        else
            desc.flags = (desc.flags & ~0x1800 & ~0x8000) | ((flag & 1) << 15);
        desc.range = (signed char)(int)volume;
    }
    sound_play_descriptor(&desc, (int)owner, pos, sound);
}

void sound_track_frame(void *owner, RwV3d *pos, int sound, void *track, int frame, int flag, float volume)
{
    unsigned char counts[16];
    unsigned short *rec;
    unsigned int found, mask;
    int off, n, i, footstep;
    unsigned char ngroups, g;
    char *entries, *e;

    if (track == 0)
        return;
    if (script_skip_switch != 0)
        return;
    rec = (unsigned short *)track;
    off = 0;
    found = rec[0];
    while (found != 0 && found < (unsigned int)frame) {
        off += 4 + rec[1] * DESC_SIZE;
        rec = (unsigned short *)((char *)track + off);
        found = rec[0];
    }
    if (found != (unsigned int)frame)
        return;

    entries = (char *)(rec + 2);
    footstep = 0;
    mask = 0;
    ngroups = 0;
    n = rec[1];
    e = entries;
    for (i = 0; i < n; i++, e += DESC_SIZE) {
        if (DESC_GROUP(e) != 0) {
            while (ngroups < 10) {
                counts[ngroups] = 0;
                ngroups = ngroups + 1;
            }
            counts[DESC_GROUP(e)]++;
        } else if (DESC_SOUND(e) != 0) {
            play_entry(e, owner, pos, sound, flag, volume, 1);
        }
        mask |= DESC_FOOTSTEP(e);
        footstep = footstep || ((DESC_FLAGS(e) >> 10) & 1);
    }
    if (footstep && owner != 0) {
        Actor *a = (Actor *)owner;
        RwV3d *p = a->attach ? actor_target_position(a->attach) : &a->pos;
        RwV3d from, to;

        from.x = p->x; from.y = p->y; from.z = p->z;
        to.x = p->x; to.y = p->y - 2.0f; to.z = p->z;
        world_surface_under_segment(&from, &to);
    }
    g = ngroups - 1;
    while (g != 0xff) {
        int pick;

        if ((footstep && g >= 7) || counts[g] == 0) {
            g = g - 1;
            continue;
        }
        pick = rand_index(counts[g] - 1);
        n = rec[1];
        e = entries;
        for (i = 0; i < n; i++, e += DESC_SIZE) {
            if (DESC_GROUP(e) == g && --pick == -1) {
                if (DESC_SOUND(e) != 0)
                    play_entry(e, owner, pos, sound, flag, volume, 0);
                break;
            }
        }
        g = g - 1;
    }
    if (mask != 0 && owner != 0) {
        Actor *a = (Actor *)owner;

        actor_send_message(a, 0, MSG_FOOTSTEP, mask == 2, 0);
        if (ACTOR_FIELD(a, int, 0x174) == 0x19 && mask == 3) {
            RwV3d eye, *p;
            float dx, dz, d2;

            p = a->attach ? actor_target_position(a->attach) : &a->pos;
            camera_eye_position(&eye, &game_camera);
            dx = p->x - eye.x;
            dz = p->z - eye.z;
            d2 = dx * dx + dz * dz;
            if (d2 < 1.0f)
                d2 = 1.0f;
            camera_shake(&game_camera, (1.0f - d2 / 400.0f) * 0.05f, 0.05f, 0.1f, 0.33333334f);
        }
    }
}
