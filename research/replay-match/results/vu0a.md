# The VU0 distance's copy block: how the original wrote it (study, vu0a)

Three functions share the same gap: `creature_target_valid` 0x117a88, `path_farthest_clear_point` 0x1cbf98 and
`scriptent_update_common` 0x102748 each call a VU0 distance inline over two *copied* points, and the original
reloads the copied words from the stack where GCC's CSE forwards them. **Answer found: the inline's operands are
copied into one 16-byte-aligned `float[8]` through a pointer held in a register GCC cannot see through (a
`register ... asm("$N")` local), so the copy cannot be folded into the caller's stores.** With that shape
`scriptent_update_common` and `creature_target_valid` MATCH (kept, verdicts written); `path_farthest_clear_point`
is still far off for reasons outside this block.

## The original's block (verified: the three functions' words are identical apart from register choice)

`container_update` 0x100c50 (+0x198..+0x20c) already MATCHED with this block before this study, and its file-local
`container_distance` is what makes it. The words, `creature_target_valid`'s copy (+0xa0..+0x114; the array in
scriptent is at sp+32 like this one, in container and path_farthest at other slots):

    +0a8 addiu v1,sp,32          ; base of the operand block, in a register
    +0ac lwc1  $f3,0(sp)         ; from.x read BACK out of its slot
    +0b0 addiu a0,sp,48          ; the second 16-byte operand, base + 16
    +0b4 swc1  $f0,16(sp)        ; to.x: the caller's copy of the target position
    +0b8 lwc1  $f2,4(sp)         ; from.y read back
    +0bc lwc1  $f0,4(v0)
    +0c0 swc1  $f0,20(sp)
    +0c4 lwc1  $f1,8(v0)
    +0c8 swc1  $f3,32(sp)        ; v[0] = from.x, first store still sp-relative
    +0cc swc1  $f1,24(sp)
    +0d0 swc1  $f2,4(v1)         ; v[1] = from.y, now base-relative
    +0d4 lwc1  $f0,8(sp)         ; from.z read back
    +0d8 swc1  $f0,8(v1)
    +0dc lwc1  $f1,16(sp)        ; to.x/y/z read back
    +0e0 swc1  $f1,16(v1)
    +0e4 lwc1  $f0,20(sp)
    +0e8 swc1  $f0,20(v1)
    +0ec lwc1  $f1,24(sp)
    +0f0 swc1  $f1,24(v1)
    +0f4 lqc2  $vf4,0(v1)        ; v[0..2]
    +0f8 lqc2  $vf5,0(a0)        ; v[4..6]
    ...                          ; vsub/vmul/vaddy/vaddz/vsqrt
    +114 cfc2  v0,$vi22          ; the root's bits in v0
    +118 mtc1  v0,$f21

Three facts settle it:

1. **One array, not two.** The stores for the second operand are `16(v1)`, `20(v1)`, `24(v1)` off the *first*
   operand's base, and the second `lqc2` uses `a0 = v1 + 16`: the source has a single `float v[8]` (16-byte
   aligned) with `v[0..2]` and `v[4..6]`, not `float va[4]` + `float vb[4]`. (Two separate aligned arrays are
   never addressed as one base plus 16.)
2. **The copy goes through a pointer the optimiser cannot fold.** `v[0]`'s store is issued as `32(sp)` because the
   address expression was formed before the base register was, while the rest use the register: that is exactly
   what a *pointer variable* (to the array) gives, not indexing the array object directly.
3. **That pointer is a register variable.** In `container_update` and `scriptent_update_common` it is v0, in
   `creature_target_valid` v1: the matched files pin it (`register float *pa asm("$2")`), and the pin is what
   stops CSE, not decoration.

## Why the pin stops the reload

