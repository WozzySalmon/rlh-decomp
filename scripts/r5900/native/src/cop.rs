//! The EE FPU (COP1) and the MMI instructions seen so far.

use crate::float::{SIGN, add, divide, val};
use crate::{Machine, Next, Res, sx32};

const M64: u64 = u64::MAX;

impl Machine<'_> {
    pub fn cop1(&mut self, i: u32, pc: u32, br: u32) -> Res<Next> {
        let rs = (i >> 21) & 31;
        let ft = ((i >> 16) & 31) as usize;
        let fs = ((i >> 11) & 31) as usize;
        let fd = ((i >> 6) & 31) as usize;
        let nearest = self.nearest;
        match rs {
            0 => {
                self.set32(ft, self.s.f[fs].into());
                return Ok(Next::On);
            }
            4 => {
                self.s.f[fs] = self.s.r[ft] as u32;
                return Ok(Next::On);
            }
            2 => {
                self.set(ft, 0);
                return Ok(Next::On);
            }
            6 => return Ok(Next::On),
            8 => {
                let (tf, likely) = (ft & 1 != 0, ft & 2 != 0);
                return Ok(if (self.s.fcc != 0) == tf {
                    Next::To(br)
                } else if likely {
                    Next::Skip
                } else {
                    Next::On
                });
            }
            0x14 if i & 0x3F == 0x20 => {
                self.s.f[fd] = self.bits(f64::from(self.s.f[fs] as i32));
                return Ok(Next::On);
            }
            0x10 => {}
            _ => return Err(format!("COP1 rs {rs:#x} at {pc:#x}")),
        }
        let (fsb, ftb) = (self.s.f[fs], self.s.f[ft]);
        let (a, b) = (val(fsb), val(ftb));
        // A multiply-add's product, rounded before the add.
        let ab = || self.bits(a * b);
        let acc = self.bits(self.s.facc);
        let f = i & 0x3F;
        match f {
            0x00 => self.s.f[fd] = add(fsb, ftb, nearest),
            0x01 => self.s.f[fd] = add(fsb, ftb ^ SIGN, nearest),
            0x02 => self.s.f[fd] = self.bits(a * b),
            0x03 => self.s.f[fd] = divide(a, b, fsb, ftb, nearest),
            0x04 => self.s.f[fd] = self.bits(b.abs().sqrt()),
            0x05 => self.s.f[fd] = fsb & !SIGN,
            0x06 => self.s.f[fd] = fsb,
            0x07 => self.s.f[fd] = fsb ^ SIGN,
            0x16 => self.s.f[fd] = divide(a, b.abs().sqrt(), fsb, ftb, nearest),
            // The accumulator's adds go through the same adder (inferred).
            0x18 => self.s.facc = val(add(fsb, ftb, nearest)),
            0x19 => self.s.facc = val(add(fsb, ftb ^ SIGN, nearest)),
            0x1A => self.s.facc = val(ab()),
            0x1C => self.s.f[fd] = add(acc, ab(), nearest),
            0x1D => self.s.f[fd] = add(acc, ab() ^ SIGN, nearest),
            0x1E => self.s.facc = val(add(acc, ab(), nearest)),
            0x1F => self.s.facc = val(add(acc, ab() ^ SIGN, nearest)),
            0x24 => {
                self.s.f[fd] = if a.abs() < 2_147_483_648.0 {
                    a.trunc() as i64 as u32
                } else if a > 0.0 {
                    0x7FFF_FFFF
                } else {
                    0x8000_0000
                };
            }
            0x28 => self.s.f[fd] = if a >= b { fsb } else { ftb },
            0x29 => self.s.f[fd] = if a <= b { fsb } else { ftb },
            0x30 => self.s.fcc = 0,
            0x32 => self.s.fcc = u8::from(a == b),
            0x34 => self.s.fcc = u8::from(a < b),
            0x36 => self.s.fcc = u8::from(a <= b),
            _ => return Err(format!("COP1.S {f:#x} at {pc:#x}")),
        }
        Ok(Next::On)
    }

    /// Writes a 128-bit result: `lo` to the register, `hi` to its upper
    /// half (r0 stays 0).
    fn set128(&mut self, rd: usize, lo: u64, hi: u64) {
        if rd != 0 {
            self.s.rh[rd] = hi;
        }
        self.set(rd, lo);
    }

    pub fn mmi(&mut self, i: u32, pc: u32) -> Res<()> {
        let f = i & 0x3F;
        let rs = ((i >> 21) & 31) as usize;
        let rt = ((i >> 16) & 31) as usize;
        let rd = ((i >> 11) & 31) as usize;
        let sub = (i >> 6) & 31;
        let (a, b) = (self.s.r[rs], self.s.r[rt]);
        match (f, sub) {
            (0x00, _) => {
                // MADD
                let acc =
                    (i128::from(self.s.hi as u32 as i32) << 32) | i128::from(self.s.lo as u32);
                let acc = acc + i128::from(i64::from(a as u32 as i32) * i64::from(b as u32 as i32));
                self.s.lo = sx32(acc as u64);
                self.s.hi = sx32((acc >> 32) as u64);
                self.set(rd, self.s.lo);
            }
            (0x18 | 0x19, _) => {
                let (lo, hi) = crate::cpu::multiply(f == 0x18, a, b);
                (self.s.lo1, self.s.hi1) = (lo, hi);
                self.set(rd, lo);
            }
            (0x1A | 0x1B, _) => (self.s.lo1, self.s.hi1) = crate::cpu::divide(f == 0x1A, a, b),
            (0x10, _) => self.set(rd, self.s.hi1),
            (0x12, _) => self.set(rd, self.s.lo1),
            (0x11, _) => self.s.hi1 = a,
            (0x13, _) => self.s.lo1 = a,
            (0x09, 0x0E) => {
                // PCPYLD
                self.s.rh[rd] = a;
                self.set(rd, b);
            }
            (0x29, 0x0E) => {
                // PCPYUD
                let lo = self.s.rh[rs];
                self.s.rh[rd] = self.s.rh[rt];
                self.set(rd, lo);
            }
            (0x29, 0x1B) => {
                // PCPYH
                let rep = |h: u64| h | h << 16 | h << 32 | h << 48;
                let (lo, hi) = (b & 0xFFFF, self.s.rh[rt] & 0xFFFF);
                self.s.rh[rd] = if rd != 0 { rep(hi) } else { 0 };
                self.set(rd, rep(lo));
            }
            (0x08, 0x01 | 0x09) => {
                // PSUBW, PSUBB: four word or sixteen byte lanes, each
                // wrapping (libc's `strcmp` 0x28e068, `strlen` 0x28e2c0)
                let lanes = |x: u64, y: u64| {
                    if sub == 0x01 {
                        let w = |v: u64, k: u32| (v >> k) as u32;
                        u64::from(w(x, 0).wrapping_sub(w(y, 0)))
                            | u64::from(w(x, 32).wrapping_sub(w(y, 32))) << 32
                    } else {
                        u64::from_le_bytes(std::array::from_fn(|k| {
                            x.to_le_bytes()[k].wrapping_sub(y.to_le_bytes()[k])
                        }))
                    }
                };
                self.set128(rd, lanes(a, b), lanes(self.s.rh[rs], self.s.rh[rt]));
            }
            (0x09, 0x1E) => {
                // PEXEW: words 0 and 2 of rt exchanged (RenderWare's GS
                // packets; this repository's addition)
                let hi = self.s.rh[rt];
                let lo = (b & 0xFFFF_FFFF_0000_0000) | (hi & 0xFFFF_FFFF);
                let hi = (hi & 0xFFFF_FFFF_0000_0000) | (b & 0xFFFF_FFFF);
                self.set128(rd, lo, hi);
            }
            (0x08, 0x13) => {
                // PPACW: the even words of rt (low) and of rs (high)
                // (RenderWare's GS packets; this repository's addition)
                let w = |v: u64| v & 0xFFFF_FFFF;
                let lo = w(b) | w(self.s.rh[rt]) << 32;
                let hi = w(a) | w(self.s.rh[rs]) << 32;
                self.set128(rd, lo, hi);
            }
            (0x09, 0x12) => self.set128(rd, a & b, self.s.rh[rs] & self.s.rh[rt]), // PAND
            (0x09, 0x13) => self.set128(rd, a ^ b, self.s.rh[rs] ^ self.s.rh[rt]), // PXOR
            (0x29, 0x12) => {
                // POR
                self.s.rh[rd] = self.s.rh[rs] | self.s.rh[rt];
                self.set(rd, a | b);
            }
            (0x29, 0x13) => {
                // PNOR
                self.s.rh[rd] = !(self.s.rh[rs] | self.s.rh[rt]) & M64;
                self.set(rd, !(a | b));
            }
            _ => return Err(format!("MMI {i:#010x} at {pc:#x}")),
        }
        Ok(())
    }
}
