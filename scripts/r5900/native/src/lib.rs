//! The R5900 interpreter's machine: `../r5900.py`'s state, run by Rust.
//!
//! `r5900.py` keeps the registers in Python lists and the RAM in a
//! bytearray; for a run it copies the registers into a [`State`] and hands
//! the RAM over in place. [`r5900_run`] runs from `pc` until the function
//! returns (to `RETURN`), reaches a watched or stubbed address (Python runs
//! the callback or stub, then resumes) or stops on something it doesn't
//! support. Every rule is the one `r5900.py` stated (the README): integer
//! results as Python's unbounded integers give them, floats through
//! [`float`].

mod cop;
mod cpu;
pub mod float;
pub mod scrub;
mod vu0;

use std::fmt::Write as _;

/// The address a call returns to: reaching it ends a run.
pub const RETURN: u32 = 0x0FF0_0000;

/// The PS2's hardware as plain memory past the RAM, when the RAM is long
/// enough (this repository's addition, for replaying the draw pass): the
/// EE's registers 0x10000000-0x1000ffff at `IO_AT`, the GS's privileged
/// registers 0x12000000-0x12001fff at `GS_AT` and the 16 KB scratchpad
/// 0x70000000 at `SPR_AT`. Nothing behind them runs: a DMA channel's
/// transfer is done as soon as it is started. Its CHCR STR bit clears, its
/// D_STAT CIS bit sets (the checker runs the interrupt handler) and, in
/// chain mode, CHCR's TAG field reads as an end tag with IRQ set. D_STAT's
/// low bits clear and its mask bits flip where a write has a 1, as on the
/// PS2.
pub const IO_AT: usize = 0x0220_0000;
pub const GS_AT: usize = 0x0221_0000;
pub const SPR_AT: usize = 0x0221_2000;
pub const MAPPED_END: usize = 0x0221_6000;
/// The DMA channels' CHCR registers, as offsets from 0x10000000.
const CHCR: [usize; 10] = [0x8000, 0x9000, 0xA000, 0xB000, 0xB400, 0xC000, 0xC400, 0xC800, 0xD000, 0xD400];
/// D_STAT, as an offset from 0x10000000.
const D_STAT: usize = 0xE010;

/// The registers, shared with `r5900.py`'s `ctypes` copy of this layout.
#[repr(C)]
pub struct State {
    pub r: [u64; 32],
    pub rh: [u64; 32],
    pub hi: u64,
    pub lo: u64,
    pub hi1: u64,
    pub lo1: u64,
    pub steps: u64,
    pub max_steps: u64,
    /// The coverage marks' bytes (0: none), one per instruction from
    /// `cov_lo` to `cov_hi` ([`RAN`], [`BRANCHED`], [`WENT_ON`]).
    pub cov: u64,
    pub acc: [f64; 4],
    pub facc: f64,
    pub q: f64,
    pub i: f64,
    pub f: [u32; 32],
    pub vf: [[u32; 4]; 32],
    pub vi: [u32; 16],
    pub status: u32,
    pub pc: u32,
    pub npc: u32,
    /// A single step's branch target.
    pub target: u32,
    pub cov_lo: u32,
    pub cov_hi: u32,
    /// VU0's random number register R: 0x3f800000 and 23 bits of state
    /// (`VRINIT`, `VRNEXT`). Like the RAM it outlives a call: `reset` in
    /// `r5900.py` keeps it.
    pub vu_r: u32,
    pub fcc: u8,
    pub nearest: u8,
    /// Resuming after a watch callback: this pc's step is counted and
    /// its watch run.
    pub resumed: u8,
    pub pad: u8,
    /// The message of a stop on something unsupported (NUL-terminated).
    pub msg: [u8; 160],
}

/// What one instruction asks of the program counter.
#[derive(Debug, PartialEq, Eq)]
pub enum Next {
    /// The next instruction.
    On,
    /// A branch or jump to here, after its delay slot.
    To(u32),
    /// A likely branch not taken: its delay slot is skipped.
    Skip,
}

