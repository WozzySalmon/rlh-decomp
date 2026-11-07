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
mod vu0;

use std::fmt::Write as _;

/// The address a call returns to: reaching it ends a run.
pub const RETURN: u32 = 0x0FF0_0000;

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
        let a = (a & 0x1FFF_FFFF) as usize;
        if a + 16 > self.mem.len() {
            return Err(format!("address {a:#x} outside RAM"));
        }
        Ok(a)
    }

    /// `n` bytes at `a`, little-endian.
    pub fn rd(&self, a: u32, n: usize) -> Res<u64> {
        let a = self.addr(a)?;
        let mut word = [0u8; 8];
        word[..n].copy_from_slice(&self.mem[a..a + n]);
        Ok(u64::from_le_bytes(word))
    }

    pub fn wr(&mut self, a: u32, n: usize, v: u64) -> Res<()> {
        let a = self.addr(a)?;
        self.mem[a..a + n].copy_from_slice(&v.to_le_bytes()[..n]);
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
    fn run(&mut self, watch: &[u32], stubs: &[u32]) -> Res<i32> {
        let (mut pc, mut npc) = (self.s.pc, self.s.npc);
        let result = loop {
            if pc == RETURN {
                break Ok(0);
            }
            if self.s.resumed == 0 {
                self.s.steps += 1;
                if self.s.steps > self.s.max_steps {
                    break Err("step limit".to_string());
                }
                if watch.contains(&pc) {
                    self.s.resumed = 1;
                    break Ok(1);
                }
            }
            self.s.resumed = 0;
            if stubs.contains(&pc) {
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

/// Runs from `state.pc` (see [`Machine::run`] for the codes).
///
/// # Safety
/// `state` and `mem` as for `with_machine`; `watch` and `stubs` point to
/// `nwatch` and `nstubs` addresses.
#[unsafe(no_mangle)]
pub unsafe extern "C" fn r5900_run(
    state: *mut State,
    mem: *mut u8,
    len: usize,
    watch: *const u32,
    nwatch: usize,
    stubs: *const u32,
    nstubs: usize,
) -> i32 {
    // SAFETY: the caller's contract.
    let (watch, stubs) = unsafe {
        (
            std::slice::from_raw_parts(watch, nwatch),
            std::slice::from_raw_parts(stubs, nstubs),
        )
    };
    // SAFETY: the caller's contract.
    unsafe { with_machine(state, mem, len, |m| m.run(watch, stubs)) }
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
        with_machine(state, mem, len, |m| {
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
