/* anim_frames_pose_to_keys: the least of decomp-permuter's try that matches the original word for word (minimise.py), where src/anim_frames_pose_to_keys.c had 8 words differing.
 * Not a file for src/: the permuter's formatting, macros expanded, no comments. The change it shows is made in the src file
 * by hand (research/permuter/README.md). */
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