pub type Res<T> = Result<T, String>;

/// Coverage marks: the instruction ran; it branched or jumped; it went on
/// to the next (a branch not taken, or any other instruction).
pub const RAN: u8 = 1;
pub const BRANCHED: u8 = 2;
pub const WENT_ON: u8 = 4;

/// The machine for one run: the registers and the RAM.
pub struct Machine<'a> {
    pub s: &'a mut State,
    pub mem: &'a mut [u8],
    pub nearest: bool,
    /// The coverage marks (empty: none kept).
    pub cov: &'a mut [u8],
    /// The swap checker's stack scrub (none: no scrub), [`scrub`].
    pub scrub: Option<&'a mut scrub::Scrub>,
}

/// Sign-extends a word's low 32 bits to 64 (`sx(v, 32)` kept as 64 bits).
pub const fn sx32(v: u64) -> u64 {
    v as u32 as i32 as i64 as u64
}

impl Machine<'_> {
    fn mark(&mut self, pc: u32, marks: u8) {
        if (self.s.cov_lo..self.s.cov_hi).contains(&pc)
            && let Some(m) = self.cov.get_mut(((pc - self.s.cov_lo) / 4) as usize)
        {
            *m |= marks;
        }
    }

    fn addr(&self, a: u32) -> Res<usize> {
        if self.mem.len() >= MAPPED_END + 16 {
            if a & 0xF000_0000 == 0x7000_0000 {
                return Ok(SPR_AT + (a & 0x3FFF) as usize);
            }
            let p = (a & 0x1FFF_FFFF) as usize;
            if (0x1000_0000..0x1001_0000).contains(&p) {
                return Ok(IO_AT + (p - 0x1000_0000));
            }
            if (0x1200_0000..0x1200_2000).contains(&p) {
                return Ok(GS_AT + (p - 0x1200_0000));
            }
        }
        let a = (a & 0x1FFF_FFFF) as usize;
        if a + 16 > self.mem.len() {
            return Err(format!("address {a:#x} outside RAM"));
        }
        Ok(a)
    }

    /// `n` bytes at `a`, little-endian.
    pub fn rd(&self, a: u32, n: usize) -> Res<u64> {
        let a = self.addr(a)?;
        let m = &self.mem[a..a + n];
        // The common sizes as fixed-size reads: a copy of n bytes was a memcpy call on every load and every
        // instruction fetch (2026-11-09); the same bytes either way.
        Ok(match n {
            4 => u64::from(u32::from_le_bytes(m.try_into().unwrap())),
            8 => u64::from_le_bytes(m.try_into().unwrap()),
            2 => u64::from(u16::from_le_bytes(m.try_into().unwrap())),
            1 => u64::from(m[0]),
            _ => {
                let mut word = [0u8; 8];
                word[..n].copy_from_slice(m);
                u64::from_le_bytes(word)
            }
        })
    }

    /// A store to the EE's registers at `a` (an offset in `mem`), as the
    /// note on `IO_AT` says.
    fn io_write(&mut self, a: usize, n: usize, v: u64) {
        let word = |m: &[u8], at: usize| u32::from_le_bytes(m[at..at + 4].try_into().unwrap());
        let reg = (a - IO_AT) & !3;
        if reg == D_STAT && n == 4 {
            let (old, v) = (word(self.mem, a), v as u32);
            let new = (old & !(v & 0xFFFF)) & 0xFFFF | ((old ^ v) & 0xFFFF_0000);
            self.mem[a..a + 4].copy_from_slice(&new.to_le_bytes());
            return;
        }
        self.mem[a..a + n].copy_from_slice(&v.to_le_bytes()[..n]);
        if let Some(ch) = CHCR.iter().position(|&c| c == reg) {
            let at = IO_AT + reg;
            let mut chcr = word(self.mem, at);
            if chcr & 0x100 != 0 {
                chcr &= !0x100;
                if chcr & 0xC == 4 {
                    chcr |= 0xF000_0000;
                }
                self.mem[at..at + 4].copy_from_slice(&chcr.to_le_bytes());
                let st = IO_AT + D_STAT;
                let stat = word(self.mem, st) | 1 << ch;
                self.mem[st..st + 4].copy_from_slice(&stat.to_le_bytes());
            }
        }
    }

    pub fn wr(&mut self, a: u32, n: usize, v: u64) -> Res<()> {
        let a = self.addr(a)?;
        if (IO_AT..IO_AT + 0x1_0000).contains(&a) {
            self.io_write(a, n, v);
        } else {
            let m = &mut self.mem[a..a + n];
            match n {
                4 => m.copy_from_slice(&(v as u32).to_le_bytes()),
                8 => m.copy_from_slice(&v.to_le_bytes()),
                2 => m.copy_from_slice(&(v as u16).to_le_bytes()),
                1 => m[0] = v as u8,
                _ => m.copy_from_slice(&v.to_le_bytes()[..n]),
            }
        }
        if let Some(sc) = self.scrub.as_deref_mut() {
            sc.wrote(a as u32, n as u32);
        }
        Ok(())
    }

    pub fn rd32(&self, a: u32) -> Res<u32> {
        self.rd(a, 4).map(|v| v as u32)
    }

    /// Writes a general register (r0 stays 0).
    pub const fn set(&mut self, i: usize, v: u64) {
        if i != 0 {
            self.s.r[i] = v;
        }
    }

    pub const fn set32(&mut self, i: usize, v: u64) {
        self.set(i, sx32(v));
    }

    pub fn bits(&self, x: f64) -> u32 {
        float::bits(x, self.nearest)
    }

    pub fn r32f(&self, x: f64) -> f64 {
        float::r32f(x, self.nearest)
    }

    /// Runs until the call returns or stops: 0 returned, 1 at a watched
    /// address (its step counted), 2 at a stubbed one, 3 unsupported.
    /// `watch` and `stubs` are sorted. A scrub action at an address comes
    /// before its watch, once (not again on resuming).
    fn run(&mut self, watch: &[u32], stubs: &[u32]) -> Res<i32> {
        let (mut pc, mut npc) = (self.s.pc, self.s.npc);
        // A bit per word address modulo 4096, set for each watched and stubbed address: where it is clear neither
        // search can find pc, so they are skipped (2026-11-09: the two searches were 7% of a replay).
        let mut near = [0u64; 64];
        for &a in watch.iter().chain(stubs) {
            near[((a >> 2) as usize >> 6) & 63] |= 1 << ((a >> 2) & 63);
        }
        let maybe = |pc: u32| near[((pc >> 2) as usize >> 6) & 63] & (1 << ((pc >> 2) & 63)) != 0;
        let result = loop {
            if pc == RETURN {
                break Ok(0);
            }
            if self.s.resumed == 0 {
                self.s.steps += 1;
                if self.s.steps > self.s.max_steps {
                    break Err("step limit".to_string());
                }
                if let Some(sc) = self.scrub.as_deref_mut()
                    && sc.hooked(pc)
                {
                    sc.act(pc, &self.s.r, self.mem);
                }
                if maybe(pc) && watch.binary_search(&pc).is_ok() {
                    self.s.resumed = 1;
                    break Ok(1);
                }
            }
            self.s.resumed = 0;
            if maybe(pc) && stubs.binary_search(&pc).is_ok() {
                break Ok(2);
            }
            let insn = match self.rd32(pc) {
                Ok(insn) => insn,
                Err(e) => break Err(e),
            };
            match self.step(insn, pc) {
                Ok(Next::On) => {
                    self.mark(pc, RAN | WENT_ON);
                    (pc, npc) = (npc, npc.wrapping_add(4));
                }
                Ok(Next::Skip) => {
                    self.mark(pc, RAN | WENT_ON);
                    (pc, npc) = (npc.wrapping_add(4), npc.wrapping_add(8));
                }
                Ok(Next::To(target)) => {
                    self.mark(pc, RAN | BRANCHED);
                    let slot = match self.rd32(npc) {
                        Ok(slot) => slot,
                        Err(e) => break Err(e),
                    };
                    match self.step(slot, npc) {
                        Ok(Next::On) => {}
                        Ok(_) => break Err(format!("branch in delay slot at {npc:#x}")),
                        Err(e) => break Err(e),
                    }
                    self.mark(npc, RAN);
                    (pc, npc) = (target, target.wrapping_add(4));
                }
                Err(e) => break Err(e),
            }
        };
        (self.s.pc, self.s.npc) = (pc, npc);
        result
    }
}

