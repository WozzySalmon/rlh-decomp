/* grid.h: the actors' spatial grid at 0x33def0: 32 x 32 cells of 4 units,
 * each the head of a chain of actors (Actor.grid_next). Offsets are from
 * the disassembly (verified); meanings inferred from the port's function
 * notes. */
#ifndef GRID_H
#define GRID_H
#include "rlh.h"
#include "actor.h"

typedef struct ActorGrid {
    Actor *cells[1024];          /* +0x000 chain heads, row z * 32 + column x (verified) */
    int origin_x;                /* +0x1000 subtracted from the integer x (verified) */
    int origin_z;                /* +0x1004 subtracted from the integer z (verified) */
    int max_x;                   /* +0x1008 the largest offset used for x, before the shift by 2 (verified) */
    int max_z;                   /* +0x100c the same for z (verified) */
} ActorGrid;
extern ActorGrid actor_grid AT(0x33def0);

/* A box walk over cells (actor_grid_query_box): the next cell to look at,
 * the first cell of the current row, and one past the last cell (verified). */
typedef struct GridQuery {
    int cell;
    int row_start;
    int end;
} GridQuery;

void actor_grid_setup(ActorGrid *grid, RwV3d *box);   /* 0x1957a0: sets the grid up for the level box (camera_light_setup passes the base world section's box_min; roles inferred) */
void actor_grid_move(ActorGrid *grid, Actor *actor);                 /* 0x1958c0 */
void actor_grid_insert_new(ActorGrid *grid, Actor *actor);           /* 0x195860 */
void actor_grid_remove(ActorGrid *grid, Actor *actor);               /* 0x195958 */
Actor *actor_grid_query_box(float half, void *grid, RwV3d *centre, void *query);   /* 0x1959b8: query is a GridQuery (declared as in path.h, which another helper wrote) */
Actor *actor_grid_next(void *grid, void *query);                     /* 0x195aa0: grid is an ActorGrid, query a GridQuery */
int actor_grid_cell(ActorGrid *grid, RwV3d *position);               /* 0x195b40 */
void actor_grid_link(ActorGrid *grid, Actor *actor, int cell);       /* 0x195bb0 */

/* A collision grid cell (the port's notes: inferred): 0x2f0 bytes whose members are open; its constructor only returns it. The collision grid is one cell
 * at 0x344510 (verified: grid_init's loop runs once, stepping 0x2f0 bytes). No src file reads a member: grid_init steps the array by the cell's
 * size (cell++). */
typedef struct GridCell {
    char unknown_00[0x2f0];      /* +0x000 no function reads a member (verified: no use found) */
} GridCell;
extern GridCell collision_grid_cells[1] AT(0x344510);
GridCell *grid_cell_init(GridCell *cell);   /* 0x1a9790: static constructor of a cell, returns it (verified) */
void grid_init(void);                       /* 0x1a9818: static constructor of the collision grid cells (verified) */

#endif
