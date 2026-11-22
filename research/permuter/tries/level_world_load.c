/* level_world_load: decomp-permuter's try (2026-11-22): 73 words differ from the original's, where src/level_world_load.c has 78.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
void level_world_load(const char *name)
{
  register int movie asm("$2");
  LevelRecord *record;
  LevelChunk chunk;
  LevelChunk extra;
  int anim_sizes[32];
  int model_sizes[1000];
  char *read_ptr;
  char *read_ptr2;
  int first_read;
  unsigned int buffer_limit;
  int step;
  int total;
  int bar_base;
  int ok;
  int i;
  int j;
  int any;
  first_read = 1;
  bar_base = level_bitmap_count + 1;
  bar_base = bar_base + (level_anim_count + level_model_count);
  total = bar_base + (level_section_count + effect_record_count);
  step = 1;
  buffer_limit = 0;
  read_ptr = 0;
  chunk.data = 0;
  chunk.size = 0;
  extra.data = 0;
  extra.size = 0;
  loading_screen_draw();
  loading_progress_draw(0, total);
  loading_progress_draw(1, total);
  movie = movie_playing;
  if (level_header->sound_bank_name)
  {
    cdrom_path_build((char *) level_header->sound_bank_name, (char *) anim_sizes);
    if (sound_load_level_bank((char *) anim_sizes) != 0)
    {
      debug_printf("[WorldDataFileLoad::SoundSystemLoadSfx]\tERROR : Unable to load %s.\n", level_header->sound_bank_name);
    }
    movie = movie_playing;
  }
  ok = 1;
  if (movie || (!level_header->texture_file))
  {
    bitmap_slots_free_all();
    RwTexDictionarySetCurrent(RwTexDictionaryCreate());
  }
  else
  {
    loading_progress_draw(2, total);
    step = 2;
    level_set_load_flag(0);
    chunk.size = stream_buffer_size_for_level(stream_file_size_lookup((char *) level_header->texture_file));
    if (chunk.size)
    {
      chunk.data = level_data_read_in_place((char *) level_header->texture_file, chunk.size);
    }
    if (texture_dictionary_load((char *) level_header->texture_file, &chunk))
    {
      ok = 0;
    }
    stream_buffer_alloc_default(chunk.size);
  }
  if (level_bitmap_records)
  {
    buffer_limit = level_data_check_buffer_size(&read_ptr, level_header->largest_chunk);
    for (i = 0; i < level_bitmap_count; i++)
    {
      step++;
      loading_progress_draw(step, total);
      if (ok && level_bitmap_records[i].word[3])
      {
        if (first_read)
        {
          first_read = 0;
          level_set_load_flag_second_arg(level_file, level_bitmap_records[i].word[3]);
        }
        level_data_read_in_place_to_ptr(level_file, &read_ptr, level_bitmap_records[i].word[4], name);
        chunk.data = read_ptr;
        chunk.size = level_bitmap_records[i].word[4];
        if (level_bitmap_records[i].word[5])
        {
          read_ptr2 = read_ptr + chunk.size;
          level_data_read_in_place_to_ptr(level_file, &read_ptr2, level_bitmap_records[i].word[4], name);
          extra.data = read_ptr2;
          extra.size = level_bitmap_records[i].word[6];
          bitmap_slot_load((char *) level_bitmap_records[i].word[0], &chunk, level_bitmap_records[i].word[1], &extra, level_bitmap_records[i].word[2], 7);
        }
        else
        {
          bitmap_slot_load((char *) level_bitmap_records[i].word[0], &chunk, level_bitmap_records[i].word[1], 0, level_bitmap_records[i].word[2], 7);
        }
      }
      else
      {
        bitmap_slot_load((char *) level_bitmap_records[i].word[0], 0, level_bitmap_records[i].word[1], 0, level_bitmap_records[i].word[2], 7);
      }
    }

  }
  else
  {
    first_read = 1;
  }
  any = 0;
  if (level_section_records)
  {
    if (!read_ptr)
    {
      buffer_limit = level_data_check_buffer_size(&read_ptr, level_header->largest_chunk);
    }
    for (i = 0; i < level_section_count; i++)
    {
      step++;
      loading_progress_draw(step, total);
      if (level_section_records[i].word[3])
      {
        if (section_slot_init_checked((char *) level_section_records[i].word[0], level_section_records[i].word[2]))
        {
          if (first_read)
          {
            first_read = 0;
            level_set_load_flag_second_arg(level_file, level_section_records[i].word[3]);
          }
          level_data_read_in_place_to_ptr(level_file, &read_ptr, level_section_records[i].word[4], name);
          chunk.size = level_section_records[i].word[4];
          chunk.data = read_ptr;
          sections_build_initial((char *) level_section_records[i].word[0], level_section_records[i].word[2], &chunk, level_section_records[i].word[8]);
        }
        else
        {
          first_read = 1;
        }
      }
      any = 1;
    }

  }
  if (!any)
  {
    sections_build_initial(0, 0, 0, 0);
  }
  camera_light_setup();
  if (level_model_records)
  {
    int next;
    int current;
    if (!read_ptr)
    {
      buffer_limit = level_data_check_buffer_size(&read_ptr, level_header->largest_chunk);
    }
    current = 0;
    i = 0;
    if (i < level_model_count)
    {
      next = 1;
      model_batch:
      if (i == 0)
      {
        model_sizes[current] = 0;
      }

      if (level_model_records[i].word[3])
      {
        if (first_read)
        {
          first_read = 0;
          level_set_load_flag_second_arg(level_file, level_model_records[i].word[3]);
        }
        asm volatile("" : : : "$6");
        model_sizes[current] += level_model_records[i].word[4];
        if (model_sizes[current] > buffer_limit)
        {
          model_sizes[current] -= level_model_records[i].word[4];
          current = next;
          next = current + 1;
          model_sizes[current] = level_model_records[i].word[4];
        }
      }
      i++;
      if (i < level_model_count)
      {
        goto model_batch;
      }
    }
    else
    {
      next = 1;
    }
    debug_printf("model blocks, count=%d, %d\n", next, level_model_count);
    j = 0;
    for (i = 0; i <= current; i++)
    {
      level_data_read_in_place_to_ptr(level_file, &read_ptr, model_sizes[i], name);
      chunk.data = read_ptr;
      if (model_sizes[i])
      {
        do
        {
          step++;
          loading_progress_draw(step, total);
          record = &level_model_records[j++];
          chunk.size = record->word[4];
          model_group_load(record, 0, &chunk);
          chunk.data += chunk.size;
          model_sizes[i] -= chunk.size;
        }
        while (model_sizes[i]);
      }
    }

  }
  if (level_anim_records)
  {
    int next;
    int current;
    if (!read_ptr)
    {
      buffer_limit = level_data_check_buffer_size(&read_ptr, level_header->largest_chunk);
    }
    current = 0;
    i = 0;
    if (i < level_anim_count)
    {
      next = 1;
      do
      {
      }
      while (0);
      anim_batch:
      if (i == 0)
      {
        anim_sizes[current] = 0;
      }

      if (level_anim_records[i].word[3])
      {
        if (first_read)
        {
          first_read = 0;
          level_set_load_flag_second_arg(level_file, level_anim_records[i].word[3]);
        }
        asm volatile("" : : : "$6");
        anim_sizes[current] += level_anim_records[i].word[4];
        if (anim_sizes[current] > buffer_limit)
        {
          anim_sizes[current] -= level_anim_records[i].word[4];
          current = next;
          next = current + 1;
          anim_sizes[current] = level_anim_records[i].word[4];
        }
      }
      i++;
      if (i < level_anim_count)
      {
        goto anim_batch;
      }
    }
    else
    {
      next = 1;
    }
    debug_printf("anim blocks, count=%d, %d\n", next, level_anim_count);
    j = 0;
    for (i = 0; i <= current; i++)
    {
      level_data_read_in_place_to_ptr(level_file, &read_ptr, anim_sizes[i], name);
      chunk.data = read_ptr;
      if (anim_sizes[i])
      {
 do { do { step++; loading_progress_draw(step, total); record = &level_anim_records[j++]; chunk.size = record->word[4]; anim_clip_register(record, &chunk); chunk.data += chunk.size; anim_sizes[i] -= chunk.size; } while (anim_sizes[i]); } while (0);
      }
    }

  }
  if (effect_records)
  {
    if (!read_ptr)
    {
      buffer_limit = level_data_check_buffer_size(&read_ptr, level_header->largest_chunk);
    }
    step++;
    loading_progress_draw(step, total);
    if (((LevelRecord *) effect_records)[0].word[3])
    {
      if (first_read)
      {
        level_set_load_flag_second_arg(level_file, ((LevelRecord *) effect_records)[0].word[3]);
      }
      level_data_read_in_place_to_ptr(level_file, &read_ptr, ((LevelRecord *) effect_records)[0].word[4], name);
      effects_init_pools(((LevelRecord *) effect_records)[0].word[13], ((LevelRecord *) effect_records)[0].word[7], ((LevelRecord *) effect_records)[0].word[8]);
      mpps_load(read_ptr);
    }
  }
  {
    int remaining;
    int bar_step = 1;
    int count;
    count = 60;
    remaining = total - step;
    if (remaining > count)
    {
      bar_step = remaining / count;
    }
    do
    {
      step += bar_step;
      loading_progress_draw(step, total);
      count--;
      if (count < 0)
      {
        count = 0;
      }
    }
    while (count != 0);
    count = 30;
    do
    {
      loading_progress_draw(total, total);
      count--;
      if (count < 0)
      {
        count = 0;
      }
    }
    while (count != 0);
  }
  debug_printf("WayPoint struct size %d\n", 32);
}