fn message(state: &mut State, text: &str) {
    let mut s = String::new();
    let _ = write!(s, "{text}");
    let bytes = s.as_bytes();
    let n = bytes.len().min(state.msg.len() - 1);
    state.msg[..n].copy_from_slice(&bytes[..n]);
    state.msg[n] = 0;
}

/// Runs `f` on the machine, turning an unsupported stop or a panic (a NaN
/// result) into code 3 with its message.
///
/// # Safety
/// `state` points to a `State` and `mem` to `len` writable bytes, and a
/// nonzero `state.cov` to a byte for each instruction from `cov_lo` to
/// `cov_hi`, none used elsewhere during the call.
unsafe fn with_machine(
    state: *mut State,
    mem: *mut u8,
    len: usize,
    scrub: Option<&mut scrub::Scrub>,
    f: impl FnOnce(&mut Machine) -> Res<i32>,
) -> i32 {
    // SAFETY: the caller's contract.
    let (state, mem) = unsafe { (&mut *state, std::slice::from_raw_parts_mut(mem, len)) };
    let nearest = state.nearest != 0;
    let marks = (state.cov_hi.saturating_sub(state.cov_lo) / 4) as usize;
    let cov: &mut [u8] = if state.cov == 0 {
        &mut []
    } else {
        // SAFETY: the caller's contract: a nonzero `cov` points to one
        // byte per instruction of the range.
        unsafe { std::slice::from_raw_parts_mut(state.cov as *mut u8, marks) }
    };
    let outcome = std::panic::catch_unwind(std::panic::AssertUnwindSafe(|| {
        let mut m = Machine {
            s: &mut *state,
            mem,
            nearest,
            cov,
            scrub,
        };
        f(&mut m)
    }));
    match outcome {
        Ok(Ok(code)) => code,
        Ok(Err(e)) => {
            message(state, &e);
            3
        }
        Err(panic) => {
            let text = panic
                .downcast_ref::<&str>()
                .map(ToString::to_string)
                .or_else(|| panic.downcast_ref::<String>().cloned())
                .unwrap_or_else(|| "panic".to_string());
            message(state, &text);
            3
        }
    }
}

