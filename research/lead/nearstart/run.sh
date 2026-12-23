#!/bin/sh
# the permuter --from each near miss's best saved file, 600 s each on 8 threads, low priority
run() { nice -n 10 python3 research/permuter/permute.py run "$1" --seconds 600 -j 8 --from "$2"; }
run sound_occlusion_update build/pass2/r506/n3.c
run ingame_menu_journal_tab_draw build/nearstart/ingame_menu_journal_tab_draw.c
run player_add_inventory_item build/nearstart/player_add_inventory_item.c
run screen_quad_draw_textured build/pass2/r500/screen_quad_draw_textured.best9.c
run effect_zone_test build/pass2/r513/ez/pin4.c
run ammo_steer_to_target build/pass2/r487/ammo_best.c
run boss58_phase_attack build/pass2/r509/best_boss58_24words.c
run boss58_retreat_contact_bounce build/pass2/r512/best_28words.c
run flashes_draw build/pass2/r517/flashes_draw.best34.c
