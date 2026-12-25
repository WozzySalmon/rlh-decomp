/* creature_alert 0x11c6b8: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * Raises the alarm. Stores the nearest path node toward its target as the route node, sends message 0x14 (data:
 * that node) to actors of its own kind within its alert radius (the armour record's +0x18, an int read as an
 * unsigned count and converted to a float; the node is the one nearest toward itself), then plays alert clip 0x77
 * unless its type is 0x21 or 0x23. (inferred: roles; verified: the arguments and branches) */
#include "creature_update.h"
#include "path.h"
#include "actor_update.h"

void creature_alert(Creature *creature)
{
    Actor *self = (Actor *)creature;

    creature->route_node = actor_nearest_path_node_toward(self, self);
    send_to_kind_in_radius(self, 20, (int)creature->route_node, self->kind, (float)(unsigned int)creature->armor->alarm_radius, 0);
    if (creature->type != 0x21 && creature->type != 0x23)
        creature_play_alert_clip(creature, 0x77);
}
