/* hud_reticle_set 0x1724c8: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * Called by weapon_lock_reticle while a lock-on builds: stores the reticle's world
 * position, the update counter it was set at (hud_reticle_frame; screen00_draw projects it while it is under 2 updates old), the closed
 * fraction (f12, hud_reticle_closed; read by hud_reticle_draw) and its second float argument (f13, never read; open). Verified from the words. */
#include "weapon.h"
#include "screen.h"

OWN(0x40fe78, unsigned int hud_reticle_frame);   /* hud.h names it */
OWN(0x40fe7c, float hud_reticle_closed);         /* ui_draw.h names it */
OWN(0x40fe80, float hud_reticle_extra);          /* f13 of hud_reticle_set; nothing reads it (open) */

void hud_reticle_set(float closed, float f13, RwV3d *position)
{
    hud_reticle_position.x = position->x;
    hud_reticle_frame = update_counter;
    hud_reticle_position.y = position->y;
    hud_reticle_position.z = position->z;
    hud_reticle_closed = closed;
    hud_reticle_extra = f13;
}
