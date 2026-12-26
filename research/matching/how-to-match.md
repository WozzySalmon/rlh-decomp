# Matching the replay-checked functions: the helpers' brief (2026-11-11)

817 game functions have C that the savestate replays check: with each one swapped in, the game's memory stays the
same as the original's through real play (`scripts/swap_check.py`: SAME). But the replays run only part of each:
24% of their instructions never run, and nothing checks those. **A function that compiles to the original's exact
instructions is proven on every path.** Your job: change your batch's files until `scripts/match_check.py` says
MATCH. A strict script judges the result (`research/matching-run/gate.py`), so only a match counts.

**Only a MATCH is kept.** A file you leave not matching must go back exactly as it was (the gate fails a changed
replay-checked file that doesn't match): there is no "closer" here.

## Before you start

- Working directory: **your own tree**, the path your task names (`/root/projects/rlh/rlh-decomp/build/trees/rNNN`). It
  is a whole checkout that only you work in, and every path on this page is inside it. Never change anything in
  `/root/projects/rlh/rlh-decomp` itself. Environment for every command:
  `export RLH_DATA="/root/projects/rlh/RLH PS2/RLH - Run Like Hell (USA)" RLH_PORT=/root/projects/rlh/run_like_hell_bevy`
- Read `AGENTS.md` (the rules); then **`research/matching-run/pass2/brief.md`**: its sections "Each function",
  "What earlier batches of this pass learned", "When a header is the problem" and the rules all apply to you, with
  the differences on this page (where they differ, this page wins). Then the "Compiler rules learned" in
  `research/matching-trial/README.md`.
- Your batch: `python3 research/matching-run/gate.py batch rNNN` lists its functions as they are now; skip any it
  says already match. `research/replay-match/work.tsv` has the same rows.
- **Earlier close attempts:** `ls research/lead/nearstart2/NAME.c research/lead/keep/*keep/NAME*` (committed,
  read-only for you), and `grep -n NAME research/replay-match/results/*.md` for the best files earlier
  batches named. Measure each with the free compare before you start and begin from the closest. Those files may
  predate a behaviour fix: the current `src/NAME.c` decides what the function does.
- These files were written for the replays, not for matching: they are correct, but often written freely (other
  locals, other statement order, a helper function inlined by hand). Expect bigger changes than in pass 2. **Keep
  what the function does exactly the same**: the replays proved it on their paths.
- Make a scratch directory `build/pass2/rNNN/` and keep every scratch file there. **Never write files anywhere
  else.** Save each file before you change it: `cp src/NAME.c build/pass2/rNNN/NAME.c.orig`.

## What the first 70 batches kept finding (2026-11-12)

Check these first; each was rediscovered in many batches:

- **A store hoisted above a load it shouldn't pass, or a load moved past a store** (2026-11-16, batch r909: four
  matches): GCC 2.9 orders memory accesses by their alias set, which comes from the type the access is written
  with. A pointer field declared as `unsigned int` shares the set of the other int accesses; a pointer spelt
  `Foo *` in one place and `struct Foo *` in another gets two sets. Write the access with the type the original's
  code treats it as: `*(void **)&rec->pointer = 0;`, or load a list head through `struct ActiveSound **`
  (`mem_tracking_remove`, `message_box_set`, `particle_free`, `sound_slot_link`).
  It also decides **two independent loads that come out swapped**: the scheduler breaks the tie by how many
  instructions depend on each, and a store in the same alias set counts as one. Moving a nearby store to another
  set (r1033 inv_combine_input: `*(void **)&view->choice = 0;`, 2 words to MATCH) flips the tie; see each load's
  dependents with `-fsched-verbose-5 -dS` in the `.sched` dump.
- **Globals the original reaches gp-relative** (one `lw`/`sw`/`addiu` off `gp`, where ours builds the address with
  `lui`): the original file's own data, declared in the file with `OWN(address, declaration)`.
  `python3 scripts/own_fix.py src/NAME.c` lists the OWN lines the function needs (from the original's words, with
  the declaration copied from the header; a global reached gp-relative only in delay slots is another file's and
  stays a plain AT). In 39 of the first 56 batches this was part of the fix.
- **`int` where the original is `void`**: a function whose last call is a jump (`j`, a sibling call) and whose
  callers never read v0. `python3 scripts/void_scan.py --all | grep NAME` counts how its call sites in the original
  treat the result (dead / read / unknown). A changed return type is a header proposal. Never work around a
  header inside a .c file (a `#define` that renames its declaration while it is included): propose the header line.
- **The kind's own record at +0x168**: the original often builds that base once (`addiu sN,actor,360`) and reads
  the fields off it; write `KindData *d = (KindData *)ACTOR_DATA(actor);` (include/actor.h) and read through `d`.
  Inline per use, GCC folds each field into one offset off the actor instead.
- `sndcmd_arg` takes a `short` (the original sign-extends at every call); no cast needed at the call.
- **Compiler nudges, a last resort** (the owner, 2026-11-12): a register pin (`register int x asm("$17");`) or an
  empty `asm` statement (`asm volatile("" ::: "memory");`) writes no instruction but steers GCC. Use one only after
  the plain C shapes above have failed, and put a comment on that line or the line before it saying why
  (`/* nudge: ... */`). They are allowed, and counted (`scripts/status.py`: matches with a compiler nudge); a later
  pass tries to replace them with plain C. Pasting the original's instructions as `asm` stays banned.
- **Never pin a value that lives across a call to a caller-saved register** (`$1`-`$15`, `$24`, `$25`, `$f0`-`$f19`;
  2026-11-12, batch w24): GCC 2.9 assumes the pinned register survives the call, so the code after it reads what the
  callee left there (a `$6` pin on a pointer used after two calls built a GS register from garbage in one replay).
  Pins to `$16`-`$23` and `$f20`-`$f31` hold across calls; a caller-saved pin is safe only with no call between the
  value's set and its last use, or in a file that MATCHes (its code is then the original's).
- **A pinned register's assignment is never moved out of a loop** (2026-11-17, r1480 lead): the loop pass hoists
  only plain variables. Where the original sets a pointer once before a loop (often in the loop-entry jump's delay
  slot) and ours sets it on every pass, drop the pin and keep the pointer from folding into stack offsets with an
  empty tied asm right after its assignment (`asm("" : "=r"(p) : "0"(p));`); the loop pass hoists both.
- **Two variables pinned to the same register are one variable** (2026-11-17, r1438): writing one overwrites the
  other, and a copy between them is dropped. A pin plan where a value is still needed while another variable of
  that register is written computes a wrong result, even when the words look close (r1438's "3 words" file
  multiplied by the target's z in place of the forward z; written correctly it is 12). Before you report a near
  miss, check that no pinned value is read after another variable with the same register was written.
- **A pin does not survive a call to an inlined function** (r1550 anim_update): a `register float x asm("$fN")` passed as an argument to a `static __inline__` function is copied into the inline's own parameter, and that copy is allocated freely. To place registers inside an inlined body, pin inside the inline function itself.
- **A loop written with `goto` is not optimised as a loop** (r1540 level_world_load, 155 to 99): `for`/`while` loops get loop notes, and loop.c then strength-reduces them (a walking pointer in place of `i * size`, hoisted constants). Where the original multiplies inside the body (`mult s0,s1,60`), write `if (i < n) { label: ...; i++; if (i < n) goto label; }`. An empty `do { } while (0);` written just before a label 8-aligns it (a `sll zero,zero,0` pad) without making a loop. Use it, never `asm(".p2align 3")`: a directive pasted as asm is pasted asm (2026-11-17, shadow_receivers_instance matched both ways).
- **The second scheduler breaks a priority tie on the count of forward dependents, before source order** (r1590 boss58_fire, 2 to MATCH): of two ready instructions with equal priority, the one more instructions depend on goes first, and anti-dependences count (a later store to memory that a load may alias depends on that load). An `asm volatile("" ::: "memory")` between two stores ends the compiler's pending read list, so the second store no longer anti-depends on an earlier load; that lowers the load's count and the tie falls to source order (LUID). The fence emits nothing.
- **Spill-slot order follows pseudo numbers and GCSE's hash buckets** (r1593 shadow_project_onto_world and r1600 player_serialize, both to MATCH): reload hands out spill slots in ascending pseudo-register order, and GCSE creates the registers it adds in the bucket order of its expression hash table. The bucket depends on the pseudo numbers in the expression and on the table's size (which grows with the instruction count). So when only two spilled values have each other's stack slots, shift the numbers: unused `int` locals declared before the variable each add one pseudo (r1593 used 19 before `nodes_pushed`), and no-operand `asm volatile("");` statements each add one instruction (r1600 used 12). Neither emits code. Try counts 1 to 25, measuring each. Mark them `/* nudge: ... */`.
- **A pinned base is never hoisted out of a loop; set the pin from a plain pointer** (r1588 fire_update, 2 to MATCH): loop.c does not move the set of a hard-register variable, and an asm next to it blocks the delay-slot filler. Compute the address into a plain local (`pv = v;`), use that local where the address is read, and set the pin from it (`pa = pv;`, the pin keeping the base-relative stores). The plain pointer is hoisted into the loop's entry and can fill the entry jump's delay slot; the copy into the pin coalesces away.
- **Which free register a short-lived value gets is decided by local-alloc, from hard registers already busy** (r1618 creature_self_destruct, 2 to MATCH): local_alloc gives a value the first free hard register in the allocation order, and only hard registers that are live over the value's whole life count as busy. To push a value from a0 to a3, make a0/a1 busy over it with real work: r1618 wrote the two stores inside the call's argument list, `f(..., (x = a, y = b, buf))`, so the call's a0/a1 setup comes first in the RTL and holds those registers over the stores. A pin on a dummy only moves the value to the next free register.
- **Never reach a local through another local's address plus an offset** (r1627 scout_pod_create): `(char *)&mat + 64` to mean `&offset` relies on where the compiler puts each local, which C does not promise; it reads and writes the wrong object as soon as the layout moves. Pass each local's own address. The same goes for a file whose helper functions compute something other than the function does (r1611 swapped vector parts): before you report a best file, check that it computes the same values as src/.
- **To delay a load, tie its address, not its result** (r1589 egg_spawner_update, 2 to MATCH): an empty tied asm on a loaded value does not change the load's priority. To make the scheduler issue a load later, pass the load's base pointer through an empty tied asm whose extra input is a later value: `asm("" : "=&r"(d) : "0"(d), "f"(dy)); egg = EGG;` (EGG reads through d). A `"memory"` fence for the same job moved the register choice and cost 69 words.
- **A count bumped through a temporary** (r1526): where the original has `addiu v0,n,1` / `daddu n,v0,zero` / `sw v0,0(a3)`, write `int m = n + 1; *out_count = m; n = m;`. `*out_count = ++n`, `n++; *out_count = n` and `*out_count = n = n + 1` all give `addiu n,n,1` / `sw n`.
- **An empty asm's output must be tied to its input** (2026-11-17, boss_state_reset r1340): in `asm("" : "=f"(y) : "f"(x));` nothing says y equals x; y is whatever the output register held, and it equals x only when the allocator happens to give both one register. A file that does not match may then compute a wrong value while its words look close. Write `asm("" : "=f"(y) : "0"(x));` (the "0" ties them).
- **An empty tied asm with an extra input holds a value until that input exists** (r1503 beam_create, MATCH): `asm("" : "=r"(base) : "0"(base), "r"(beam));` makes `base` depend on `beam`, so an address add that uses `base` is scheduled after the add that makes `beam`. Use it when the original computes two addresses from one index in the other order; write the sum in the original's operand order (`slot * 800 + (int)base`).
- **An empty asm ends the scheduler's cycle** (r1504 anim_compressed_key_mul_recip, MATCH): the first scheduler issues an empty asm on no unit, and the cycle it is issued in ends there, so an instruction that should take that clock slips one cycle. Give the asm an extra input made one slot later (`asm("" : "=r"(i) : "0"(v), "f"(z));`) and it issues one cycle later, which frees the slot (`-fsched-verbose-5` shows the clocks).
- **The VU0 distance** (2026-11-13, research/replay-match/results/vu0a.md): where the original copies two points
  into stack slots and runs `lqc2`/`vsub`/`vmul`/`vaddy`/`vaddz`/`vsqrt`/`cfc2`, it uses **one** 16-byte-aligned
  `float v[8]` (the second point at `v[4..6]`, so its stores are `16(base)`..`24(base)`), filled **through a pointer
  pinned to a register** (`register float *pa asm("$2"); pa = v; pa[0] = a->x; ...`, the register the original's
  stores use). The pin stops GCC's CSE from forwarding the caller's copies, so the six words are reloaded as in the
  original. The root comes back through a hardcoded `cfc2 $2` with a `"$2"` clobber. Write it as a file-local
  inline (see `src/scriptent_update_common.c`); `maths.h`'s `vu0_distance` stays as it is (other files match with
  it). The pin's register differs per file.