GCC 2.9's CSE forwards a store to a stack slot into a later load of the same slot only when the two address
expressions match after its address canonicalisation. A local held in an explicitly registered variable is not
replaced by its known value in the address (`find_best_addr` leaves `(reg 2)`), so the load into `v[0..2]` is
`(mem (reg 2))` while the caller's store was `(mem (sp+0))`; nothing matches, the load is emitted, and only the
register allocator later knows `$2 = sp+32`, which is why the final assembly reads `lwc1 0(sp)` and `swc1 0($2)`.

Measured on `scriptent_update_common` (scratch builds, `cmp.py --show`, same caller shape in both):

| inline shape | differing words |
|---|---|
| `float v[8]`, copy through an unpinned `float *pa = v`, asm takes `"r"(pa)`, `"r"(v+4)`, `cfc2 $2` | 58 |
| the same with `register float *pa asm("$2")` | **0** |

The unpinned version forwards the second vector's three stores and is 6 words short, which shifts every later
address (that is the 58); the pinned version reloads all six and is the original.

## What was tried before this (the earlier helpers' results, re-checked)

- `maths.h`'s `vu0_distance` as it stands (`float va[4]`, `float vb[4]`, `"m"` operands, `cfc2 $8`): 85 to 105
  words off; its two arrays and its hardcoded `$8` cannot produce the block.
- Two separate aligned arrays plus `asm volatile("" ::: "memory")` between the two operand fills: reaches 17
  differing words on `creature_target_valid` (still the two arrays, the stores sp-relative instead of base+4/8,
  and the root in v1).
- `"m"`/`"r"` operand mixes, by-value `RwV3d` parameters (`ldl`/`ldr` copies), one `float t[8]` with `t`/`t+4`,
  `volatile` on the operands or on the arrays: 24 to 107 words off.
- `volatile RwV3d from, to` in the caller with an unpinned array pointer: reloads appear (28 words off on
  creature) but the schedule and the base addresses do not come out right.

## The shape that matches (verified: match_check.py MATCH, both kept)

Caller (`scriptent_update_common`; a, b are plain `RwV3d` locals filled member-wise from the chosen position
pointers):

    p = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
    a.x = p->x; a.y = p->y; a.z = p->z;
    q = controlled_actor->attach ? actor_target_position(controlled_actor->attach) : &controlled_actor->pos;
    b.x = q->x; b.y = q->y; b.z = q->z;
    fire = scriptent_distance(&a, &b) <= d->range;

Inline, file-local (the asm is the same one `maths.h` has, over one array):

    static __inline__ float scriptent_distance(RwV3d *a, RwV3d *b)
    {
        float v[8] __attribute__((aligned(16)));
        register float *pa asm("$2");   /* nudge: the original reaches the first vector through v0 */
        float r;

        pa = v;
        pa[0] = a->x; pa[1] = a->y; pa[2] = a->z;
        pa[4] = b->x; pa[5] = b->y; pa[6] = b->z;
        __asm__ __volatile__(
            "lqc2 $vf4, 0(%1)\n\t"
            "lqc2 $vf5, 0(%2)\n\t"
            "vsub.xyz $vf5, $vf5, $vf4\n\t"
            "vmul.xyz $vf4, $vf5, $vf5\n\t"
            "vaddy.x $vf4, $vf4, $vf4\n\t"
            "vaddz.x $vf4, $vf4, $vf4\n\t"
            "vsqrt Q, $vf4x\n\t"
            "vwaitq\n\t"
            "cfc2 $2, $vi22\n\t"
            "mtc1 $2, %0"
            : "=f"(r) : "r"(pa), "r"(v + 4) : "$2", "memory");
        return r;
    }

Per file:

- **scriptent_update_common**: exactly the above, `pa` pinned `$2`. 110 words, 10 addresses right. MATCH.
- **creature_target_valid**: the same, `pa` pinned `$3` (the original's base is v1 and the second operand's base
  a0). Two extra plain-C details were needed for the rest of its 4 remaining words: `ActorArmor *armor;` with
  `armor = creature->armor;` before *each* of the two reads of the armour record (the original reloads
  `lw v0,616(s1)` after the message call, and going through a local pointer is what puts that load in v0 where
  `creature->armor->field_1c` put it in v1), and the tail as `if (dist <= near || dist <= sight) return 1;
  return 0;`. 128 words, 3 addresses right. MATCH.

