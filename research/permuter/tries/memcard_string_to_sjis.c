/* memcard_string_to_sjis: the least of decomp-permuter's try that matches the original word for word (minimise.py), where src/memcard_string_to_sjis.c had 9 words differing.
 * Not a file for src/: the permuter's formatting, macros expanded, no comments. The change it shows is made in the src file
 * by hand (research/permuter/README.md). */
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
