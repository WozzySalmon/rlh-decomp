/* sound_voice_start: decomp-permuter's try (2026-11-13): 56 words differ from the original's, where src/sound_voice_start.c has 57.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
void sound_voice_start(SoundVoice *v)
{
  SfxSample *sample;
  SoundStream *st;
  unsigned int mode;
  if (v == 0)
  {
    return;
  }
  sample = sfx_sample_by_id((short) v->bits_84);
  if (sample == 0)
  {
    return;
  }
  mode = ((v->bits_84 >> 26) & 1) ^ 1;
  if ((sample->position >> 25) & 1)
  {
    st = &sound_streams[v->stream];
    sndcmd_set_file_window(v->stream, sfx_bank.data_base + (sample->position << 11), sample->length);
    sound_stream_channel_start(v->stream, st->channel, v->voice, -1, 0, 0, 0, v->pitch, mode, 0, 0, 0);
    sndcmd_cmd43_send(st->channel, 0, sound_system.stream_buffer_size >> 2);
    sndcmd_cmd44_send(st->channel2, st->channel, v->voice2, 1, 0, 0, st->buffer_base + (sound_system.stream_buffer_size >> 1));
    sndcmd_stream_request_start(st->channel);
    sndcmd_stream_request_start(st->channel2);
  }
  else
  {
    sndcmd_set_file_window(v->stream, sfx_bank.data_base + (sample->position << 11), sample->length);
    sound_stream_channel_start(v->stream, sound_streams[v->stream].channel, v->voice, v->voice2, 0, 0, 0, v->pitch, mode, 0, 0, 0);
    sndcmd_stream_request_start(sound_streams[v->stream].channel);
  }
  sample = sfx_sample_by_id((short) v->bits_84);
}