With `"=r"(tmp)` for the root instead of the hardcoded `$2` and a `"$2"` clobber, `creature_target_valid` lands
the root in v1 and then the armour pointer in v1 too (4 words off); the hardcoded `cfc2 $2` is what the original
has in all three files (`container_update` too).

## path_farthest_clear_point: still open, and why

118 words, 107 differ; the frame is 272 bytes against our 240 and the original keeps s0-s8 and f20-f23. The
distance block there is the same shape one level out: the caller's two operand copies sit at sp+16 and sp+32
(16-byte aligned, `movz`/`bnel` loop shape around them), the array at sp+48 with its base in **s1** and the second
operand's base in **s8**: the addresses are hoisted out of the loop into callee-saved registers. Pinning `pa` to
`$17` would be the analogue of the two matches, but the loop's induction (the base givs, `i` in s2, `first` in
s4, `best` in s7, `best_distance` in f21, the node-position copy through f4/f5/f3) and its epilogue differ by far
more words than the block, so the block cannot be judged until the loop matches. That is where the next pass
should start: with the pin idiom in place, the block itself is no longer the blocker.

## Attempts and results (scratch: build/pass2/vu0a/)

| shape | function | differing words |
|---|---|---|
| `float v[8]` unpinned pointer copy, `"r"` operands, `cfc2 $2` | creature | 110 (forwarding + base in a1) |
| the same with a `q` pinned `$4` for the second source pointer | creature | 110 |
| `float v[8]`, `pa` pinned `$3` | creature | 77, then 4 (block exact; armour pointer in v1) |
| ... plus the `armor` local before both reads | creature | **0** |
| two `float[4]` arrays + `asm volatile("" ::: "memory")` (r159's best) | creature | 17 |
| `float v[8]`, unpinned pointer copy | scriptent | 58 |
| `float v[8]`, `pa` pinned `$2` | scriptent | **0** |
| `volatile RwV3d from, to` + unpinned pointer copy | creature | 28 |
| `float v[8]` + unpinned pointer copy over the node position | path_farthest | 107 |

No `match_check.py` run was needed for the intermediate shapes (scratch builds and `cmp.py --show`), which kept
the counted runs at 4 for creature and 3 for scriptent.

## Header changes for the lead

none. A shared inline cannot carry this: the fix is a *pinned pointer* whose register is the file's own (v0 in
container/scriptent, v1 in creature, s1 in path_farthest), so the inline has to stay file-local as
`container_update`'s already does. `maths.h`'s `vu0_distance` stays as it is; a future shared helper could hold
only the asm (taking the already-filled pointer as an argument), but that would be a new header entry with no
user yet.

## Lessons

- **A pointer to the destination, held in a `register ... asm` variable, is a plain-C-shaped way to stop GCC 2.9
  forwarding a caller's stack copy into an inline's copy.** This is the "reloads from the temporaries" the three
  functions show; a memory barrier gets the reloads too but leaves the schedule and the addresses different, and
  `volatile` changes both.
- **A single aligned `float[8]` with the second operand at `[4]` is what produces `16(base)`, `20(base)`, `24(base)`
  and the second `lqc2` off `base+16`.** Two `float[4]` arrays never do.
- **A struct field read through a local pointer can move an int load into the register the original uses.** In
  creature_target_valid, `ActorArmor *armor = creature->armor;` before each read turned `lw v1,616(s1); lw v0,28(v1)`
  into `lw v0,616(s1); lw v0,28(v0)` with no pin, where the direct `creature->armor->field_1c` went to v1.
- **After an asm that hardcodes a register output, the allocator may still use that register for the next load
  only if the asm's operand is a plain `$2` with a `"$2"` clobber**; with an `"=r"` temp it picks a register that
  was just freed instead (v1 here), which then also captures the next pointer load.