- **A square root as one `sqrt.s` plus one NaN-test fallback block** (2026-11-14, batch r615, `matrix_to_quat`
  matched with it; verified) is `sqrtf(x)` written directly. `fpu_sqrt` puts two `sqrt.s` in the code. Batch r588
  found the same in `actor_segment_iterate`, and `body_collide_walls` may need it too.
- **Two `return 0` guards in a row may be one `||` test** (2026-11-14, batch r726, `platform_keep_inside` matched with it;
  verified: worth 154 words there). The original then has one shared return-0 block. A block the original schedules
  as all loads, then the arithmetic, then all stores wants its operands read into locals first.
- **A `memset` the original calls (a real `jal memset`)** may need its target passed through a pointer local
  (2026-11-14, batch r743, `hud_minigame_draw`: `unsigned char *black_colour = black.c; memset(black_colour, ...)`,
  worth 139 words; verified). Given the array directly, cc1 expands a short memset into stores.
- **Two identical switch cases that the original keeps apart** get merged by cc1 (the function comes out short and
  every later word shifts). An empty `asm volatile("" ::: "memory");` inside one of them stops the merge and emits no
  code (2026-11-14, batch r756, `screen02_input`: 103 to 8 words; verified). A shared tail the cases `goto` may
  belong inside the switch body, after the last case, not after the switch.
- **A colour argument masked with a 64-bit 0xffffffff** (`addiu v0,zero,-1; dsrl32 v0,v0,0; and` before a call, after a
  4-byte copy and `lw`) is a 4-byte struct passed by value, even when the callee's own code (and our header) take a
  word. Keep the header and call through a cast at that call site: `typedef struct { unsigned char c[4]; } Rgba4;`
  in the .c file and `((void (*)(..., Rgba4, ...))explosion_spawn)(...)`. Verified 2026-11-14, batch r803
  (`weapon_shot_trail`: the exact words for `explosion_spawn` and `beam_create`). The callers of `explosion_spawn`
  (`vermin_explode`, `creature_self_destruct`, `creature_death_blast`, `ammo_detonate`, `egg_sack_burst`) need it.
- Two identical `store; return` tails, and a branch lands on the wrong one: GCC's delay-slot pass merges
  identical blocks and keeps the earlier one. Write the store once and `goto` it from the other arm; the pass
  then copies the store into that jump's delay slot as the original has it (verified: r788, player_change_state).
- The `mfc1`/`pexew`/`ppacw` float quad (fx_*_render, *_bridge): pin the four values to `$f0`-`$f3`, the two
  products to `$f5`/`$f4` (reused for the second pair), the factors to `$f6`/`$f7`, and the GPR pair to `$2`/`$3`,
  all in one block with no call inside; write the second pair's products in reverse order (a before c). That
  gives the original's 13 words, registers included (verified: r815, fx_pipeline_node_render +0x4f8; the code
  and the vector quad's load order are in research/replay-match/results/r815.md, Lessons).
- **The owner, 2026-11-15:** in this float-quad pack block only (the 13 colour/vector pack sites), the four
  `mul.s` may go inside the block's asm with the `mfc1`/`pexew`/`ppacw`, as one asm block, because the
  original's own source evidently was one (the same registers and load order at every site; with the `mul.s`
  in C the four `lbu`/`mtc1`/`cvt.s.w` groups can't come out in the original's order: rpack1). Everywhere else,
  pasting the original's instructions as asm stays banned.
- The original `jal`s and then returns through one shared epilogue, where ours ends `call(); return;` with a
  tail call (`j`) and a full epilogue of its own: a local array the code takes the address of turns tail calls
  off for the whole function (r808, player_aim_and_fire: with the original's `float tmp[6]`, one epilogue and
  the original's frame, 417 to 367 words).
- One stack slot in the original holds several variables of different types, one after another: named locals
  never share a slot with this compiler, but the locals of an inlined `static __inline__` function are freed
  after each inlining and reused. So such a body is a chain of file-local inline helpers, often with by-value
  vector arguments (r807, prop_beam_update, probes in its results).
- A hole in the original's frame that no word reads or writes is a local the source declared and never
  used. GCC drops an unreferenced local, so keep its slot with `static __inline__ void reserved_block(float *b)
  { (void)b; }` called as `reserved_block(pad);` (skill match-ps2-stack-layout-gcc29, step 5). A plain
  `asm("" : : "m"(pad))` also keeps it but costs two words.
- A struct parameter passed by value: EE GCC 2.9 copies it into the callee's frame, even when it is `const` and
  only read. If the original reads it in place through `a0` (with no frame, or no copy), declare a pointer
  and let the callers pass `&arg`: they already hand over a copy's address, so they keep their words. That is
  a header proposal (r830, cnd_combine: 49 to 509 words, MATCH, its seven callers unchanged).
- A file-local helper that the original has no `jal` to is inlined: make it `static __inline__` (EE GCC 2.9
  inlines only those; plain `static` stays a call). Found again and again on 2026-11-15 (r780, r819, r828, r832,
  r847, r853: body_pair_push_vector went 450 to 600 of its 676 words on this alone). An `abs.s` in the
  original is `__builtin_fabsf(x)`.
- Matrix rows and vectors copied as `lwc1 x; lwc1 y; swc1 x; swc1 y; lwc1 z; swc1 z` (or three loads then
  three stores) come from a file-local `static __inline__` copy helper, not from statements in the caller: look
  for a matching function in the same original file that already has one and use its exact form
  (r957 vermin_state_dive: MATCH; r963 player_chase_run: 150 to 99 with `player_weapon_attach`'s helper).
  Pass the helper the field's own address (`copy(&actor->right, &m.right)`), not a pointer variable that holds
  it: through a variable the scheduler moves one row's loads past another row's stores (r1042 prop_update:
  43 to MATCH on this alone).
- A `bnel`/`beql` whose delay slot holds the first instruction of the taken arm: write that statement as the
  first line of the arm, not before the test. Loaded before the branch, it fills a plain delay slot and the
  branch stays `bne` (r1138 actor_body_shape: 1 word to MATCH). An empty `asm volatile` between a statement and
  the branch after it keeps that statement out of the branch's delay slot.
  A `bnel` whose slot holds an instruction from a **shared** target (a common `return 0`), where ours fills the same
  instruction into a plain `bne`: the filler annuls only when the register it sets is live on the fall-through.
  Keep it live there with an empty asm on the fall-through path: `if (tenth) { int r = call(...); if (r) return 0;
  asm volatile("" : : "r"(r)); }` (r1142 creature_chase_check: 1 word to MATCH).
- The original copies a value into an argument register (`move a0,s0`) before a call, where ours reuses the
  register it is already in, or the reverse: an empty asm that clobbers the argument register just before the
  call, `asm volatile("" ::: "$4");`, writes no instruction and makes GCC load it again (r1144 creature_ambush_run:
  40 words to MATCH).
- A short copy (a vector, a few fields) whose loads land in another order than the original's, or on the wrong side
  of the epilogue's `ld ra`: write the copy as a file-local `static __inline__` helper. Inlining keeps it one block,
  so the scheduler places its loads as the original's did (r1145 actor_start_idle: 16 words to MATCH).
- One store issued a slot early or late among stores of the same type: store it through a pointer type,
  `*(void **)&r->field = (void *)v;` (same bits). It gets its own alias set, so it no longer heads the chain of
  dependent stores, and the scheduler ranks it as the original did. Then try the statement orders again
  (r1148 container_take: 2 words; r1150 muzzle_light_template: 15 words; both to MATCH).
- A constant or a symbol address built at the wrong place. `buffer + 0x12` is one constant to cc1, so it can be
  rebuilt late; `i = 0x12; q = i + buffer;` keeps the original's `addiu` pair (r1160 save_card_name: 3 words to
  MATCH). A two-part constant (`lui` + `ori`) whose halves sit apart in the original: split it, `hi = 0x20000;`
  early and `bits = hi | 3;` where the original has the `ori` (r1159 particle_pipeline_submit: 3 words to MATCH).
- A `beql` to a loop's `next` whose slot holds a store the fall-through path doesn't do (`skipped = last`): put
  that store in its own block just before the `next:` label and branch to it (`if (last == excluded) goto skip;`
  ... `skip: skipped = last; next: ...`). Reorg copies the store into the slot, aims the branch at `next` and
  drops the block. Placing the block after the return leaves it in (lead, path_first_link: 1 word to MATCH).
- A vector copy whose stores and reloads swap pairs: write the one store that must stay early through a volatile
  pointer (`*(volatile float *)&v->y = z.y;`) and read the reload that must come late the same way
  (`*(volatile float *)&z.z`). Same words read and written, so behaviour is unchanged (r1163
  creature_message_turn: 11 words to MATCH). Two zero stores `a = 0; b = 0;` can come out as b then a: write
  them in the other order (r1197 vermin_state_dying).
- A loop bound kept in a local (`k = n - 1; for (...; i < k; ...)`) where the original hoists it itself: write it
  inline, `i < g->count - 1`. The loop pass then gives the bound its own register in the preheader (a
  `daddu` copy), which also changed the register pair and turned a `bne` into the original's `bnel` (r1243
  swarm_member_free: 8 words to MATCH).
- One expression that GCC keeps as one RTL insn (a sign extension `(int)(signed char)c` as `sll` then `sra`)
  where the original puts another instruction between its two halves: write the halves as two statements with an
  identity asm between them, `t = c << 24; asm("" : "=r"(t) : "0"(t)); t = t >> 24;` (r1302
  cutscene_parse_subtitle: 3 words to MATCH). Two more small fixes from today: a store written through a
  `void **` to give it its own alias set (r1298 corona_init, 2 to MATCH); a pinned base pointer to fix a store
  order (r1300 automap_material_whiten, 2 to MATCH).
- A branch whose delay slot the original fills with the first instruction of the branch's target (and then jumps
  one word past it), where ours leaves a `nop`: look for a `volatile` read of that value. The delay-slot filler never
  copies a volatile load, so `x = *(volatile float *)&s.f` blocks it; read it plainly (r1330
  actor_segment_query: 4 words to MATCH by dropping one such `volatile`). The same holds the other way: add a
  volatile read only where the original leaves that slot empty.
