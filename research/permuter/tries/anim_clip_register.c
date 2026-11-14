/* anim_clip_register: decomp-permuter's try (2026-11-13): 10 words differ from the original's, where src/anim_clip_register.c has 42.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
void anim_clip_register(LevelRecord *record, LevelChunk *chunk)
{
  ClipEntry *entry;
  char path[112];
  void *file;
  void *stream;
  void *animation;
  int set;
  int key;
  int free_entry;
  int i;
  unsigned int mem_before;
  int clip = (*record).word[2];
  free_entry = record->word[7];
  if (!clip)
  {
    return;
  }
  set = free_entry;
  set = model_group_anim_set(set);
  key = set + (clip << 16);
  free_entry = -1;
  entry = anim_clip_registry;
  for (i = 0; i < 512; i++)
  {
    if (entry->key == key)
    {
      return;
    }
    if (free_entry == (-1))
    {
      if (entry->animation == 0)
      {
        free_entry = i;
      }
    }
    entry++;
  }

  if (clip_table_last < free_entry)
  {
    clip_table_last = free_entry;
  }
  mem_before = mem_layer_push(10, 0);
  entry = &anim_clip_registry[free_entry];
  entry->record = record;
  if (!chunk)
  {
    cdrom_path_build((const char *) record->word[0], path);
    file = anim_clip_load_file(path);
    if (file)
    {
      stream = RwStreamOpen(3, 1, file);
      entry->size = RwStreamFindChunk(stream, 27, 0, 0);
      if (entry->size)
      {
        entry->animation = RtAnimAnimationStreamRead(stream);
      }
      RwStreamClose(stream, file);
      file_free_alloc(file);
    }
  }
  else
  {
    stream = RwStreamOpen(3, 1, chunk);
    entry->size = RwStreamFindChunk(stream, 27, 0, 0);
    if (entry->size)
    {
      entry->animation = RtAnimAnimationStreamRead(stream);
    }
    RwStreamClose(stream, chunk);
  }
  animation = entry->animation;
  if (animation)
  {
    entry->key = key;
    if (set != 648)
    {
      entry->animation = anim_compress_keys(animation);
      RtAnimAnimationDestroy(animation);
    }
  }
  entry->memory = (void *) (mem_layer_pop(10) - mem_before);
}
