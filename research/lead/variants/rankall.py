import os,re,glob
from tryv import *
from dsw import ds
import rel
L='movie_subtitle_draw_text_line inv_quick_slots_draw emitter_run_init effect_instance_alloc goal_fire spawn_copy actor_send_message shadow_project_onto_world pad_handle_state_change bolt_spawn creature_chase_check movie_threads_start rwsky_light_pipeline_node_setup shadow_receivers_instance automap_paint bfg_make_dart_gun fx_mat_bridge goal_list_draw fx_bsp_draw_back_to_front automap_material_whiten text_draw_glyph model_create_mesh_clump fx_im3d_queue_triangle_list weapon_lob_for_creature rumble_large special_fx_table_find actors_free_deleted menu_view_init fx_pipeline_node_render weapon_message capture_copy_framebuffer broken_door_dent broken_door_make_panel water_ripple_step creature_on_hit camera_track'.split()
N=ROOT+'/research/lead/nearstart/'
J=[]
for n in L:
    t=src(n); J.append((n,'c',t)); 
    if not CXX.search(t): J.append((n,'x',as_cxx(t)))
    if os.path.exists(N+n+'.c'):
        u=open(N+n+'.c').read(); J.append((n,'nc',u)); 
        if not CXX.search(u): J.append((n,'nx',as_cxx(u)))
with ThreadPoolExecutor(24) as ex: R=list(ex.map(lambda j:(j[0],j[1],ds((j[0],j[1]),j[2])[1:]),J))
b={}
for n,k,(c,w) in R: b.setdefault(n,[]).append((c,k,w))
for n in sorted(b,key=lambda n:min(b[n])): print(n,sorted(b[n])[:4],rel.mc.instruction_counts().get(rel.syms()[0].function[n]) if 0 else '')
