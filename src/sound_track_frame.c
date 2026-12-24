/* sound_track_frame 0x1915c8: byte for byte the original's (match_check.py: MATCH, 2026-12-24, built as C++, where
 * blocks share stack slots, since a descriptor is played by one inline helper that takes it by value, and the pick
 * starts as the count).
 * Plays the sounds a clip's track has for one frame (verified). The track is a list of
 * records (the frame, a count, that many sound descriptors) that ends with frame 0. A descriptor whose number of
 * alternatives is 0 plays; of those with the same number one is picked at random, except 7 and up in a frame with a
 * footstep. A volume replaces each one's range. For a footstep it looks up the surface under the owner (the answer
 * isn't used), and the footstep codes go to the owner as a message, with a camera shake for actor kind 0x19. */
#include "actor.h"
#include "attach.h"
#include "camera.h"
#include "gameplay.h"
#include "rand.h"
#include "sound.h"

/* the locals of sibling blocks share stack slots, as only C++ does it */
#define BUILT_AS_CXX

/* a descriptor's word at +0x10 as one of 64 bits, the way the original writes it (verified: ld, sd) */
typedef struct DescriptorWord {
    unsigned long pitch_index : 16;
    unsigned long pitch_random : 16;
    unsigned long flags_0 : 5;
    unsigned long own_range : 1;
    unsigned long flags_6 : 5;
    unsigned long falloff : 2;
    unsigned long flags_13 : 2;
    unsigned long occludes : 1;
    unsigned long flags_16 : 16;
} DescriptorWord;
#define WORD(d) ((DescriptorWord *)&(d)->pitch_index)

/* one frame's record in the track */
typedef struct TrackFrame {
    unsigned short frame;
    unsigned short count;
    SoundDescriptor sounds[1];      /* count of them */
} TrackFrame;

/* plays a copy of a track's descriptor, with the clip's own range and occlusion if it has a volume */
static __inline__ void play_track_sound(SoundDescriptor copy, void *owner, RwV3d *pos, int sound, int occludes, float volume,
    int always)
{
    if (volume != 0.0f) {
        if (always) {
            WORD(&copy)->falloff = 1;
            WORD(&copy)->own_range = 1;
        } else {
            WORD(&copy)->falloff = 0;
        }
        WORD(&copy)->occludes = occludes;
        copy.range = (int)volume;
    }
    sound_play_descriptor(&copy, (int)owner, pos, sound);
}

void sound_track_frame(void *owner, RwV3d *pos, int sound, void *track, int frame, int flag, float volume)
{
    Actor *actor = (Actor *)owner;
    unsigned char counts[10];       /* how many entries each number of alternatives has */
    TrackFrame *now;
    SoundDescriptor *one;
    unsigned int n;
    unsigned int offset;
    int codes;
    SoundDescriptor *sounds;
    unsigned int footstep;
    unsigned char group;

    if (!track || script_skip_switch)
        return;
    now = (TrackFrame *)track;
    offset = 0;
    while (now->frame && now->frame < (unsigned int)frame) {
        offset += 4 + now->count * sizeof(SoundDescriptor);
        now = (TrackFrame *)((char *)track + offset);
    }
    if (now->frame != (unsigned int)frame)
        return;

    footstep = 0;
    codes = 0;
    group = 0;
    sounds = now->sounds;
    one = sounds;
    n = now->count;
    while (n--) {
        unsigned char alternative = DESCRIPTOR_FLAGS(one)->alternative;
        int code;

        if (alternative) {
            while (group < 10)
                counts[group++] = 0;
            counts[alternative]++;
        } else if (*(unsigned short *)&one->sound) {
            play_track_sound(*one, owner, pos, sound, flag, volume, 1);
        }
        code = one->footstep_code;
        code |= codes;
        codes = code;
        footstep = (footstep | DESCRIPTOR_FLAGS(one)->footstep) != 0;
        one++;
    }

    if (footstep && actor) {
        RwV3d *place = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
        RwV3d above;
        RwV3d below;
        RwV3d from;
        RwV3d to;

        above.x = place->x;
        above.y = place->y;
        above.z = place->z;
        below.x = above.x;
        below.z = above.z;
        below.y = above.y - 2.0f;
        from.x = above.x;
        from.y = above.y;
        from.z = above.z;
        to.x = below.x;
        to.y = below.y;
        to.z = below.z;
        world_surface_under_segment(&from, &to);
    }

    while (group--) {
        int pick;

        if (footstep && group >= 7)
            continue;
        pick = counts[group];
        if (pick) {
            pick = rand_index(pick - 1);
            one = sounds;
            n = now->count;
            while (n--) {
                if (DESCRIPTOR_FLAGS(one)->alternative == group && pick-- == 0) {
                    if (*(unsigned short *)&one->sound)
                        play_track_sound(*one, owner, pos, sound, flag, volume, 0);
                    break;
                }
                one++;
            }
        }
    }

    if (codes && actor) {
        actor_send_message(actor, 0, MSG_FOOTSTEP, codes == 2, 0);
        if (ACTOR_FIELD(actor, int, 0x174) == 0x19 && codes == 3) {
            RwV3d *place = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
            RwV3d way;
            RwV3d eye;
            float x, y, z;
            float distance;         /* squared, across the ground */

            camera_eye_position(&eye, &game_camera);
            x = place->x - eye.x;
            y = place->y - eye.y;
            z = place->z - eye.z;
            way.x = x;
            way.y = y;
            way.z = z;
            distance = way.x * way.x + way.z * way.z;
            if (distance < 1.0f)
                distance = 1.0f;
            camera_shake(&game_camera, (1.0f - distance / 400.0f) * 0.05f, 0.05f, 0.1f, 0.33333334f);
        }
    }
}
