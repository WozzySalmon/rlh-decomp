//! The swap checker's stack scrub, run inside the machine (this repository's
//! addition; the port's copy has none).
//!
//! `swap_check.py`'s `StackScrub` clears the dead stack (the `dead` bytes
//! below sp) on entry to each checked function and again when that call
//! returns, and `GARBAGE_READERS` clear it on entry to a few original
//! functions that read stack nothing wrote. In Python each of those was a
//! watch: the machine stopped, Python zeroed 64 KB and resumed. Here the
//! machine does the same itself, in the same order (a return first, then an
//! entry, then a reader), before any Python watch at that address.
//!
//! Zeroing is limited to what can be nonzero: within `[win_lo, win_hi)` (the
//! stack) the machine keeps the range written since it was last zeroed
//! (`dirty`), and everything else in the window is zero. Every run starts
//! with the whole window dirty, since Python may have written it between
//! runs. The memory after a scrub is the same as after Python's.

use std::collections::HashMap;

/// The highest pc the bitmap covers (the machine's RAM).
const CODE_END: u32 = 0x0220_0000;

pub struct Scrub {
    dead: u32,
    win_lo: u32,
    win_hi: u32,
    /// The window's bytes that may be nonzero: `[dlo, dhi)`, empty when
    /// `dlo >= dhi`.
    dlo: u32,
    dhi: u32,
    /// One bit per word address: an entry, a reader or a pending return.
    hooked: Vec<u64>,
    entries: Vec<u32>,
    readers: Vec<u32>,
    /// Return address -> the stack pointers of the calls returning there
    /// (`StackScrub.pending`).
    pending: HashMap<u32, Vec<u32>>,
    /// One bit per 4 KB page the machine wrote (stores and scrubs) since
    /// `take_pages`: the checker compares only those pages.
    pages: Vec<u64>,
}

/// Pages of 4 KB.
pub const PAGE: u32 = 12;

impl Scrub {
    pub fn new(dead: u32, win_lo: u32, win_hi: u32) -> Self {
        Self {
            dead,
            win_lo,
            win_hi,
            dlo: win_lo,
            dhi: win_hi,
            hooked: vec![0; (CODE_END / 4 / 64 + 1) as usize],
            entries: Vec::new(),
            readers: Vec::new(),
            pending: HashMap::new(),
            pages: vec![0; (CODE_END >> PAGE).div_ceil(64) as usize + 1],
        }
    }

    fn bit(&mut self, pc: u32, on: bool) {
        if pc >= CODE_END || pc & 3 != 0 {
            return;
        }
        let (word, b) = ((pc / 4 / 64) as usize, (pc / 4) % 64);
        if on {
            self.hooked[word] |= 1 << b;
        } else {
            self.hooked[word] &= !(1 << b);
        }
    }

    pub fn set(&mut self, entries: &[u32], readers: &[u32]) {
        self.entries = entries.to_vec();
        self.entries.sort_unstable();
        self.readers = readers.to_vec();
        self.readers.sort_unstable();
        for &pc in entries.iter().chain(readers) {
            self.bit(pc, true);
        }
    }

    /// Whether `pc` needs `act` (one bit test).
    #[inline]
    pub fn hooked(&self, pc: u32) -> bool {
        pc < CODE_END && self.hooked[(pc / 4 / 64) as usize] & (1 << ((pc / 4) % 64)) != 0
    }

    /// Everything in the window may be nonzero.
    pub fn dirty_all(&mut self) {
        (self.dlo, self.dhi) = (self.win_lo, self.win_hi);
    }

    fn page(&mut self, a: u32) {
        let p = (a >> PAGE) as usize;
        if let Some(w) = self.pages.get_mut(p / 64) {
            *w |= 1 << (p % 64);
        }
    }

    fn pages_of(&mut self, lo: u32, hi: u32) {
        if lo < hi {
            for p in (lo >> PAGE)..=((hi - 1) >> PAGE) {
                self.page(p << PAGE);
            }
        }
    }

    /// The written pages' bits (one u64 per 64 pages), cleared.
    pub fn take_pages(&mut self, out: &mut [u64]) {
        let n = out.len().min(self.pages.len());
        out[..n].copy_from_slice(&self.pages[..n]);
        self.pages.fill(0);
    }

    /// A store of `n` bytes at `a` (the masked address).
    #[inline]
    pub fn wrote(&mut self, a: u32, n: u32) {
        self.page(a);
        if (a + n - 1) >> PAGE != a >> PAGE {
            self.page(a + n - 1);
        }
        if a >= self.win_lo && a < self.win_hi {
            if self.dlo >= self.dhi {
                (self.dlo, self.dhi) = (a, a + n);
            } else {
                self.dlo = self.dlo.min(a);
                self.dhi = self.dhi.max(a + n);
            }
        }
    }

    /// Zeroes the `dead` bytes below `sp`, as Python's
    /// `mem[sp - dead:sp] = bytes(dead)`.
    fn zero(&mut self, mem: &mut [u8], sp: u32) {
        let lo = sp.saturating_sub(self.dead);
        let hi = sp;
        if lo >= self.win_lo && hi <= self.win_hi {
            let (a, b) = (lo.max(self.dlo), hi.min(self.dhi));
            if a < b {
                mem[a as usize..b as usize].fill(0);
                self.pages_of(a, b);
            }
            // What stays possibly nonzero: the dirty range less [lo, hi),
            // kept whole if [lo, hi) falls inside it.
            if self.dlo >= self.dhi || (lo <= self.dlo && hi >= self.dhi) {
                (self.dlo, self.dhi) = (0, 0);
            } else if lo <= self.dlo && hi > self.dlo {
                self.dlo = hi;
            } else if lo < self.dhi && hi >= self.dhi {
                self.dhi = lo;
            }
        } else {
            let (a, b) = (lo as usize, (hi as usize).min(mem.len()));
            if a < b {
                mem[a..b].fill(0);
                self.pages_of(a as u32, b as u32);
            }
            // A zeroed part of the window: nothing to note (zero stays zero
            // whether or not it is in the dirty range).
        }
    }

    /// What `pc` asks for: a pending return, then an entry, then a reader.
    pub fn act(&mut self, pc: u32, r: &[u64; 32], mem: &mut [u8]) {
        let sp = r[29] as u32;
        if let Some(frames) = self.pending.get_mut(&pc) {
            if let Some(k) = frames.iter().position(|&f| f == sp) {
                frames.remove(k);
            } else {
                frames.pop();
            }
            let empty = frames.is_empty();
            if empty {
                self.pending.remove(&pc);
            }
            self.zero(mem, sp);
            if empty && self.entries.binary_search(&pc).is_err() && self.readers.binary_search(&pc).is_err() {
                self.bit(pc, false);
            }
        }
        if self.entries.binary_search(&pc).is_ok() {
            let ra = r[31] as u32;
            self.zero(mem, sp);
            let frames = self.pending.entry(ra).or_default();
            if !frames.contains(&sp) {
                frames.push(sp);
            }
            self.bit(ra, true);
        }
        if self.readers.binary_search(&pc).is_ok() {
            self.zero(mem, sp);
        }
    }

    /// Pending returns, for a test to compare with Python's.
    pub fn pending_count(&self) -> usize {
        self.pending.values().map(Vec::len).sum()
    }
}
