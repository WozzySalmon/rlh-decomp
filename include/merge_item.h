/* merge_item.h: words only merge_items touches twice, by two kinds of access. */
#ifndef MERGE_ITEM_H
#define MERGE_ITEM_H
#include "rlh.h"

extern int journal_goals_abs AT(0x40ffc0);   /* the first of journal_goals' words, read by its address in merge_items while the same function writes it gp-relative (the original's file saw it as another file's word and its own, as cutscene_audio_index_abs; verified) */

#endif
