/* movie_player_update 0x102360: The common script-entity update, then in game sub-mode 5 (inferred: the movie has
 * ended) clears the entity's output flag, ScriptEntData.output_set at actor +0x184. */
#include "scriptent.h"

#include "screen.h"

void movie_player_update(Actor *actor)
{
    scriptent_update_common(actor);
    if (game_sub_mode == 5)
        trigger_set(SCRIPTENT(actor)->output_set, 0);
}