- A load that the original hoists out of a loop past stores (or places after a loop's entry test), where ours
  keeps it in the loop or before the test: the field may have its own alias set in the original, an enum, pointer
  or float field where our header says `int`. Test with a cast of that one read (`*(enum e *)&p->f`,
  `*(void **)&p->f`) in scratch, then propose the header change (r1387 tweaker_set_creature_stat: 2 words to
  MATCH with `TweakerCommand.type` as an enum).
- Two independent instructions in swapped order (a scheduler tie): the scheduler takes the one with the longer chain
  after it, then the one earlier in the source. An empty tied asm on a value, `asm("" : "=&r"(x) : "0"(x));` (or
  `"=&f"`/`"0"` for a float), emits nothing but adds one step to that value's chain, so it raises the priority of the
  instruction that makes x by one; two in a row raise it by two. Put them on the value the original makes first
  (r1389 decal_draw: 4 words to MATCH this way; `-fsched-verbose-5` on a scratch build prints each instruction's
  priority). Between two stores of equal priority, the scheduler prefers the one whose stored register is not used
  again (r1394).
  The first scheduler's full tie order (r1469): priority, then register weight (registers the instruction sets,
  minus those that die there: an instruction whose result's only use is the next one, or that ends a value, wins),
  then the dependence on the last scheduled instruction, then source order. A local that dies at its use
  (`len = end - start;` written before the code it must precede, and used in each place) gives its instruction
  weight 0 and an earlier place.
- An empty `asm volatile` is a fence for the scheduler: nothing moves across it, so a load written before one stays
  before it. A load that ends up in a branch's delay slot when the original has it earlier was taken there by the
  delay-slot filler, after the scheduler; read it through a volatile pointer, `x = *(T * volatile *)&global;`, and
  the filler leaves it where the scheduler put it (r1218 world_section_at_fn: 2 words to MATCH; `-dR
  -fsched-verbose-5` on a scratch build shows the second scheduler's order, before the delay slots are filled).
- A loop whose entry test the original makes once, as a guard (`beqz count` then the body), where ours tests twice
  or puts a different statement in the guard's delay slot: write the guard in C and the loop as a `do { } while`
  inside it, `if (count != 0) { e = table; do { ... } while (++n < count); }`. A `for` inside an `if` keeps its
  own entry test, which jump.c doesn't merge (r1139 player_choose_idle_clip: 2 words to MATCH, and every pin the
  earlier tries needed went away).
- A `switch` with a jump table: EE GCC 2.9 lays the case bodies out in source order, so read the table's
  targets, sort the cases by target address, and write the cases in that order (bodies unchanged). In
  player_message (r862) that one rewrite was worth 450 words.
- Two blocks that compile to the same words, where the original keeps both: this cc1 merges them after
  reload (cross-jumping, no option turns it off; it runs after the second scheduling pass, only the delay-slot
  filler after it). An `asm volatile("" ::: "memory");` just before one block's last insn emits nothing but
  stops the merge (r1137 collision_circle_rect_push: 2 words to MATCH). Two labels at one address do not.
- Control flow shape is the usual rest: one shared `return` (`goto out`, `break`) where the original has one
  epilogue, a `switch` where it has a compare tree, cases and if/else arms in the original's block order.
- A 128-bit (`mode(TI)`) zero stored in a loop is a two-register group to reload: it takes two consecutive
  free registers, so its value can never sit in `v0` while `v1` is live. A hard-register pin
  (`register u128 z asm("$2")`) is one register, but cse folds a constant set inside a loop into the store.
  An empty `asm` inside a short loop makes cc1 emit the backward branch in `.set noreorder` and the game's
  assembler refuses it ("problematic short loop for Emotion Engine"); it also drops the loop's padding `nop`.
  Don't use empty asms inside a short loop (r1629 emitter_run_init, 150 tries).
- When the original reuses one stack area for two sets of locals whose lives don't overlap, put them in a
  local `union { struct {...} first; struct {...} later; }`: the overlap is then fixed, and each local keeps its
  own address for the calls (r1640 scout_pod_create: 165 to 68 words). Never pass another local's address plus
  an offset instead.
- A load the original has in a branch's delay slot: write it in C before the branch's test. The delay-slot
  filler takes an insn from before the branch, never from the block after it (r1622 mpeg_timestamp_queue_pop:
  the tail load moved before `if (head0 > 0)`, 6 words to MATCH).
- A file that matches word for word only with a header line `include/` lacks (a scratch header copy through
  RLH_INCLUDE): match_check then calls its addresses unresolved, so it is not a MATCH, but report it plainly
  with the header line in your results' "Header changes for the lead". The lead can add it (r1644
  text_layout_lines matched that way).
- `match_check.py --show` can print `ours N-1, target N` for a file of the right length when it ends `jr ra`/`nop`
  (it trims a trailing zero word). Trust the plain verdict's `ours N, original N`, not --show's count (r1641).
- Before a soft-float call the compiler makes (`dpmul` and the like), `asm volatile("" ::: "$4");` just before
  the expression moves the `a0` set-up ahead of the call and leaves `a1` in the delay slot (r1645). A load
  held back by a true dependence on an `int` store can issue first when read through another type with its
  own alias set, `(unsigned int)*(void **)&header->count` (r1645; a clean-up item if it is kept).
- When the original addresses two small vectors off one base register (`16(s3)` for the second one's first
  field), declare them as one local array, `float v[8]` with the first vector at v[0..2] and the second at
  v[4..6], and store through `float *vp = v;` (r1649 automap_locks_draw: the 240-byte frame back, legally).
- A value the original spills to a 16-byte-aligned slot is a plain local that reload spills, not a `volatile` one
  (GCC gives a volatile local a packed 4-byte slot). To keep `(a + K) + b` from being reassociated into
  `(b + a) + K`, put `a + K` in a block-local first (r1653 movie_subtitle_font_load: 50 to 2 words, no nudge).
- A spill store reload puts right after a value's definition: move the definition later in the C (after a call
  it doesn't depend on), so the store's LUID comes after the insns the original issues first (r1672
  movie_subtitle_font_load: 2 words to MATCH by moving one assignment after a printf).
