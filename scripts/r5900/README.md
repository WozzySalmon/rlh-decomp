# R5900 interpreter (this repository's copy)

Copied from the port (`../run_like_hell_bevy/scripts/r5900`, commit
c94c31cb, 2026-11-06) so the swap checker can change it. Added here:

- the checker's stack scrub, inside the machine (`native/src/scrub.rs`),
  watch and stub lookups by binary search, and `same_memory` (a memcmp);
- for the draw pass, with RAM long enough (`IO_AT`): the EE's registers,
  the GS's privileged registers and the scratchpad as memory, a DMA
  transfer done as soon as it starts (CHCR's STR clears, D_STAT's bit
  sets, a chain reads as ended; D_STAT's write-1 rules), and
  `interrupt(addr, a0, stack)` to run a handler between two instructions;
- PEXEW and PPACW.

The port's README follows. Its `diff_*.py` scripts compare against the
port and stay there.

# R5900 differential tests

`r5900.py` is a small interpreter for the PS2 Emotion Engine: it runs
functions from the original executable (`SLUS_200.37` in your `RLH_DATA`)
with chosen registers and memory. Integer ISA with delay slots, the EE FPU
(including ACC ops), VU0 macro mode (with its Q and I registers, and its
random register R: `vu_r`, which `reset` keeps; `ps2_reference.vu0_random`
reads a savestate's), COP0's Status (DI and EI), 128-bit loads/stores and
the MMI ops seen so far (libc's string routines' included). Calls to other functions can be stubbed (`stubs[address]`), and
`watch[address]` runs a callback before an instruction. `cover(lo, hi)` keeps
a mark per instruction of a range in `marks`: whether it ran and, for a
branch, which ways it left (`RAN`, `BRANCHED`, `WENT_ON`). An unhandled
instruction raises `Unsupported` with its address; add it and rerun.

The machine is the Rust library in `native/`, which `r5900.py` drives
through `ctypes`: the registers are views of its state (index and slice
them as lists; compare a whole one as `list(...)`) and the RAM is the
`mem` bytearray, shared in place. `r5900.py` builds the library with cargo
on first use, and again when its sources are newer, into the repository's
`target/r5900/` (`R5900_TARGET` moves it). Use `python3`: PyPy's ctypes
calls make it slower.

It runs the game's whole level update (`level_change` 0x1adc70) on a
savestate's RAM, about a million instructions through 267 functions, at
about 70 updates a second (2026-11-06). From the owner's C1D02A robot-lure
state, every one of the 79 actors' positions, clips and frames equals the
PS2 trace's for all 1,800 of its updates, Nick's random idle fidgets
included (the RAM carries `rand()`'s state). The Python machine it
replaced ran about 0.5 updates a second; the cases below came out byte
for byte the same from both, in both rounding modes.

Each `diff_*.py` script builds random inputs for one game function, runs it
and prints JSON lines; `crates/rlh-game/tests/differential.rs` runs the
script and compares every case with the port:

    RLH_DATA=/path/to/RLH cargo test -p rlh-game --test differential -- --ignored

Arithmetic follows the PS2 (audit finding 42): registers hold bit
patterns, results round toward zero and flush below 2^-126, denormal
inputs read as zero, the FPU's adder keeps one guard bit of the smaller
operand (with it, the game's own boot routine gives sine and cosine tables
equal bit for bit to a savestate's RAM), a multiply-add rounds its product
first, and a division by zero gives the signed largest float. VU0's adds
are exact, then rounded toward zero (no guard bit: the interpreter's
model, not checked against the PS2). The differential tests run it that
way by default, and the camera rules and the spline maths match it bit
for bit (`rlh_game::core::ps2`, audit-7). `R5900_ROUNDING=nearest`
(`RLH_R5900_ROUNDING=nearest` for the tests) rounds to nearest and adds
exactly instead, keeping the rest: a rule written in plain `f32` must then
match the original operation for operation. `RLH_R5900_CASES` moves the
tests' cache of cases (a mutation run's copied trees share it).

`python3` (stdlib) and cargo are needed. Nothing here reads or stores game
data beyond loading the executable at run time.

| Script | Original function | Port |
|---|---|---|
| `diff_ambience.py` | Ambience sampler `ambience_for_actor` 0x128b28 | `rlh_game::world::ambience::sample` |
| `diff_follow_camera.py` | Follow camera (class 0x43 in `camera_track` 0x111908, `camera_follow_distance` 0x111570, `camera_follow_probe` 0x110ee0) in open space, with L2, R2 and the right stick | `rlh_game::FollowCamera::tick` |
| `diff_lock_camera.py` | Lock-on view (case 0x49 of `camera_track` 0x111908) in open space | `rlh_game::camera::lock::LockCamera::update` |
| `diff_camera_apply.py` | Camera blend `camera_apply` 0x1100c8 | `rlh_game::camera::blend::Blend::apply` |
| `diff_scene_camera.py` | Look point `camera_look_point` 0x1108b0; the face camera (case 0x4a) | `rlh_game::camera::scene::{look_point, face}` |
| `diff_spline_nearest.py` | Spline search `path_spline_nearest` 0x193868 (helpers 0x1d73b8-0x1d8ba0) | `rlh_game::spline::Spline::nearest` |
| `diff_camera_frames.py` | The lock-on camera's frames `actor_face_direction` 0x18c268 and `actor_matrix_look_along` 0x18c0a0; the probe's matrix turn `vec3_components_mul_matrix_transposed` 0x1b7978, on random vectors | `rlh_game::camera::view::{Frame::facing, Frame::aiming, turn}` |
| `diff_libm.py` | `acosf` 0x282620, `sinf` 0x281e40, `cosf` 0x281d58; the view window `camera_set_view_window` 0x19fdf0 | `rlh_game::core::libm`, `rlh_game::camera::view::view_window` |
| `diff_expf.py` | `expf` 0x282948 | `rlh_game::core::libm::expf` |
| `diff_asinf.py` | `asinf` 0x282720 | `rlh_game::core::libm::asinf` |
