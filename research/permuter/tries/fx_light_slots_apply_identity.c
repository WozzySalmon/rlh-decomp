/* fx_light_slots_apply_identity: the least of decomp-permuter's try that matches the original word for word (minimise.py), where src/fx_light_slots_apply_identity.c had 29 words differing.
 * Not a file for src/: the permuter's formatting, macros expanded, no comments. The change it shows is made in the src file
 * by hand (research/permuter/README.md). */
void fx_light_slots_apply_identity(void *sphere)
{
  RwMatrix m;
 do { m.right.x = (m.up.y = (m.at.z = 1.0f)); m.right.y = (m.right.z = (m.up.x = 0.0f)); m.up.z = (m.at.x = (m.at.y = 0.0f)); m.pos.x = (m.pos.y = (m.pos.z = 0.0f)); m.flags |= 0x20003; } while (0);
  fx_light_slots_apply(&m, sphere, 1.0f, 1.0f);
}
