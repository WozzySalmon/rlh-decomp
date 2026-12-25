# Both functions match

I ran the repository checker from the project root against the final files. Its output follows.

```
build/astra/a/check/movie_subtitle_draw_text_line.c: movie_subtitle_draw_text_line: MATCH (428 words, 11 addresses right)
build/astra/a/check/shadow_receivers_instance.c: shadow_receivers_instance: MATCH (161 words, 21 addresses right)
```

## movie_subtitle_draw_text_line

I wrote the left edge first in the OR and reused a long named x_field for the left edge and the font’s log2_width. Loading tbp and tbw into locals before log2_width keeps the font reads in order.

Verified in final_m/a.i.sched and final_m/a.i.lreg, pseudo 162 dies twice in block 1, at the OR and at the shift by 26. Local allocation leaves 162 for global allocation. In final_m/a.i.greg it gets v1, and instruction 152 sets a1 from v1 OR a1. The operand order is already correct before allocation. Moving the log2_width assignment ahead of the tbp and tbw reads instead assigned t3 to the left edge in a test.

## shadow_receivers_instance

I used one int named arg for the second parameter to the raster selection and both packet calls, setting it to 0, -8 and 0. The loop itself is unchanged.

Verified in final_s/a.i.cse and final_s/a.i.flow, the first comparison uses arg (121) for zero and the loop comparison uses i (120). Both use quotient 129. In final_s/a.i.combine, instruction 41 still has REG_EQUAL for i = 0. In final_s/a.i.greg the counter has 9 references over 98 instructions instead of the starting 49. The quotient has 6 over 40 and receives t4 before the counter receives t5.

## Scope

The choice of shared temporaries in the original source is inferred in both cases. All changes are plain C. I retained the supplied shadow packet macros including pcpyld and DEBUG_STUB without changes. No headers, compiler switches, repository source files or scripts changed. No commits or pushes.
