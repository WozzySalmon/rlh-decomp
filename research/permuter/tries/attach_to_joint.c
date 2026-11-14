/* attach_to_joint: decomp-permuter's try (2026-11-14): 12 words differ from the original's, where src/attach_to_joint.c has 22.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
int attach_to_joint(Actor *owner, Actor *item, int joint)
{
  Attach *new_var;
  Attach *attach;
  if (anim_has_joint(owner->anim, joint) == 0)
  {
    return 0;
  }
  attach = item->attach;
 do { do { if (attach == 0) { attach_create(owner, item, 0x1, joint); *((struct Actor **) (((char *) owner) + 0x278)) = item; } else { new_var = attach; new_var->joint = joint; new_var->flags = 0x1; *((struct Actor **) (((char *) owner) + 0x278)) = item; } item->flags |= 0x40; } while (0); return 1; } while (0);
}
