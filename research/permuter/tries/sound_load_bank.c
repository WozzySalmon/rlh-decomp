/* sound_load_bank: the least of decomp-permuter's try that matches the original word for word (minimise.py), where src/sound_load_bank.c had 49 words differing.
 * Not a file for src/: the permuter's formatting, macros expanded, no comments. The change it shows is made in the src file
 * by hand (research/permuter/README.md). */
int sound_load_bank(const char *name, SfxBank *bank)
{
  SoundFileInfo info;
  SoundVoiceStatus status;
  SoundSystem *new_var;
  char message[256];
  int result;
  int fd;
  unsigned int version;
  unsigned int streams_bytes;
  unsigned int i;
  int t;
  short left;
  short right;
  sndcmd_set_master(0, 0);
  sound_rpc_flush_commands(0);
  wait_vblank();
  fd = sceOpen(name, 1);
  if (fd < 0)
  {
    return 0;
  }
  sceRead(fd, bank, 32);
  do
  {
    sceIoctl(fd, 1, &result);
  }
  while (result != 0);
  if (((unsigned int *) bank)[0] != 0x30584653)
  {
    sceClose(fd);
    return 0;
  }
  version = ((unsigned int *) bank)[1];
  if (version != 0x10008)
  {
    sprintf(message, "%s version %d.%d is outdated!\nCurrent version is %d.%d", name, version >> 16, version & 0xffff, 1, 8);
    sound_status_error_callback(message);
    sceClose(fd);
    return 0;
  }
  if (bank->samples != 0)
  {
    sound_free(bank->samples);
  }
  bank->samples = sound_malloc(bank->count << 5);
  sceRead(fd, bank->samples, bank->count << 5);
  do
  {
    sceIoctl(fd, 1, &result);
  }
  while (result != 0);
  sndcmd_free_sound_table();
  sndcmd_alloc_sound_table(bank->count);
  sndcmd_free_file_table();
  sndcmd_alloc_file_table(((SoundSetup *) (&sound_system))->stream_count);
  info.word[3] = 1;
  for (i = 0; i < ((SoundSetup *) (&sound_system))->stream_count; i++)
  {
    sndcmd_register_file_by_path(i, name, 0);
  }

  new_var = &sound_system;
  sound_get_last_file_info(&info);
  sound_rpc_flush_commands(0);
  wait_vblank();
  streams_bytes = (((SoundSetup *) new_var)->group_a_count * ((SoundSetup *) (&sound_system))->group_a_buffer) + (((SoundSetup *) new_var)->group_b_count * ((SoundSetup *) new_var)->group_b_buffer);
  for (i = 0; i < bank->count; i++)
  {
    if (!((bank->samples[i].position >> 24) & 1))
    {
      sndcmd_register_sound_spu_address(bank->samples[i].id, ((bank->samples[i].position & 0xffffff) + streams_bytes) + 0x5010);
    }
    if ((i % 200) == 0)
    {
      sound_rpc_flush_commands(0);
      wait_vblank();
    }
  }

  sound_rpc_flush_commands(0);
  wait_vblank();
  sndcmd_set_bank_spu_address(streams_bytes + 0x5010);
  sndcmd_set_file_window(0, ((unsigned int *) bank)[4], ((unsigned int *) bank)[2]);
  sound_stream_channel_start(0, 0, 0, 0, 0, 0, 0, 0, 127, 0, 0, 0);
  sound_rpc_flush_commands(0);
  wait_vblank();
  sound_voice_query_status(0, &status);
  while (status.busy)
  {
    sound_rpc_flush_commands(0);
    wait_vblank();
    sndcmd_stream_ack(sndcmd_ack_channel, 0);
    sound_voice_query_status(0, &status);
  }

  sound_rpc_flush_commands(0);
  wait_vblank();
  sceClose(fd);
  t = (int) (sound_system.master_volume * 16383.0f);
  if (((short) t) >= 0)
  {
    left = (((short) t) < 16384) ? (t) : (16383);
  }
  else
  {
    left = 0;
  }
  t = (int) (sound_system.master_volume * 16383.0f);
  if (((short) t) >= 0)
  {
    right = (((short) t) < 16384) ? (t) : (16383);
  }
  else
  {
    right = 0;
  }
  sndcmd_set_master(left, right);
  return 1;
}