- The first scheduler raises an insn's priority to the block's maximum when it is a register birth (the
  register's only set, `REG_N_SETS == 1`, and live before it: `birthing_insn_p` in `adjust_priority`). One
  `asm volatile("" : "=r"(x) : "0"(x));` on that pinned variable anywhere later gives it a second set and turns
  the boost off (r1667 render_engine_init: 2 words to MATCH; placed at the function's end so nothing else moves).
  Read the `.sched` dump's priorities before guessing at the tie rule.
- A square root: plain `sqrtf(x)` compiles to the original's `sqrt.s` plus the libm call for a NaN; the
  `fpu_sqrt` helper in system.h can come out with a different length (r1677 particle_missile_exhaust: switching
  to `sqrtf` fixed a 4-word length gap). Try both.
- Never view a record as an array of another type (`((RwV3d *)&m)[1]`): an RwMatrix row is 16 bytes (a word after
  each RwV3d), so the index lands on another field. Write the field (`((RwMatrix *)p)->up.x` keeps one base
  register). r1674's best file wrote the matrix's flags word this way and changed what the function computes.

- **A constant the original computes at run time came from a variable** (r1678 iris_door_build_mesh, 361 to 49): where our C has a constant (150, 120) and the original computes it from a register (a multiply or shift of a loop counter), the source used a variable that holds that value there, such as a loop counter after its loop ends (`ring * 30` with `ring` 5 after `for (ring = 0; ring < 5; ring++)`). Write the expression on that variable; check the variable's value at that point so the result stays the same.

- **The birth boost is the first scheduler's only; a call's delay slot is reorg's choice** (r1682 fx_assign_nearest_lights_to_bounds, still 6): `birthing_insn_p` returns 0 once reload is done, so r1667's lever never changes the second scheduler's order. The insn that fills a `jal`'s delay slot is the one just before the call when reorg runs (`prev_nonnote_insn`); if loop.c hoisted a constant there, the second scheduler cannot move it past the call, so change what loop.c hoists (or where the constant is born), not the scheduler. In the second scheduler a store going ahead of an independent arithmetic insn with a higher priority is clock readiness (latency), not priority.

- **When the original lays a record over dead locals, write one union over all of them** (r1692 bfg_glow): the original built a 64-byte matrix at sp+16, over its dead 64-byte pose (sp+0) and the first 16 bytes of its dead copy (sp+64). `(RwMatrix *)&pose.up` gives the same words but writes 16 bytes past `pose`, which C does not allow; a union of `{ pose; copy; }` with `{ pos; pad; mat; }` gives the same frame and the same words in valid C. A union over the first local alone is 80 bytes and moves every later slot.

- **An array element's field as element 0's field plus index x size keeps one base register** (r1657 shield_flash, MATCH): `SHIELD_FLASH_SLOT(effect, slot)->c` makes cc1 add the array's offset to a slot pointer; the original kept the record's base and added each field's whole offset to it. `*(float *)((char *)&SHIELD_FLASH_SLOT(effect, 0)->c + slot * sizeof(ShieldFlashSlot))` gives the original's words with every field named; never write the offsets as raw numbers. Store order in the original's order then decides which address lands in which register.

- **Volatile reads and writes keep a copy's load, load, store, store order** (r1669 swarm_orbit, 12 to MATCH): the first scheduler hoists each component's load above the store before it, and that order sets local-alloc's registers. Reading and writing every copied field through `*(volatile float *)&...` keeps the source order (a dependence holds between two volatile accesses), with the same fields and values; write each row as two loads into locals, their two stores, then the z pair. A `"memory"` fence there gave the same order but also held the epilogue's restores back (27 words).

- **At equal priority the first scheduler sorts by register weight, then by source position** (r1681 explosion_puff_cloud_start, read with gdb at `rank_for_schedule`): a store whose value's register dies there frees a register, so stores of `zero` and of values still live elsewhere weigh differently (there the `sw zero` stores weighed 1 and the rate stores 0, so the rates always went first); the second scheduler ignores weight and keeps the first's order. To move a store, change whether its value is still live after it (a later real use), not its priority. Tied asms on a memory slot or a float are deleted before the first scheduler and add no dependent; `asm volatile` adds one but fences everything.

- **Global-alloc's order is floor_log2(refs) x refs / live length; an input-only asm adds references** (r1699 iris_door_build_mesh, 49 to 33): two counters held each other's registers; `-dg` lists the allocation order by that fractional priority. One `asm volatile("" : : "r"(ring), "r"(ring), ...)` with up to ten inputs (no outputs, no code) raised `ring`'s count past the other counter's and swapped them back to the original's registers. Also check whether the original reuses one variable for two loops (the same register in both): there it was the inner loop's `point` counting the frame ring too.

- **Two arms that call the same function with different arguments are often one call in the original** (r1707 bfg_glow, 144 to MATCH): when ours is longer than the original and two arms each end in the same call, write the arms to choose the argument (`if (x) src = a; else src = b;`) and make the call once after them. Count the original's `jal`s to the function first.
- **Vector maths goes through whole-vector inline helpers** (2026-12-23, 33 functions, 1 to 499 words to MATCH): write
  `if (a->attach) copy_vec3(&v, &path_point_position(a->attach)->at); else copy_vec3(&v, &a->forward);` with a plain
  `static __inline__` copy (x, y, z in order), not a pointer and an x chosen in the arms: GCC merges the y and z tails
  itself, x lands in `$f1`, and the copy is read back from the stack. The same for add, subtract, scale and negate. Two
  forms of each are worth trying: storing each result at once, or reading all three into floats first (negate and
  subtract usually want the second). `research/lead/variants/` tries many versions at once.
- **The original's VU0 scratch buffer is volatile, inside an inline helper** (2026-12-23; `maths.h`:
  `vec3_normalize_inline`, `vec3_length_inline`, `vec3_distance_inline`, with the evidence beside them). Call them;
  don't lay a buffer out by hand. It explains the "dead store the original keeps" (swarm_*, boss58_fire) and the y and
  z that go through a register while x goes to the slot. 12 functions matched with it, 2 to 255 words off before.
- **Read the frame as scopes.** An inline helper's locals are one piece of stack, given back when it returns; a later
  helper or a later block's locals take it (a later helper only if the piece is big enough). **Sibling blocks' own
  locals share slots in C++ and not in C** (tested 2026-12-23 with this release's cc1 and cc1plus: the same function
  takes 48 bytes as C++ and 80 as C), and the original's do share. So in C, where the original gives two scopes one
  slot, use an inline helper, or one variable for both, and say so. boss_move_toward_target (116 to MATCH) and
  boss58_phase_hide (255 to MATCH) came from drawing up the slots in order this way.
- **The original was compiled as C++** (inferred, 2026-12-23): the slot sharing above, and `wave_draw`, 132 words off as
  C, matches unchanged as C++; 192 of 200 matching files picked at random match that way too. A function that matches
  only as C++ gets the line `#define BUILT_AS_CXX` after its comment (the owner's decision, 2026-12-23; `include/rlh.h`):
  every script then builds it with cc1plus. Try both on a function whose frame has sibling scopes in one slot.
- **The original's vectors are 16 bytes** (inferred, 2026-12-23): x, y, z and an unused word, as the actor's fields are
  spaced. It shows as a last vector that finds no free slot in C++: a freed 12-byte local gives back 12 bytes, not 16.
  Declare the locals `PaddedVec` (`{ RwV3d v; float unused; }`): platform_update went from 37 words to MATCH with it.
- **An inline helper's frame has a base register, set where the helper starts.** An address built before the code that
  seems to need it (screen22_draw's s2, before the position is looked up) says how early the helper begins, so what
  comes after it is inside the helper. A helper that starts one statement earlier took that function from 37 to MATCH.
- **`o = v x k + w` has temporaries of its own**: the product in one vector, sometimes the sum in another, then a copy.
- **Colours and vectors go to some functions by value** (2026-12-23; `explosion_spawn`, `beam_create`). It shows at the
  call: a 4-byte colour copied to a fresh 16-byte slot (`lwl`/`lwr`/`swl`/`swr`), loaded with `lw` and masked with
  `and tN,tN,0xffffffff`; a vector copied to a slot whose address is the argument, and sometimes a second copy with
  `ld`/`sd` (a struct assignment of a `PaddedVec` declared `__attribute__((aligned(16)))`). Declare the colour as
  `RwRGBA` in the prototype and pass the variable; keep vectors as pointers and write each copy as a local of the block
  round the call. The colour constants are then globals the game builds the address of: `extern RwRGBA x AT_ABS(...)`.
- **The order the registers of a call are set in gives the parameters' order.** A pointer, then a float, then a pointer
  means they alternate (`beam_create(start, start_width, end, end_width, ...)`). Pass 2's rule holds: change the header
  only when every matched caller and the definition still match, and say which function shows it.
- **What a freed stack slot can hold** (2026-12-23, read in the compiler with gdb: `research/lead/variants/slots.py`):
  a slot keeps the size asked for (4 for a colour, 12 for an `RwV3d`) though it takes 16 bytes of frame. Freed
  neighbours merge and their *asked* sizes add up, so a region with colours in it holds fewer vectors than it looks. A
  small object put in a bigger freed slot keeps the slot's size. An inline helper's locals are one piece: when the
  original has two vectors in old slots and the VU0 buffer in a new one, the vectors are the block's own locals with
  `vec3_distance_inline` after them, not a helper that holds all three. Where the original skips a slot, an unused
  block-local (12 or 16 bytes) at that point stands for a temporary the compiler dropped: say so beside it.
- **Read the colour's bytes as the original does:** `c.blue = tint; c.green = (tint & 0xff00) >> 8; c.red = tint >> 16;`
  gives `lbu`, `lbu` and `lw`/`srl`; other spellings give other loads.
- **A stack vector whose x is read through a pointer (`lwc1 f,0(sN)`, not `16(sp)`) went into an inline helper that
  starts before a branch** (ammo_detonate, 86 words to MATCH from there; weapon_projectile_first_update): the helper's
  parameter is set before its own `if (a->attach)`, so the read after the branch goes through it. Put the attach test
  and the maths in one helper (`point_behind(&to, &from, actor, k)`) in place of a pointer variable.
- **`x = c < 127 ? c * 2 : 255` with `* 2`, not `<< 1`**: the byte is then read again in the arm, as the original does.
- **A pointer the original keeps canonical is used again later** (creature_death_spawn, 6 words to MATCH): a struct
  copy tested and counted from `s2` where ours used the fresh copy of it. cse keeps the older register only when its
  last use comes later, so look for a natural later use of the same variable (`own = ACTOR_DATA(copy);
  own->link = ...;`, the same pointer turned to the new actor). A dead store that gives the same words is a trick.
- **A constant loaded before the field it is or-ed into is an inline helper's parameter** (egg_sack_burst):
  `set_flag(h, 0x10000000)` sets the parameter first, then reads the flags.
- **Lead with statement order in a sweep.** Hashing the compiler's output first (`tryv.py`'s `cc`) makes 700 orders
  of six statements a few seconds' work, since most give the same code.
- **Take the actor as the parameter gives it** (weapon_area_fire): `Actor *a = &weapon->actor;` makes a second register
  for one pointer, and the global pass then no longer sees that `a->attach` was read before. Write `weapon->actor.attach`.
- **When only the numbers of two spill slots, or two registers of hoisted addresses, are swapped, count statements**
  (weapon_area_fire, 4 words to MATCH): the global pass numbers its registers by a hash whose table size is half the
  instruction count, so one statement more or less anywhere turns the order. `if (alt) x = a; else x = b;` is one more
  than `x = alt ? a : b;`. `gdb` on `compute_expr_hash_table` prints the size (`expr_hash_table_size`).
- **RenderWare's macros are `do { } while (0)`** (RwMatrixSetIdentity): the scheduler doesn't move code across them.
  Where the original keeps a block of stores apart from what follows, write the macro's shape.
- **Compare by the aligned count, not the in-place count, while the length is off** (`research/lead/variants/al.py`):
  one missing instruction makes hundreds of words "differ".
- **Store a pointer, or read a word, when a load passes a store of the same type in the original** (ammo_message,
  weapon_projectile_first_update): `*(void **)&a->field = (void *)2;`. See the note on alias sets below.
- **A clamp whose test loads the height first** (`lwc1 h` in the branch's delay slot) has the height in a variable set
  before the `if` (fire_update, vermin_explode).
- **The VU0 helpers' asm names no `"memory"` clobber** (2026-12-23, `maths.h`, `boss.h`): the volatile buffer makes one
  unneeded, and all 161 matched files that use them still match without it. With one, loads the original keeps across a
  distance are read again (camera_follow_probe, 420 words to MATCH). Leave it out of a file's own VU0 asm too.
- **A helper called several times in a row sits in a block of its own each time** (`{ v3_rotate(...); }`): its frame is
  given back at the block's end, so the calls share one piece of stack (matrix_multiply, frame 416 to 176, MATCH; then
  actor_joint_world_position and actor_spawn_gib_burst).
- **`(flags & M) == V` read with a 64-bit load that waits for the store before it is a test of bitfields**
  (body_collide_walls): GCC merges `!f->moved || f->a || f->b` into one load that may alias anything. A plain
  `*(long *)` read passes the store.
- **A vector whose y is read back from the stack after an `if` was copied in both arms** (body_collide_walls): the
  copy's tail is merged afterwards, and the compiler no longer knows y. With `? :` for the pointer it does.
- **A constant loaded before calls that come long before its use is a variable set there** (explosion_update: 0.5 and
  1/120), and a division the compiler could have turned into a multiplication has a variable (`(float)count`) below.
- **Two results that share a saved register, with the operand in another, are one variable set twice**
  (explosion_update: the curve position of both sets of curves).
- **Values have types of their own, and the order of loads and stores shows it** (2026-12-24: creature_message,
  creature_update, boss5a_update, creature_on_hit). GCC lets a load pass a store only when their types can't overlap: two
  `int`s keep their order, an `int` and a pointer (or an `enum`, or a pointer to another type) don't. When a load sits
  before a store that comes earlier in the C, give one of the two fields a type of its own (`enum`, `void *`); when it
  waits, both are the same type. The scheduler's dump (`cc1plus -dR`, `variants/gdump.py NAME:TAG R`) prints each
  memory's type number, and `REG_DEP_ANTI`/`OUTPUT` lines name the pairs it keeps in order.
- **A second saved register holding a copy of the data block's address (`move s6,s2` at the top) is that address worked
  out again in one case** (`ACTOR_DATA(actor)` in the case itself): GCC finds the repeat and saves it. A second variable
  at the top is folded into the first (creature_message).
- **A switch with a jump table but three cases, or a tree of tests one value too deep, has cases that only `break`**
  (creature_message, creature_update). States with the top bit set are compared unsigned: `switch ((unsigned int)...)`.
- **Cases that fall into the next one explain blocks that seem to be there twice** (npc_update).
- **`abs.s` can be `__builtin_fabsf`** and not the asm helper: the asm one can't move as freely (boss57_melee_phase).
- **`do { } while (0)` in a macro aligns the code after it** (stray nops); plain `{ }` does not (boss5a_update).
- **A constant loaded right where it is used, after calls, while others are loaded early, is a variable set before the
  calls** that got no register (creature_on_hit's 5.0; a `0` that isn't folded).
- **Gaps between the stack slots show what was one inline function**: its locals come as one piece. A copy, a gap, then a
  copy with the VU0 buffer behind it is `distance_to(&a, &b)`, which copies only the second point (creature_on_hit).
- **A 4-byte colour copied with lwl/swl and masked with a 64-bit -1 is a struct passed by value.**
- **What a called function returns (`void` or `int`) changes the registers after it** (game_init 4 to 0,
  render_engine_init 11 to 6; `variants/rett.py`).
- **The last-written copy of three floats with the wrong two registers: read all three into locals, then store**
  (camera_apply's look point).
- **Reach a record in one way only** (`w->actor.x` everywhere, no `self = &w->actor`): GCC then reuses its loads
  (weapon_message). `if (check) { ... } return 0;` puts the shared `return 0` last (creature_sight).
- **An empty loop of N passes at the top is C++ setting up an array of N parts** (camera_follow_probe, inferred):
  `for (n = 4; n != -1; n--) ;`.
- **Try the float parameter in every place of a call when `mov.s $f12` sits among the pointer moves**
  (`variants/porder.py`; actor_spawn_gibs, send_to_kind_in_radius): the float registers don't show its place.
- **Fewer locals.** Reading `actor->anim->state` or the data block's field afresh each time matched where a local
  copy didn't (player_aim_and_fire, npc_remote_input). `variants/mut.py` tries this and other small edits by itself.
- **`x &= 0xffffffbf` is `lui` / `ori`, `x &= ~0x40` is `addiu -65`** (player_aim_and_fire).
- **A variable's starting value that is overwritten counts as a statement** in the hash that orders spill slots
  (body_collide_walls, 4 words to MATCH with `int hit = 0`): use it last, say so in the file. `variants/cuid.py` counts.
- **Some fields are enums** (weapon_spawn_projectile: hit kind, mode flags): an enum has an alias set of its own, so an
  int load may pass its store. `variants/tym.py` and `tyg.py` retype one access at a time (lock_marker_set, cct_setup).
- **An instruction in a call's delay slot runs before the call** (r1700 level_world_load, a behaviour fix): a `movn s3,zero,v0` in the slot of `jal B` tests the result of the call before B, not B's. When the original's words disagree with src/ on which call a test reads, say so in your results; the lead fixes the C (for a function the replays never reach) and the words then match.
- **A scheduler priority is the insn's own cost plus the largest of its dependents' priorities** (r1709 weapon_muzzle_fx, 2 words to MATCH): a `div.s` (cost 6) outranks a `mul.s` (cost 3) feeding the same chain, so the division can never be pushed later by lowering it; raise the other insn instead. One plain tied copy after a product (`asm("" : "=f"(x) : "0"(x));`) adds a dependent and raises the product by one, without code. Take tied copies off values whose order is already right, or they move too.
- **To hold a load back until another value exists, give an empty asm the load's memory as a tied output and that value as an extra input** (r1723 actor_move_to_side_of_target, 5 words to MATCH): `asm("" : "=m"(t.x) : "0"(t.x), "f"(px));` before `tx = t.x;` keeps the load after `px` is computed. Use it only on the function's own locals; it emits nothing and leaves the value as it was. Several identity copies can share one asm (`"=f"(a), "=f"(b) : "0"(a), "1"(b)`), which places them differently from separate asms.
- **A return constant set early in the original comes from an empty asm whose output is tied to the constant** (r1734 actor_matrix_look_along, 39 words to MATCH): `int ret; asm("" : "=r"(ret) : "0"(1));` where the original sets it, then `return ret;`. An input-only asm on the constant (`asm volatile("" : : "r"(1));`) emits an extra `li` instead.
- **A constant the compiler rematerializes at its use cannot be moved by priority; make it an insn of its own** (r1731 automap_label_draw, 12 to 2 words): a call argument like `180.0f` or `2` is rebuilt next to the call, so tied copies do nothing; assigning it to a variable pinned to the argument register (`register float ang asm("$f12"); ang = half_turn;`) where the original sets it gives an insn the scheduler can place. A non-volatile `asm("" ::: "$6")` orders only what uses that register, unlike a volatile fence.
- **An extra `move` of a global's high half before a loop comes from a `while` whose test reads the array** (r1744 formation_free_slot, 6 words to MATCH): jump.c copies the exit test in front of a `while`/`for` loop and marks its registers as loop-test registers; cse's `cse_set_around_loop` then copies the high half in the entry block. A `for (;;)` with the read and a `break` in the body never gives that copy, and a pointer local gives `addiu` of the whole address instead.
- **A tied memory output on a local also raises a store, and a read-modify-write split into a local moves its load** (r1748 ammo_message, 8 to 4 words): after `muzzle.x = fx;`, `asm("" : "=m"(muzzle.x) : "0"(muzzle.x), "r"(fl));` places the store before the code that makes `fl`; `actor->flags |= 0x2000000;` written as `fl = actor->flags; fl |= ...; ... actor->flags = fl;` lets the load and the store be placed apart. Check every argument: a lower count that skips the original's argument reload in a delay slot is not a match (r1748's 3-word file changed `item_message`'s sender).
- **An 8-byte alignment `nop` the original has before a label comes from a `do { ... } while (0)`** (r1743 rwsky_light_pipeline_node_setup, 70 to 9 words): GCC aligns the loop's labels, and where the block ends decides which label gets the pad. Wrap only the arm that ends where the original's pad is (`if (frame != 0) do { ... } while (0); else ...`); around a whole `if`/`else` it lands in the wrong place.
- **A delay slot the original fills from past a register copy means reorg knew the register already held that value** (r1772 ammo_message, 2 words to MATCH): the original's `beq` skipped `daddu a0,s1,zero` at its target and took the next insn, because a0 already held the actor on the only path in. Ours reloaded it. A block-local `register Actor *pa0 asm("$4"); pa0 = actor;` used as an extra input of a tied asm before the test keeps a0 live as that value, and reorg then skips the copy. Look for this when the target differs by one insn and the slot holds a copy of an argument register.
- **A statement-order hill climb on the free build is worth running before nudge work on a long block** (r1760 explosion_debris_particles, 97 to 72 words over about 9000 free builds): permute independent statements (keeping each value's reads before its writes), build, keep any order that lowers the count. Each conversion (`mtc1`/`cvt.s.w`) waits for its own integer register, so only moving the extraction statement together with its conversion reorders such a block.
- **The side of a comparison an expression is written on decides its float registers** (r1794 fx_instance_setup, the frustum test's 19 words): `sum > -sphere[3]` put the four sphere loads in the original's `$f7,$f6,$f5,$f8`, where `-sphere[3] < sum` rotated them by one. Every pin shape was worse. Try both sides of a comparison (and both operand orders of a sum) before pinning float registers.
- **A global the game reaches with lui/offset, where the header's name gives the gp-relative or %hi/%lo form, may have a second real name at the base of an array** (r1756 particle_burst_alloc and impact_spark_streak_add, both MATCH): fx.h's `particle_texture` is `bitmap_slots[1]` in bitmap.h, and reading it that way gives the original's `lui` + offset 4. Look for an array in another header that covers the address before asking for a header change. Never make up a name or write a raw address.
- **`while` and `do/while` are not the same loop to cc1** (r1756): a `do/while` that cc1 can see runs at least once is "phony" to loop.c and loses the boundary copies the original has; a `while` with the same test kept them. The operand order of `index * size + base` also decides the `addu` operand order.
- **After a statement-order hill climb, take the nudges out one at a time** (r1806 motion_blur_build_quad): the climb left 16 fences and tied asms, two of them back to back; 10 changed no word and were dropped (47 stayed 47). Before you report, remove each nudge in turn, keep it out when the count does not get worse, and give each one that stays a comment that says what it does.
- **A memory fence right after a pointer copy raises that copy in sched2** (r1813, overlay_node_instance and fx_pipeline_node_instance, both MATCH): `visible_out = &visible; asm volatile("" ::: "memory");` made the `move s0,sp` a dependency of the fence (priority 24 to 27), so it came before `li v0,2` and the a0 copy as in the original. When three independent instructions come out in the wrong order, a fence right after the one that must go first is worth trying. It does not help in a block of many stores: there the fence empties sched2's pending memory lists and reorders all of them (r1829 bfg_make_missile_gun, 18 stores: 3 words became 47 to 54).
- **A constant step built at run time (`li 12` / `sll` / `addiu`) means the original multiplied by a value, not a constant** (r1823 broken_door_dent, 407 to 332): reaching the element through `(char *)base + k * stride` with `int stride = sizeof(RwV3d);` gave the original's words where `base[k]` folded the 12 into one constant.
- **Two registers for one value: read it a second time** (r1843 hud_minigame_draw, MATCH): the original converted the same `w[18]` twice from two registers (the copy and sign test in a3, the data path in a2); `unsigned int len2 = w[18];` in a small block just before the second conversion gave it its own pseudo. Check no store or call falls between the two reads.
- **To make one load win the memory slot, read it into a block-local with a fence right after** (r1844 fx_instance_setup, MATCH): `{ char *cam; cam = render_camera; asm volatile("" ::: "memory"); view = (RwMatrix *)(cam + 0x20); }` held the next load (the call argument's frame pointer) one clock back, so the `render_camera` load issued first as in the original. A fence after `view =` alone left both loads in one clock.
- **A store in a call's delay slot runs before the call** (r1852 boss5c_attack): the original's `jal f` / `swc1 $f0,4(sp)` stores before `f` starts, so in C that store comes before the call. Never move a store from before a call to after it (the call may read it); `BOSS->y = self->last_pos.y;` written just before the call put it in the delay slot.
- **Keep two equal products apart with a block-local constant, not asm** (r1851 world_lights_create, MATCH): `int step = 24;` declared in the smallest block, and `i * step + 4` for one address while the other keeps `i * 24`, stopped cse merging them and gave the original's `mtlo`/`madd`; the old register pins, fence and identity asms then came out with no word changed. At function scope the constant's `li` moved into the entry block (4 words worse).
- **Only a string's %hi kept in a saved register, the %lo added at each use** (r1870 card_pad, MATCH): the original had `lui s0,%hi(str)` in a loop preheader and `addiu a0,s0,%lo(str)` at each printf. `register int hi asm("$16"); hi = (int)"..." >> 16;` in the preheader, a tied empty asm on `hi` before each printf, and the literal written out at each printf gave exactly that. Odd C (the value is unused): only for a match, and say so in the comment.
- **An empty asm that clobbers one register moves the allocation around it** (r1863 level_world_load, 95 to 78): `asm volatile("" ::: "$6");` just before each batch loop's size sum emits nothing but made the allocator give the reloaded records pointer and count the original's a3/t0 (they were t0/t1). Try the clobber with each nearby register; here $4, $5, $6 and $9 all gave the same result.
- **Every new local must be set before it is read** (r1871 model_group_load): a helper declared `float px, py, pz;` and used `pz` where src/ read `m->pos.z`, without ever setting it; the build was fine, the values were not. gate.py now refuses a new `might be used uninitialized` warning. Build with `CFLAGS_EXTRA="-Wuninitialized -Werror" scripts/build.sh FILE.c OBJ` to see them. cc1 does not warn through a `goto`: r1881 replaced an early `return 1;` with `goto out;` to a shared `out: return ret;` and set `ret` only on the other path. With a shared return, set the value on every path before its goto, and read each path yourself.
- **A fresh `lui %hi` before each store to one global array is out of reach** (r1720 screen_sprite_set, r1721 motion_blur_build_quad): cse2 keeps the array's high part in a register across calls in every legal spelling (indexing, casts, volatile, an opaque base, pins); only separate symbol names give a `lui` each, and inventing names is not allowed. When that is what is left, report it and stop; do not spend runs on it.
- **The type of an lvalue picks its alias set, and the alias set decides which loads may pass which stores** (r2122
  card_settings_store, 6 words to MATCH): an int global read as `(int)*(const int *const *)&global` (the same 32
  bits) let the first scheduler issue its load before an earlier store, as the original does. When a load and a
  store, or two stores, are in the wrong order, try the other lvalue types on them (an int lvalue for a struct
  field, a pointer-typed read) before adding nudges.
- **Never put a nudge between an `if` (or `else`, `while`, `for`) and a body without braces** (r2128, r2131
  sound_update): `if (c) asm volatile("" ::: "$2"); goto skip;` makes the asm the body and runs the goto on every
  path. Put the nudge and the statement in braces: `if (c) { asm volatile("" ::: "$2"); goto skip; }`. A clobber
  sweep at every statement boundary must skip the place between a condition and its single statement.
- **A no-code clobber of a register that holds a pinned live value can change what is stored** (r2124
  collision_clip_polygon_band): `asm volatile("" ::: "$2")` beside a value pinned to `$2` made cc1 store a stale
  `$2` in one arm. Never clobber a register a pinned variable lives in while it is live, and read every store
  in the `.s` after a clobber sweep. Also delete the `.o` and `.s` before each measured build: build.sh can keep
  an older object when the `.c` changes within the same second.
- **A pin to an argument register (`$4`-`$7`, `$f12`-`$f15`) can make cc1 pass the wrong value to a call** (r2132
  sound_update): flags pinned to `$4` were passed to `soft_voice_release` in place of the voice on two paths.
  After any pin to an argument register, read every call's argument setup in the `.s` and check that each
  argument register holds the value the C passes.
- **One name for one value** (player_message, 2026-12-24): with `Actor *actor = &p->actor;` beside `p`, GCC sees two base registers and won't
  share a load between them. Where the original reads everything off one register, use one name throughout.
- **A pointer to a local keeps its address in a saved register across calls** (body_pair_push_vector): `XzPoint *centre_a = &pos_a;` gives the
  original's `addiu s1,sp,208` held over two calls; the plain `&pos_a` is worked out again at each call. A pointer set once and used once, in an
  earlier block than its use, gives no register but changes the order of the arguments (its move counts as the last use).
- **One answer variable returned at the end** (body_pair_push_vector, npc_message): `hit = helper(...); ... return hit;` shares the last
  `return 0` between inline helpers; a `return helper(...)` in each branch leaves a second copy of it.
- **Declare a vector where it is worked out**: a variable gets its stack slot at its declaration, so declarations between statements (built as
  C++) follow the original's slots. An inline helper's own locals are freed when its statement ends, a block's when the block ends.
- **A variable that lives over a call may be set after the call in C** and still be scheduled before it (player_state_machine).
- **`(x > 50 && x < 80)` in its own parentheses inside a longer test** folds into one unsigned range test.
- **A `do { } while (0)` macro is a wall for the scheduler** (2026-12-24: shot_smoke_streak, impact_sparks, lightning_update, shadow_draw_projected,
  beam_update_all): no instruction crosses its edges. Where the original finishes one step (a vertex's colour, a point's store, an add, a scale)
  before it starts the next, make each step such a macro; where it mixes them, use a block or an inline helper. `research/lead/variants/mut2.py`
  tries the wrap at every statement, `hc.py` / `hcall.py` repeat it with the small edits.
- **A block that ends in a call hides a placeholder** (impact_sparks): GCC adds a `(use (const_int 0))` after a call that a label follows, and it takes a slot in
  the first schedule. If the whole block's order or registers are off by one step, a variable is set after the call in the original's C.
- **Bit-field loads wait for the stores before them** (emitter_spawn, EffectTexture): `p->flags & 0x100` may be loaded before a pointer store,
  a one-bit field may not. A flag load that stands after a store in the original is a bit-field; so is a `ld` of a pair of words with a mask.
- **An if/else that copies a vector in each arm** (water_contact) leaves the first load in each arm and shares the rest; one copy through
  `cond ? a : b` loads after the join.
- **`&table[i]` in a variable of its own at each step** (beam_update_all) gives the loop pass several pointers to one record; the original keeps
  the pointer that was worked out anew. Scalars through a pointer read `n(reg)`, `table[i].x` adds the field's offset to the symbol first.
  `(table + i)->x` adds index + base, `table[i].x` base + index (water_contact).
- **`T x = {};` in C++ calls memset** (shadow_draw_projected), also for 12 bytes; a non-constant `{ a, b }` is built aside and copied, so fields
  set one by one in place mean `= {}` and then assignments.
- **One variable for the same role in several parts** (width, u and v in beam_update_all): the same register in parts that don't touch says so.
- **A volatile buffer indexed directly** (`buffer[4] = x`) and one written through a pointer to it place the address differently; `vec3_distance_inline`
  uses the first (all its users match).

- **Try the plain, obvious C first** (2026-12-24, 15 of 25 functions): a near miss of 2 to 20 words that was written around the compiler (gotos,
  copies in extra locals, `char *` offsets, odd statement orders) often matches when it is thrown away and written as anyone would write it: a
  `for` over the table, early returns, an if / else if chain with a `return` in each arm (camera_message), the textbook quaternion (quat_to_matrix).
- **The true field types decide the order of loads and stores** (creature_apply_type_record, player_init, bfg_make_shot_gun, player_start_weapon_draw_or_stow,
  actor_build_model_instance, particle_pipeline_submit). Read fields through the structs, not `*(T *)(p + n)`. Two checks: a `short` read with `lhu`
  may be the low half of an `int` field (look at who else uses it), and a word that other stores pass is an **enum** (each enum is a type of its own,
  even against another enum). `*(void **)&field = 0` finds out which one; then give the field a real enum. A twin that already matches shows the types
  (npc_init_stats for creature_apply_type_record, bfg_make_missile_gun for the other two guns).
- **No tail call and an odd reload: an inline helper took the pointer's address** (effect_stop): `static inline void unlink(T **slot)`, called with
  `&instance`, a C++ reference in the original. GCC makes no tail call in a function where a local's address was taken.
- **A do-while macro inside another, ending in an if / else** (atomic_apply_world_lights): the arm that jumps out of the loop is moved out of line.
- **RenderWare's own macros:** `RwMatrixSetIdentity` is three chains (`right.x = up.y = at.z = 1.0f;` ...) and then the flags (particle_pipeline_submit).
- **A zero vector copied field by field** (boss_state_reset): `lwc1 f0,0(sp)` used for x, y and z of several vectors.
- **A list walk's step** (actor_attacked_by_type): `cur = it.cursor + 1; p = it.pool; it.cursor = cur; DEBUG_STUB();` and the test on `cur` and `p`.
- **`int i` against `unsigned`, and `(T *)(i * sizeof(T) + (int)table)`** gives an index-first `addu` (stream_channel_alloc). `-g * 4.9f` negates first,
  `-(g * 4.9f)` last (particle_step). A counter `k += 6` with `indices[k + n]` sets the pointer up after the hoisted constants, a walking pointer
  before them; four byte stores of one colour can be one word split up (`c >> 24`, `c >> 16`, ...) (debug_draw_cylinder).
- **Which of two stores of one constant comes first** (bfg_make_shot_gun): the store that is the constant's last use goes earlier. So when both are free
  to move, the one the original has later was written earlier in the C. `research/lead/variants/oc.py` searches statement orders (and field types) by itself.

- **A register held for nothing is an argument passed on** (shield_message): `t0` untouched through a case means the call there gets the function's
  own fifth argument too, even when Ghidra shows four.
- **`lh` from a word field:** the field is an `int` and the function called takes a `short` (text_from_fb_x, ingame_menu_tabs_draw).
- **Two loops that copy bytes each want pointers of their own**, declared in the loop's block (card_build_save_slot_list): a pointer variable set twice
  loses what it points at, and GCC then reloads globals after every store through it.
- **One shared `x = 0;` at the end of a case** (cts_change_actor_state): nest the good path in ifs that return, and clear once after them.
- **A long `a == 1 || a == 2 || ...` stays one compare each** (player_choose_idle_clip); a `switch` on the same values becomes a range tree.
- **`&&` of three tests with one `return`** gives the `movz` a `?:` gives turned round (actor_find_target). Try each way to write the last test.
- **Where a loop starts in the middle** (card_pad), the C is a plain `for (;;)` with the tests after the body: GCC moves the first exit to the end.

- **RenderWare's packet writers** (static_bridge, bolt_node_render, world_material_bridge, overlay_node_render and
  fx_static_node_render, 2026-12-24; `include/packet.h` has the macros): every 16-byte word is a macro of its own, so
  each needs its own block with block-local variables (a function-level variable only where the register says so) and
  a boundary: `DEBUG_STUB()` after it, or `do { } while (0)` around it.
  - The order of the operands in the asm macro matters: `MAKE128(out, high, low)` is high first.
  - `mul.s` with `mfc1` / `pexew` / `ppacw` is one asm block that isn't `volatile`, whose products are `"=&f"` outputs,
    not fixed registers.
  - An empty slot after an unconditional jump whose target is a plain store, or stores strictly in source order: the
    stores are to a `volatile` object. A quad of constants is built in an ordinary one.
  - A block with constants loaded into `at` by `ori at,zero,N` is hand-written assembly (`BLEND_FUNCTION`).
  - `ori`s with constants held in registers in a 64-bit expression: Sony's `SCE_GS_SET_PRIM` / `SCE_GIF_SET_TAG`
    written out, field by field.
- **A macro boundary pins the first instruction after it** (the scheduler makes everything after depend on it). When
  one instruction sits too early, look for a boundary just before it that the original doesn't have; when it is too
  late, give it one.
- **`if (c) { v = a; *p = v; } else { v = b; *p = v; }`** with one `v` for both arms: the store is merged at the end,
  and `v` gets another register than with `*p |= x` in each arm.
- **Two saved registers swapped through the whole function**: their order is `floor(log2(uses)) * uses / length`, with
  a use inside a loop or a `do { } while (0)` counted twice. `-dg`'s "regs to allocate" line gives it
  (`research/lead/variants/rtl.sh`, `gr.py`): work out how many more uses are needed, then see which blocks are macros.
- **16 bytes of zero** (`por v0,zero,zero`) stored several times: the register is a reload register. GCC hands reload
  registers out in turn, starting after the last one used, but takes one only when the next register is free too
  (GCC 2.95's `allocate_reload_reg`). fx_mat_bridge's and fx_pipeline_node_render's break that rule: open.
- **A 64-bit word taken apart with `dsll32` / `dsra32` round one field** (capture_copy_framebuffer, 294 to 34): Sony's
  register structs (`sceGsFrame`, `sceGsXyoffset`: `u_long` bit-fields). A field under 32 bits promotes to `int`, which
  is where the odd conversion comes from. Expressions of a struct whose address is taken aren't moved up past a loop.
- **What was tried and isn't so**: the name of a global doesn't change the order GCC moves loads out of a loop in.

- **Plain rewrites, 2026-12-24** (decal_blend_state_set, sections_draw_portals, screen63_input, trigger_test, ammo_release,
  scope_offset_gauge: 6 to 17 words each to 0). Signs in the original's words that say which plain form it was:
  - A **signed** compare of two pointers at a loop's end (`slt`): `for (i = 0; i < N; i++)` with `table[i].field` everywhere, no
    pointer variable. With a pointer, GCC shares its loads between blocks (an extra `move`), and the compare is unsigned.
  - Something set to 0 and later added to, not folded: the `+=` stands once, after the if that both paths leave by.
  - `move v,zero` in a delay slot before a chain of tests: `r = (!a || x) && (!b || y) && ...;`, one expression.
  - `x = 0; if (c) x = f();` against `if (c) x = f(); else x = 0;`: only the branch's kind (`beq` / `beql`) differs.
  - Two tests with the same body: join them with `||`. A constant used in both counts double for its register's priority.
  - The same small body in two places: write it twice; GCC joins the ends, and a joined block's branches keep empty slots.
- **A variable of its own beside a parameter** (trigger_test): `pos = at ? at : ...` instead of setting `at` again moves the
  parameter's copy, and with it the lengths that decide two other registers.
- **unsigned or signed matters for a constant from 0x80000000 up** (creature_dodge): stored in an `int` it may go in a branch's
  delay slot, stored in an `unsigned int` not. Look for state and flag words that are really unsigned.
- **A one-word switch may be an enum** (shadow_strength_fixed, player_aim_flag_730, MemTrackRec.layer): its load or store passes the
  int stores beside it. Test it in the header, over every file that uses it: a field that isn't one breaks a C++ file
  (Creature.state did). `research/lead/variants/types_.py` tries other types on each field by itself.
- **The spelling of a global's name can decide a register** (render_engine_init): when several addresses are kept in saved registers
  over calls, GCC's gcse orders them by a hash of the name. `research/lead/variants/names.py` tries spellings. It changed
  nothing in 20 other near misses, so it is rare.
- **Two registers swapped**: `research/lead/variants/pri.py` prints a pseudo register's uses and length; two that tie
  are given out lowest number first.
- **`(table + i)->field` against `table[i].field`** (sparks_draw, water_ripple_mesh, 2026-12-24): when a loop's pointer starts as a copy
  of another register (`move s0,v1` before the loop, or `move s2,s0`), the original reached the table by pointer arithmetic at every use.
  Try both spellings for each table of a loop that is a few words off.
- **A loop that keeps a constant GCC would move out of it, or moves one it would keep**: `research/lead/variants/lc.py` prints what the loop
  pass counted and moved (`-dL`). It moves a value while (limit - 3 per value moved) reaches the loop's instruction count, so one to
  three instructions more or less in the C decide it (actor_select_lights: its 0.0 leaves the loop at 57, and needs 59 to 62).
- **After any header change, check every file it reaches**: `match_check.py $(python3 research/lead/variants/users.py creature.h)`. Headers include
  headers: a grep of `src/` for the name misses most files (it missed boss5e_update, 260 words, until the full status run).
- **The order loads come out in tells the header's types** (level_data_load, 2026-12-24): six pointers loaded before any is stored are pointers
  to six different types; an `lhu` that waits for an `int` store is a 16-bit bit-field of a word (`unsigned int x : 16`), not a `short`. A state
  word loaded past an `int` store is an enum; compared signed (`slti`), one of its values is negative (water_update: `enum WaterState`).
- **A small struct passed by value**: two extra instructions at the call (`dsll32`/`dsra32`) mean the header says `unsigned long` where the
  function takes a 4-byte struct (model_create_mesh_clump, 345 to 67 words from that alone).
- **The order a call's argument registers are set in gives the prototype's order** (water_grid_create: columns and rows come before the four
  floats), and an argument register set for a value nobody reads is a parameter the header lacks (rumble_small_pulse's third).
- **`table[n++] = ...` in a run** (water_grid_create's indices) becomes a walking pointer and one `n += 6`: don't write the pointer.
- **One variable or two**: two uses in one saved register are one variable (water_grid_create: the total, then the running point; its first
  line's `y` is the point loop's `y`). A loop counter in another register is another variable. When `k + 1` and `total + 1` come out in the wrong
  order, GCC numbered `k + 1` early: an earlier loop uses `k` too, so give that loop a counter of its own.
- **A later, even dead, use of a variable** (iris_door_build_mesh ends with `vertex *= 2;`) decides which of two copies GCC keeps.
- **A struct local copied after a call and passed by value** (`{ MeshColour colour = *p; f(..., colour); }`) in a block of its own shares the stack
  slot of an inline helper's vector that is done with (water_grid_create). An inline helper's own locals share slots; a C block's don't.
- **A switch whose test starts one value higher than its four cases explain** has a fifth case that only breaks, for a far value (over 50): a near
  one would give a jump table (water_update).
- **Each way out written out, `end_it(); return;`** (scene_mgr_update): GCC merges the copies into the last one, which is where the original has
  the code. One shared label at the function's end puts it in the wrong place.
- **`rand()` called after the range is worked out**: an inline helper that takes the range as a `float` (scene_mgr_update).
- **The scratch vector of an inline normalise may be the caller's own**, still `volatile` (water_surface_rebuild: `volatile float *p = (volatile float *)o;`).
- **A loop whose constants GCC should have moved out and didn't** (`li 10` fourteen times in one block, card_list_save_dirs) was not a loop to
  the loop pass: `goto`. An alignment `nop` at its top says a loop note is there all the same.
- **`rsweep` misleads when the code shifts**: rank with `ars.py` (aligned), look with `lk.py` or `cmpf.py`.
- **A vector VU0 code reads is `volatile`, the caller's own too** (emitter_spawn, effect_set_matrix, sound_positional_falloff, 2026-12-24): signs are every
  word stored in the written order, reloaded at every use, a zero stored word by word with `swc1`, and a plain branch with an empty slot where ours
  steals the store after the label (`bnel`). With it the natural order of the statements is right and no `DEBUG_STUB()` is needed.
- **Early exits of a loop written out, `v = v->next; continue;`**, not a jump to one shared line (sound_update): the sign is `beqz past; b next` with
  the load in the slot, where a `goto` gives one `bnez`. They also count as instructions for the loop pass.
- **What the loop pass moves out**: it runs twice, and moves a constant when 64 * uses * life >= the loop's instruction count then (`loopn.py` prints
  the counts). A constant used in two basic blocks is never moved. So a constant that stays put says how long the loop was, or that it had two uses.
- **An expression worked out again for each result** (decal_add: `centre - up` and `centre + up` for each of four corners) leaves no trace but one:
  the last temporary's stores come late, just before the result they were for.
- **RenderWare-style vertex macros**: the colour's four bytes, and the position's copy, each a `do { } while (0)` of its own, u and v plain (decal_add).
- **`sqrt.s; c.eq.s; bc1t; jal sqrtf`** is GCC's own `sqrtf(x)`, no asm needed (sound_positional_falloff).
- **A clamp stored to a short with `bltzl ... sh zero`** is one conditional expression with the casts in it, `(short)(int)v < 0 ? 0 : ...`.
- **`ld; and; or; sd` on a struct's words, `sh`/`sb` for some of them**: `unsigned long x : 1` fields behind plain halfwords and bytes
  (sound_descriptor_volume, `SoundVoiceFlags` in `sound.h`); a struct with one lies on 8 bytes, so a vector in it is copied with `ld`, not `ldl`.
- **Two zeros set side by side** (`a = 0.0f; b = 0.0f;`): GCC may swap which one is copied from which, and so their registers; another statement
  between them stops it (emitter_spawn).
- **One variable for two things** again: the near distance and the spread (sound_positional_falloff), the pitch's and the volume's random amount
  (sound_descriptor_volume), a count and then the pick (sound_track_frame). The sign is the same register, across blocks, for both.
- **A cast parameter kept in a local of its own** (`Actor *thrower = (Actor *)creature;`) can stop GCC merging a load across a branch: cast at each use.
- **The parameters' order shows in the prologue**: the copies to saved registers come in the prototype's order, floats among the ints (decal_add).
- **After a header change** run `research/lead/variants/hchk.py -g NAMES HEADER` (the files that use the changed names) and `samecode.py COMMIT` (the code of
  the unmatched files must stay as it was: a replay check is of that code).

- **Registers right everywhere but for two or three that swapped: look for a macro first** (2026-12-24, `dw.py`: it tries one `do { } while (0)` round every
  run of statements). A one-pass loop leaves no code, but every use inside counts one loop deeper, and GCC hands out registers by floor(log2 uses) * uses / life
  (`prio.py` prints that list from a dump). rwsky_light_pipeline_build_packet's whole setup, actor_select_lights's one call, the steps of
  inv_quick_slots_draw and special_fx_table_find's loop sit in one. The start of such a loop also aligns the next label: a label that isn't on 8 bytes
  has no loop start between it and the label before it, which says where a macro can't be.
- **The start and end of a `do { } while (0)` are walls for the scheduler**: the first instruction after one waits for everything before it, and
  everything after waits for that one instruction. At the start of a block the wall doesn't work.
- **A field read again in each test, `p->mesh->flags`, not kept in a local** (rwsky_light_pipeline_build_packet): the global common-subexpression pass goes
  one level deep, so it keeps `p->mesh` and reads `flags` again every time. A value kept in one stack slot and tested again with a new `andi` each time
  is the same thing. That such a value outlives `int` stores says its type is an enum.
- **Before believing a compiler flag** (`CFLAGS_EXTRA=-fno-gcse scripts/build.sh`; `flg.py` tries sixteen on every file): it is only a hint about the source.
  No function matches with other flags; what looked so was a helper's own MATCH line in a file that has several functions.
- **An inner array says more than a pointer** (actor_select_lights, `slots[i].lights[j]`): the address sums it makes, gone in the end, keep the outer loop long
  enough that a constant isn't moved out. When `loopn.py` says "a few instructions short", look for an index the text has as a walking pointer.
- **A vector's difference as an inline helper** (`vec_sub(&v, a, b)`, three locals, then three stores) and the sum of squares read back from the vector.
- **A whole block of numbers for VU0 is `volatile` too** (anim_compressed_key_interpolate, anim_compressed_key_blend): with it plain statements in order gave
  every word, in place of 22 `DEBUG_STUB()`s. A text full of `DEBUG_STUB()` is a sign of a form not found yet.
- **A packet written through an array of 16-byte unions** (movie_subtitle_draw_text_line): stores through a union alias everything, so unrelated globals are
  loaded again after each. GCC pairs four terms `a | b | c | d` of shifted constants as (1st | 4th) | (3rd | 2nd); the order of an inline helper's
  parameters, last field first, sets the schedule.
- **`spare * i` in a loop** comes out as a running total; written as a running total the registers are others (movie_subtitle_draw_text_line).
- **`word = ...; *pixel = word;`** against `*pixel = ...` swaps the operands of the last `or` (text_draw_glyph).
- **An operand's register reused for the result** means the variable is updated in place (ambience_for_actor: `red = red * tint_red / 255`), and a fallback
  returned from each way out is an inline helper (boss57_muzzle_position).
- **An empty slot beside a dead store** is a `volatile` local of the original's own (actor_draw_pass).
- **The spare registers reload hands out go round in turn** (fx_pipeline_node_render: the zero words' v0 and v1), and the turn starts anew in each function: what
  stands before a function in its file doesn't matter (tried).
- **`mv.py`** climbs the order of a run of statements (`mvclimb`: one move at a time, `mvrand`: up to four); many orders give the same code, so it is quick.

### Last of 2026-12-24: C++ start-up code, stack slots worked out by formula, inline helpers

- **The stack slots tell how many instructions the original had** (player_serialize: 6 words to 0, on the prediction). Values that GCC's gcse pass keeps in
  the stack get their slots in the order of its expression table: bucket = (14029 + register number + constant) mod T for `register + constant` (a shift adds
  12 more, an `and` 8; the stack pointer is register 1, the first parameter 84, the second 85), and T is the number of instructions then, halved, made odd.
  Verified on 18 entries of 3 functions. So when two `sw x,N(sp)` of kept addresses swap: `gidx.py DUMP.gcse REGEX` shows ours, solve for the T (or the
  register numbers) that gives the original's order, then look for a plain form that has that many more or fewer instructions. player_serialize had to
  have T = 105 where ours was 97: an inline helper returning `buffer + serialize_u32(...)`, one instruction more at each of 16 calls. `tn.py` measures T
  for many texts at once. Variables declared later get higher numbers: a counter declared where its loop starts (card_list_save_dirs) did the same job.
- **Inline helpers show in how an argument is added up**: `prefix + (i * 64 + card)`, then `+ 32` (the variable first, the constant last) is how this
  compiler works out an argument of an inline call; written out in place it is `(card + i * 64) + (prefix + 32)` (card_list_save_dirs). The same loop
  three times over (call, sync, count down) is an inline helper too, and its parameters' order shows in which register gets which.
- **A field written before an int but free to move past it is an enum** (card.h's save status): a load of a count, then a store of the status, then
  the count's store. `enumf.py NAME...` tries every int field and global a file uses as an enum (or other types); run on 26 of the unfinished ones, it
  found nothing more.
- **`lui` and `addiu` apart** for an array's address: the array is over 8 bytes (card_set_name: `[7]` in our header, 20 or so in the game).
- **A store of `0 << 32` nobody reads** beside a loop: an `unsigned int` 0 passed as a 64-bit argument inside it; the widening is moved out, its use folds
  away (movie_frame_upload_and_draw's transfer direction).
- **A compare whose branches do nothing**: every case of a `switch` (or if / else if) sets the same things; GCC merges the copies and leaves the bare
  test (movie_frame_upload_and_draw: the rectangle set in full in each of three cases).
- **A store of a constant to the stack that nothing reads** is a `volatile` local, a flag for the debugger (bsp_insert_polygon); it counts as forced.
- **A `for` that isn't optimised as a loop** doesn't mean a `goto`: with the right types and helpers the plain `for` came out right by itself. Its
  loop notes still count double in the registers' ranking, so a `goto` gives other registers.
- **Start-up code** (strings_table_init; menu_view_init): globals whose starting values are worked out at run time, or arrays of a class with a
  constructor. Empty countdown loops to -1, the limit loaded again inside the inner one, and clearing loops with a saved row pointer are GCC's own
  for such arrays. `STATIC_INIT` (include/rlh.h) names the function the compiler writes.
- **Two registers that tie in the ranking** can be read from the log: refs, life and the register each value got, in order: `blk.py FILE REGEX before after`.

### After the checkpoint of 2026-12-24: model_group_load, script_run_actions

- **A struct field and a plain global never clash; two struct fields can.** The scheduler lets a load of `act->id` move
  above a store to a plain `int` global, but not above a store to a field of a struct or an array's element, nor above
  one through a cast pointer (verified: script_run_actions, cases 32, 76, 89, 96). So a load that stands before or after
  a store tells which of the two each one is. `*act` and `((ScriptAction *)act)->id` are not the same.
- **A store's type decides which loads GCC keeps past it.** Loads of another type (an enum, a pointer) survive an `int`
  store; one wrong type can change a register everywhere: one global's type there was worth 220 of 299 differences.
- **Read a word through the pointer the original uses.** The mask read as `args[0]` (offset 0) lets GCC delete later
  `args != 0` tests; read as `act[1]` they stay, as in the original.
- **Big switches keep the programmers' order of cases.** Read it from the jump table's addresses and put ours in the same
  order first (`variants/sr1.py`): 1769 differences to 1313 at once.
- **`x = global; if (p != 0 && (x & p[2]))`**: a load in a branch's delay slot, before a test it doesn't need, was read
  before the test.
- **The order of a call's argument set-up is the order of its parameters**: constants for floats and ints mixed as float,
  colour, float, int gave shield_effect_attach's (its header has the floats last; both can't be right: open).
- **An inline helper hides its address**: a function with vectors of its own gets a frame-base register unless the vectors
  are set by a small `set_vec(&v, x, y, z)` helper (model_group_load); the values' load order x, y, z shows the helper too.
- **An empty loop is a wall for the scheduler**, a deleted one as well: `do { } while (0)`, or a loop whose test is known
  to be false. Nothing moves across it, and no register changes when the code isn't inside it.
- **`% 32` in a shift count is dropped by combine, but leaves `(use (reg))` markers**: they fill the scheduler's free slots.
  With Sony's compiler each also took 4 bytes of stack; the game's (SN's) gives them none, and `% 32` was right all along.
- Compare with the real addresses filled in (`variants/rel.py`, `sbf.py NAME FILE`): unresolved ones look like differences.
- `variants/fs.py` scores by the compiler's text alone (0.1 s for the biggest function): random searches become possible.
- **A local set twice (`int none = 0; ... none = -1;`) is never moved out of a loop**, and the first cse pass doesn't fold
  it where a label stands between; a local whose address goes to an inline helper (`set_state(v, &state, 4)`) isn't folded
  either: a copy (`move a2,s2`) where ours loads the constant again (`li a2,4`) shows one. Both together: sound_update.
- **A loop whose test GCC only finds false in its global pass** (a local 0 tested after a label) splits the code while loads
  are being moved early, and is gone afterwards: what is computed before it stays before, and nothing crosses it. A dead
  branch there that writes a pointer (or an `int`) holds back the early load of every pointer (or `int`) in memory.
- `variants/rgen.py` searches at random what stands in a hole of a file (statements, dead branches, wrappers), scored with
  `fs.py`, and `shrink.py` then strips the answer to what it needs: 0.1 s a try, minutes for a match. Give it only blocks
  that keep the meaning (it finds writes through a null pointer otherwise), and read what it needed as a hint about the
  original, not as its text.
- Solved 2026-12-24: `journal_goals[n / 16] |= 1 << ...` is `1 << (n * 2 % 32)`; only the wrong compiler hid it (next section).

### The game's real compiler (2026-12-24): read this first

- **The compiler is SN Systems' build, `2.9-ee-991111b/r4`** (`research/lead/sn-compiler.md`); every lesson above came from
  Sony's. Nearly all hold. What doesn't: stack frames with `% 32` in a shift, 128-bit zeros, and the order of the stack
  slots of saved addresses. **A nudge that was there for one of those goes: try the plainest text first.** 57 dummy locals,
  an invented helper and two dummy `= 0` came out of three matched functions.
- **The same lines written in both arms of an `if`.** GCC merges equal tails (cross-jumping) only after it has chosen the
  registers, so the words show them once while the variables in them counted twice. When a register swap needs "one more use"
  of a variable in a block that ends in a jump, write that block once per case (special_fx_table_find: with and without a
  parameter, each takes the slot, copies and breaks).
- **C++'s `bool` is a type of its own, 4 bytes wide** (`Bool`, rlh.h): a load or store of one can pass an `int`'s
  (script_run_actions: journal_state_flag). A flag set beside an `int` store, or an "enum needed here", may be a bool.
- **What a called function returns matters, even unread.** Declared `void` or returning a value, a call is another
  instruction to GCC, and it moved registers in a loop far away (model_create_mesh_clump: RpGeometryTriangleSetMaterial).
  `variants/rets.py` flips each callee's.
- **`MIN` as a macro writes its expression twice**: `out = (e) < 31.0f ? (int)(e) : 31` is not the same as through a
  variable (text_draw_glyph lost 18 hand-tuned lines to it).
- **A pointer filled in by an inline helper** (`pad_port_get(&p, port)`) schedules its later stores differently from an
  assigned one (pad_handle_state_change). **A result kept in a second variable** and returned (spawn_copy) moves the very
  first instructions. `variants/twov.py` tries the second for every variable.
- **A function only the start-up table points at was never written**: countdown loops that do nothing are arrays of C++
  objects with constructors (menu_view_init, `nearstart/`).
- **RenderWare's macros are pointers to fields**: `RpMaterialGetColor(m)` is `&m->color`, and one local `const RwRGBA *` more
  was the difference in shadow_project_onto_world.
- **A global's declared size decides how its address is built**: 8 bytes or less in one piece (`lui`, `addiu` together), an
  array of unknown size in two that the scheduler parts (movie_threads_start: `int game_gp`).
- **Code that walks a list through a cursor reads the item again at each use** (`#define NOW ((Actor *)*it.cursor)`), with no
  local for it (actors_free_deleted). **An inline accessor in two steps** (`p = pad_ports; p += port; return p;`) keeps a
  second pointer in a register (rumble_large). **One result variable all the way** (spawn_copy_dead).
- **As C++, a struct handed over by value and block locals share stack slots** (fx_im3d_queue_triangle_list).
- **The registers' ranking can be worked out**: `floor(log2(uses)) * uses / lifetime`, uses in a loop counting its depth + 1
  (`-da`'s `.greg` lists both numbers). It says how far off a swap is: one use, or a lifetime of so many instructions.
- **The original has dead tests and dead assignments**: a check whose failure stores 4 in a local nothing reads stays as a
  store in bsp_insert_polygon and actor_draw_pass; where GCC could drop the store, only the registers show it.
- **A function full of vectors: write it as the C++ it was** (camera_track, 3485 instructions: from 2262 of ours to MATCH). Every
  vector is a 16-byte `PaddedVec`, every step a small inline helper on pointers (`add_vec3(&a.v, &b.v, &c.v)`, each part
  worked out before the first is stored), and every intermediate result has a slot. Read the slots first: list the stack
  offsets the original uses, part by part. A vector declared later has a higher slot; a slot used again means the first
  vector's block had ended. So the slots give the blocks.
- **A field may be an enumeration** (as with `bool`): the compiler then moves its loads and stores past those of ints. The
  actor's `flags |= ACTOR_MOVED` after a position is right only this way in camera_track (`mark_moved`). As the header's type it
  isn't settled: tried on every file, 11 C files stop matching, so it is a cast in the one file that shows it.
- **One variable for two jobs** (broken_door_dent: the picked column is also the last two loops' counter). It showed far from the
  loops, as one load in another register right after the pick: a variable that lives on in other blocks isn't ranked with the
  block's own. `variants/mergev.py NAME` makes every two locals of a type one variable; `twov.py` does the reverse.
- **The same value worked out twice, under two names**, when one use is a running pointer in a loop and the others aren't
  (broken_door_dent: `far = &vertices[k]` and `m = (i + 13) * 9 + column`, the same cell).
- **An asm that names what it writes** (`"=m"(v->x)` and so on) instead of a `"memory"` clobber: with the clobber, every value a
  loop keeps in a register is loaded again after it. If the original loads only the vector again, name only the vector.
- **AnimState's `group` and Actor's `model` are an enumeration now** (`ModelGroupId`, anim.h): weapon_lob_for_creature needed it
  and all 142 files that use them still match. A record's ints that may be enumerations are worth a sweep each
  (`variants/bg.py`'s way: every subset, with the statement orders annealed by `clm.py`).
- **The order a function's arguments were declared in shows, though floats and ints travel in registers of their own**: the
  loads of the arguments start out in that order. path_spline_nearest takes `(out, pos, spline, radius, start, tangent)`;
  with the tangent fourth, two instructions of camera_track stayed swapped, and its own file matched either way. Try the
  places a float argument can stand in before anything else when two argument loads are swapped.
- **An inline helper that takes the owner, not the value**: `level_offset(&o, &p, actor)`, which finds the actor's position
  inside, keeps `&p` in a register over the call; the same helper given the position doesn't.
- **A call inside another call's arguments** (`toward(&a, (forward(&b, cam), &b), ...)`) sets both addresses up before the first
  call: C++ functions that return a vector are used so.
- **A condition's layout tells its text**: tests before a block that they don't lead to come from `if (!a && b) ; else if (a) ...
  else ...`; `bc1f END; b BODY` from an empty `if` with an `else`.
- **Differences far away can be the whole function's**: two address registers in class `C` came right by themselves once the
  other classes were written. Do the big differences everywhere first.
- The compiler and assembler run under `compilers/wibo` in about 25 ms and 3 ms: a sweep of 5,000 versions takes 10 s, and
  the permuter (`research/permuter/permute.py`) makes 500 tries a second with the real assembler.

### The compiler's own listing, and instructions that print nothing (2026-12-25): read this too

Six near misses that thousands of automatic tries had not moved fell to these. Look first, search after.

- **`-fsched-verbose-9` makes both scheduling passes explain themselves** in the `.sched` and `.sched2` dumps: each
  instruction's priority, what depends on it, and every ready list. `variants/svb.sh FILE 1|2 BLOCK` prints one block. The
  order of choice: priority, then (first pass only) registers freed, then dependence on the last one, then how many depend
  on it, then the order written. So a wrong order has a cause you can name: compare that table with the original's order.
- **Some instructions print nothing but take a slot** (`variants/ghost2.py` lists every one over all of `src/`; these are all
  the kinds there are):
  - `(use (const_int 0))` after a call that a label follows at once, so before a loop whose counter was set earlier:
    `i = 0; f(); for (; i < n; i++)` is not `f(); for (i = 0; ...)` (inv_quick_slots_draw).
  - an `int` widened to `long` (64 bits here) in the same register.
  - `(use (reg))` before some conditional moves, and the trap of a division.
- **A global of 8 bytes or less is `la`, one unit** (`lui` and `addiu` always side by side): declare it `AT`, not `AT_ABS`.
  A bigger one is two instructions the scheduler can pull apart (rwsky_light_pipeline_node_setup).
- **A global `int` may be a member of a small record.** A plain int and a struct's int are never taken for each other when
  the address varies; two structs' ints are. RenderWare's module offsets are a record (`RwModuleInfo`).
- **An empty macro (`DEBUG_STUB()`) is a gate for one instruction**: the first one after it waits alone for all before it,
  and everything after waits for that one. An instruction alone in its cycle is the sign.
- **A library function declared `void` may return something.** The ignored value still takes `v0` right after the call,
  which moves the next registers. Look at the end of its code for `move v0,a0` (capture_copy_framebuffer:
  rw_sky2_raster_get_tex_words returns its raster).
- **What is hoisted before a loop comes in the order first met in the whole function** (gcse numbers expressions as it
  meets them), dead reads included (capture_copy_framebuffer's height).
- **An enumeration with no negative member is unsigned**: its -1 is another constant (`lui`, `ori`). Give it a -1
  (bfg_make_dart_gun).
- **A priority below one half swaps two registers**: `floor(log2(refs)) * refs / length`; a register set only to a constant
  whose note survives has its length doubled. The note dies when the loop's first test is merged with the `i = 0`.
- **A variable with two jobs in one block is not tied to a result** (local-alloc takes only registers that die once): an `or`
  whose result sits in its second operand's register is the sign (movie_subtitle_draw_text_line: the left edge, then the
  texture's width). The other way, `x = a - b; x /= c;` gives both steps one register (broken_door_make_panel).
- **A call's argument held in a variable that is 0 at the time** can be the zero a later test compares with, so another
  variable's own `= 0` keeps its note (shadow_receivers_instance).
- **Two copies of one value, and which one the last `return` gives back**, decide which lives in a register and which on the
  stack: the compiler keeps the copy whose last use comes latest (card_base_list_save_dirs: `count = result;`, the loop to
  `count`, `else return count;`).
- **All of a block's loads before its stores**: the two sides have types the compiler never takes for each other
  (pad_state_snapshot_copy: the saved button words are an enumeration).
- **Zero as a value**: `u128 z = 0;` and `asm("por")` get their registers from different places (fx_mat_bridge).
- Odd shifted numbers in a loop (0xac0000 and -0x180000) are `172 - i * 24` passed as a `short`: write it plainly.

## The differences from pass 2's brief

1. **The run limit depends on how far off the function starts** (match_check runs; scratch builds and
   `scripts/cmp.py --show` don't count; 2026-11-13):
   - **60 words or fewer differ:** up to 40 runs. Stop at MATCH, or at 40.
   - **Over 60:** up to 15 runs. If it gets to 60 or fewer in those, it may go on to 40 runs in all. If not, stop
     at 15, put it back, and write its main difference in your results' "Far off" section. The lead groups these
     notes: when several functions share one cause, one helper studies that cause across all of them (as the VU0
     distance shape above was found), instead of each batch spending 40 runs on it.
2. **On MATCH:** `python3 scripts/verdict.py --adopt src/NAME.c --why "since ..."` (what made it match) writes the
   verdict on the first line. These files have no verdict yet; that is the command that gives one.
3. **No match:** `cp build/pass2/rNNN/NAME.c.orig src/NAME.c`, exactly. Note in your results how close you got and
   what was left: the next pass starts from that.
4. A header change that makes one match goes to the lead as a proposal (pass 2's "When a header is the problem",
   with `build/pass2/rNNN/proposal/`). **A proposal must not change the compiled code of any file that doesn't
   match** (files that match, or match with it, are fine): the lead drops a proposal that does, rather than
   replay-check it (the owner, 2026-11-13).
5. Your results file is `research/replay-match/results/rNNN.md`.
6. **Never run `scripts/swap_check.py`** (the owner, 2026-11-13: the replay checks overloaded the machine). A byte
   match needs no replay, and a file that doesn't match goes back as it was, so nothing in this run needs one.
   `match_check.py` is the only check you run.

## Before you reply

1. `python3 research/matching-run/gate.py self src/A.c src/B.c ...` (your files): it must say `self check: OK`
   (an unchanged file with no verdict is OK; a changed one must match).
   Before that, for every array index or pointer you rewrote, work out by hand which element it reaches on the
   first and the last pass and check it is the same element the old file reached (r1782 rewrote
   `vertices[2 * i + 1]` as `v1[k + 1]` with `v1 = vertices + 1`, which is `vertices[2 * i + 2]` and runs past
   the array's end; it was rejected). A dead variable whose only job is to take a register is not kept.
2. Write `research/replay-match/results/rNNN.md`:

       # Matching the replay-checked, batch rNNN

       | function | before | after | runs | what made it match, or how close and what is left |
       |---|---|---|---|---|
       | NAME | NO MATCH 12 | MATCH | 9 | ... |
       | NAME | NO MATCH 80 | put back (best 31) | 40 | ... |

       ## Header changes for the lead
       (each: the header, the exact old and new line, what match_check said with it, and that the proposal is in
       build/pass2/rNNN/proposal/; or "none")

       ## Far off
       (each function you stopped at 15 runs, one line: `NAME: KIND: what keeps it far off`, KIND one of stack
       frame, block order, register choice, inlined call, switch, loop shape, float, declaration, other; or "none")

       ## Lessons
       (a compiler behaviour you learned that would help on other functions; or "none")

3. Your final reply, at most 10 lines: each function's before and after, and any header change you propose.
