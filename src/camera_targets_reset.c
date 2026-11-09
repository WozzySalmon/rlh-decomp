/* camera_targets_reset 0x193138: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Clears the camera's follow actor and its previous and current focus actors, at a level load (verified from
 * the disassembly; role inferred). */
#include "path.h"

OWN(0x410130, Actor *camera_follow_actor);   /* path.h names it */
OWN(0x41012c, Actor *camera_focus_previous);

void camera_targets_reset(void)
{
    camera_follow_actor = 0;
    camera_focus_previous = 0;
    camera_focus_actor = 0;
}
