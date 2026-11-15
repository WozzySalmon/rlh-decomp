/* memcard_string_to_sjis: decomp-permuter's try (2026-11-15): 0 words differ from the original's, where src/memcard_string_to_sjis.c has 9.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
void memcard_string_to_sjis(const char *text, unsigned short *out)
{
  int length;
  int i;
  register unsigned short *dst asm("$17");
  unsigned int code;
  unsigned int lo;
  i = 0;
  length = strlen(text);
  if (length > 0)
  {
    dst = out;
    do
    {
      code = memcard_ascii_to_sjis(text[i++]);
      lo = (code & 0xff) << 8;
      *(dst++) = ((code >> 8) & 0xff) | lo;
    }
    while (i < length);
  }
  out[i] = 0;
  return ((int) (&out[i])) >> 16;
}