/// Runs from `state.pc` (see [`Machine::run`] for the codes), with the
/// scrub `scrub` (null: none), whose whole window counts as written.
///
/// # Safety
/// `state` and `mem` as for `with_machine`; `watch` and `stubs` point to
/// `nwatch` and `nstubs` sorted addresses; `scrub` is null or from
/// [`r5900_scrub_new`], not used elsewhere during the call.
#[unsafe(no_mangle)]
pub unsafe extern "C" fn r5900_run(
    state: *mut State,
    mem: *mut u8,
    len: usize,
    watch: *const u32,
    nwatch: usize,
    stubs: *const u32,
    nstubs: usize,
    scrub: *mut scrub::Scrub,
) -> i32 {
    // SAFETY: the caller's contract.
    let (watch, stubs) = unsafe {
        (
            std::slice::from_raw_parts(watch, nwatch),
            std::slice::from_raw_parts(stubs, nstubs),
        )
    };
    // SAFETY: the caller's contract: null or a live scrub of ours.
    let mut scrub = unsafe { scrub.as_mut() };
    if let Some(sc) = scrub.as_deref_mut() {
        sc.dirty_all();
    }
    // SAFETY: the caller's contract.
    unsafe { with_machine(state, mem, len, scrub, |m| m.run(watch, stubs)) }
}

