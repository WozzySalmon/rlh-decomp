/* anim_frames_pose_to_keys: decomp-permuter's try (2026-11-10): 0 words differ from the original's, where src/anim_frames_pose_to_keys.c has 8.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
void anim_frames_pose_to_keys(void *clump, const char *from, const char *to, void *root_frame)
{
  PoseKeysInfo info;
  void *frame;
 do { } while (0);
  info.from = from;
  frame = ((void **) clump)[1];
  info.to = to;
  info.root_frame = root_frame;
  RwFrameForAllChildren(frame, anim_frame_pose_to_keys_cb, &info);
}
