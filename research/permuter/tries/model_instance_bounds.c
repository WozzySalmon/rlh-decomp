/* model_instance_bounds: decomp-permuter's try (2026-11-14): 28 words differ from the original's, where src/model_instance_bounds.c has 60.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
void *model_instance_bounds(AnimState *anim, void *out_, void *clump, unsigned int class_flags)
{
  float *out = out_;
  float new_var2;
  RwBBox box;
  float new_var;
  void *frame;
  mem_layer_push(12, 0);
  if (model_box_from_atomics(clump, &box))
  {
    RwV3d *size = (RwV3d *) (out + 12);
    RwV3d *centre = (RwV3d *) (out + 4);
    size->x = box.sup.x - box.inf.x;
    size->y = box.sup.y - box.inf.y;
    size->z = box.sup.z - box.inf.z;
    new_var = box.sup.x;
    asm volatile("" : "+m"(box));
    new_var2 = box.sup.z;
    centre->x = new_var + box.inf.x;
    centre->y = box.sup.y + box.inf.y;
    centre->z = new_var2 + box.inf.z;
    centre->x *= 0.5f;
    centre->y *= 0.5f;
    centre->z *= 0.5f;
  }
  out = *((void **) (((char *) clump) + 0x04));
  if (collision_world && out)
  {
    RpWorldAddClump(collision_world, clump);
  }
  anim->playing = class_flags;
  anim->instance = 0;
  frame = anim_find_frame_by_id(anim, 17);
  if (frame)
  {
    anim->interp = rw_frame_hanim_hierarchy(frame);
  }
  else
  {
    anim->interp = 0;
  }
  RpClumpForAllAtomics(clump, (void *) anim_clone_skin_cb, anim);
  anim->playing = 0;
  mem_layer_pop(12);
  return clump;
}