/// A stack scrub clearing the `dead` bytes below sp, with its zero-tracking
/// window `[win_lo, win_hi)` (the stack); free it with `r5900_scrub_free`.
#[unsafe(no_mangle)]
pub extern "C" fn r5900_scrub_new(dead: u32, win_lo: u32, win_hi: u32) -> *mut scrub::Scrub {
    Box::into_raw(Box::new(scrub::Scrub::new(dead, win_lo, win_hi)))
}

/// # Safety
/// `scrub` is from [`r5900_scrub_new`] and not used again.
#[unsafe(no_mangle)]
pub unsafe extern "C" fn r5900_scrub_free(scrub: *mut scrub::Scrub) {
    if !scrub.is_null() {
        // SAFETY: the caller's contract.
        drop(unsafe { Box::from_raw(scrub) });
    }
}

/// Sets the checked functions' entries (cleared on entry and on the call's
/// return) and the readers (cleared on entry).
///
/// # Safety
/// `scrub` is from [`r5900_scrub_new`]; `entries` and `readers` point to
/// `nentries` and `nreaders` addresses.
#[unsafe(no_mangle)]
pub unsafe extern "C" fn r5900_scrub_set(
    scrub: *mut scrub::Scrub,
    entries: *const u32,
    nentries: usize,
    readers: *const u32,
    nreaders: usize,
) {
    // SAFETY: the caller's contract.
    unsafe {
        (*scrub).set(
            std::slice::from_raw_parts(entries, nentries),
            std::slice::from_raw_parts(readers, nreaders),
        );
    }
}

/// Whether the `n` bytes at `a` and at `b` are the same (a memcmp: the
/// swap checker compares the two machines' RAM after every update).
///
/// # Safety
/// `a` and `b` point to `n` readable bytes.
#[unsafe(no_mangle)]
pub unsafe extern "C" fn r5900_memeq(a: *const u8, b: *const u8, n: usize) -> i32 {
    // SAFETY: the caller's contract.
    let (a, b) = unsafe { (std::slice::from_raw_parts(a, n), std::slice::from_raw_parts(b, n)) };
    i32::from(a == b)
}

/// The calls whose return the scrub still waits for.
///
/// # Safety
/// `scrub` is from [`r5900_scrub_new`].
#[unsafe(no_mangle)]
pub unsafe extern "C" fn r5900_scrub_pending(scrub: *const scrub::Scrub) -> usize {
    // SAFETY: the caller's contract.
    unsafe { (*scrub).pending_count() }
}

/// One instruction `insn` at `pc`: 0 on, 1 a branch to `state.target`, 2 a
/// likely branch's skip, 3 unsupported.
///
/// # Safety
/// As for [`r5900_run`].
#[unsafe(no_mangle)]
pub unsafe extern "C" fn r5900_step(
    state: *mut State,
    mem: *mut u8,
    len: usize,
    insn: u32,
    pc: u32,
) -> i32 {
    // SAFETY: the caller's contract.
    unsafe {
        with_machine(state, mem, len, None, |m| {
            Ok(match m.step(insn, pc)? {
                Next::On => 0,
                Next::To(target) => {
                    m.s.target = target;
                    1
                }
                Next::Skip => 2,
            })
        })
    }
}

/// The size of [`State`], for `r5900.py` to check its copy of the layout.
#[unsafe(no_mangle)]
pub extern "C" fn r5900_state_size() -> usize {
    std::mem::size_of::<State>()
}
