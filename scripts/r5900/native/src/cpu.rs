//! The integer instructions, loads and stores, branches and COP0.

use crate::{Machine, Next, Res, sx32};

const M32: u64 = 0xFFFF_FFFF;

impl Machine<'_> {
    /// One instruction.
    pub fn step(&mut self, i: u32, pc: u32) -> Res<Next> {
        let op = i >> 26;
        let rs = ((i >> 21) & 31) as usize;
        let rt = ((i >> 16) & 31) as usize;
        let rd = ((i >> 11) & 31) as usize;
        let sa = (i >> 6) & 31;
        let imm = i64::from(i as u16 as i16);
        let uimm = u64::from(i & 0xFFFF);
        let br = (pc.wrapping_add(4) as i64 + (imm << 2)) as u32;
        let jump = (pc.wrapping_add(4) & 0xF000_0000) | ((i & 0x03FF_FFFF) << 2);
        match op {
            0 => return self.special(i, pc, rs, rt, rd, sa),
            1 => {
                let a = self.s.r[rs] as i64;
                let cond = match rt {
                    0 | 2 | 0x10 => a < 0,
                    1 | 3 | 0x11 => a >= 0,
                    _ => return Err(format!("REGIMM {rt:#x} at {pc:#x}")),
                };
                if rt == 0x10 || rt == 0x11 {
                    self.set(31, u64::from(pc) + 8);
                }
                return Ok(if cond {
                    Next::To(br)
                } else if rt == 2 || rt == 3 {
                    Next::Skip
                } else {
                    Next::On
                });
            }
            2 => return Ok(Next::To(jump)),
            3 => {
                self.set(31, u64::from(pc) + 8);
                return Ok(Next::To(jump));
            }
            4..=7 | 0x14..=0x17 => {
                let (a, b) = (self.s.r[rs] as i64, self.s.r[rt] as i64);
                let cond = [a == b, a != b, a <= 0, a > 0][(op & 3) as usize];
                return Ok(if cond {
                    Next::To(br)
                } else if op >= 0x14 {
                    Next::Skip
                } else {
                    Next::On
                });
            }
            8 | 9 => self.set32(rt, self.s.r[rs].wrapping_add(imm as u64)),
            0xA => self.set(rt, u64::from((self.s.r[rs] as i64) < imm)),
            0xB => self.set(rt, u64::from(self.s.r[rs] < imm as u64)),
            0xC => self.set(rt, self.s.r[rs] & uimm),
            0xD => self.set(rt, self.s.r[rs] | uimm),
            0xE => self.set(rt, self.s.r[rs] ^ uimm),
            0xF => self.set32(rt, uimm << 16),
            0x10 => self.cop0(i),
            0x11 => return self.cop1(i, pc, br),
            0x12 => self.cop2(i, pc)?,
            0x18 | 0x19 => self.set(rt, self.s.r[rs].wrapping_add(imm as u64)),
            0x1C => self.mmi(i, pc)?,
            _ => self.memory(op, pc, rs, rt, imm)?,
        }
        Ok(Next::On)
    }

    /// SPECIAL: shifts, jumps through registers, moves, multiplies and
    /// divides, and register arithmetic.
    fn special(&mut self, i: u32, pc: u32, rs: usize, rt: usize, rd: usize, sa: u32) -> Res<Next> {
        let f = i & 0x3F;
        let (a, b) = (self.s.r[rs], self.s.r[rt]);
        let n5 = (a & 31) as u32;
        let n6 = (a & 63) as u32;
        match f {
            0x00 => self.set32(rd, ((b as u32) << sa).into()),
            0x02 => self.set32(rd, ((b as u32) >> sa).into()),
            0x03 => self.set32(rd, ((b as u32 as i32) >> sa) as u32 as u64),
            0x04 => self.set32(rd, ((b as u32) << n5).into()),
            0x06 => self.set32(rd, ((b as u32) >> n5).into()),
            0x07 => self.set32(rd, ((b as u32 as i32) >> n5) as u32 as u64),
            0x08 => return Ok(Next::To(a as u32)),
            0x09 => {
                self.set(rd, u64::from(pc) + 8);
                return Ok(Next::To(a as u32));
            }
            0x0A => {
                if b == 0 {
                    self.set(rd, a);
                }
            }
            0x0B => {
                if b != 0 {
                    self.set(rd, a);
                }
            }
            0x0C | 0x0D | 0x0F => {}
            0x10 => self.set(rd, self.s.hi),
            0x11 => self.s.hi = a,
            0x12 => self.set(rd, self.s.lo),
            0x13 => self.s.lo = a,
            0x14 => self.set(rd, b << n6),
            0x16 => self.set(rd, b >> n6),
            0x17 => self.set(rd, ((b as i64) >> n6) as u64),
            0x18 | 0x19 => {
                let (lo, hi) = multiply(f == 0x18, a, b);
                (self.s.lo, self.s.hi) = (lo, hi);
                self.set(rd, lo);
            }
            0x1A | 0x1B => (self.s.lo, self.s.hi) = divide(f == 0x1A, a, b),
            0x20 | 0x21 => self.set32(rd, a.wrapping_add(b)),
            0x22 | 0x23 => self.set32(rd, a.wrapping_sub(b)),
            0x24 => self.set(rd, a & b),
            0x25 => self.set(rd, a | b),
            0x26 => self.set(rd, a ^ b),
            0x27 => self.set(rd, !(a | b)),
            0x2A => self.set(rd, u64::from((a as i64) < (b as i64))),
            0x2B => self.set(rd, u64::from(a < b)),
            0x2C | 0x2D => self.set(rd, a.wrapping_add(b)),
            0x2E | 0x2F => self.set(rd, a.wrapping_sub(b)),
            0x38 => self.set(rd, b << sa),
            0x3A => self.set(rd, b >> sa),
            0x3B => self.set(rd, ((b as i64) >> sa) as u64),
            0x3C => self.set(rd, b << (sa + 32)),
            0x3E => self.set(rd, b >> (sa + 32)),
            0x3F => self.set(rd, ((b as i64) >> (sa + 32)) as u64),
            _ => return Err(format!("SPECIAL {f:#x} at {pc:#x}")),
        }
        Ok(Next::On)
    }

    /// Loads and stores (and CACHE / PREF).
    fn memory(&mut self, op: u32, pc: u32, rs: usize, rt: usize, imm: i64) -> Res<()> {
        let ea = self.s.r[rs].wrapping_add(imm as u64) as u32;
        let rv = self.s.r[rt];
        match op {
            0x1E => {
                let a = ea & !0xF;
                let lo = self.rd(a, 8)?;
                self.set(rt, lo);
                self.s.rh[rt] = if rt != 0 { self.rd(a + 8, 8)? } else { 0 };
            }
            0x1F => {
                let a = ea & !0xF;
                self.wr(a, 8, rv)?;
                self.wr(a + 8, 8, self.s.rh[rt])?;
            }
            0x20 => self.set(rt, self.rd(ea, 1)? as u8 as i8 as i64 as u64),
            0x21 => self.set(rt, self.rd(ea, 2)? as u16 as i16 as i64 as u64),
            0x23 => self.set32(rt, self.rd(ea, 4)?),
            0x24 => self.set(rt, self.rd(ea, 1)?),
            0x25 => self.set(rt, self.rd(ea, 2)?),
            0x27 => self.set(rt, self.rd(ea, 4)?),
            0x28 => self.wr(ea, 1, rv)?,
            0x29 => self.wr(ea, 2, rv)?,
            0x2B => self.wr(ea, 4, rv)?,
            0x37 => self.set(rt, self.rd(ea, 8)?),
            0x3F => self.wr(ea, 8, rv)?,
            0x22 | 0x26 => {
                let word = self.rd(ea & !3, 4)?;
                let k = u64::from(ea & 3);
                let old = rv & M32;
                let v = if op == 0x22 {
                    let sh = (3 - k) * 8;
                    ((word << sh) | (old & ((1 << sh) - 1))) & M32
                } else {
                    let sh = k * 8;
                    let mask = if k != 0 { (M32 >> sh) ^ M32 } else { 0 };
                    (word >> sh) | (old & mask)
                };
                self.set32(rt, v);
            }
            0x2A | 0x2E => {
                let al = ea & !3;
                let word = self.rd(al, 4)?;
                let k = u64::from(ea & 3);
                let v = rv & M32;
                let nw = if op == 0x2A {
                    let sh = (3 - k) * 8;
                    let keep = if sh != 0 { (M32 << (32 - sh)) & M32 } else { 0 };
                    (word & keep) | (v >> sh)
                } else {
                    let sh = k * 8;
                    (word & ((1 << sh) - 1)) | ((v << sh) & M32)
                };
                self.wr(al, 4, nw)?;
            }
            0x1A | 0x1B => {
                let dw = self.rd(ea & !7, 8)?;
                let k = u64::from(ea & 7);
                let v = if op == 0x1A {
                    let sh = (7 - k) * 8;
                    ((u128::from(dw) << sh) as u64) | (rv & ((1 << sh) - 1))
                } else {
                    let sh = k * 8;
                    let mask = if k != 0 {
                        (u64::MAX >> sh) ^ u64::MAX
                    } else {
                        0
                    };
                    (dw >> sh) | (rv & mask)
                };
                self.set(rt, v);
            }
            0x2C | 0x2D => {
                let al = ea & !7;
                let dw = self.rd(al, 8)?;
                let k = u64::from(ea & 7);
                let nw = if op == 0x2C {
                    let sh = (7 - k) * 8;
                    let keep = if sh != 0 {
                        (u128::from(u64::MAX) << (64 - sh)) as u64
                    } else {
                        0
                    };
                    (dw & keep) | (rv >> sh)
                } else {
                    let sh = k * 8;
                    (dw & ((1 << sh) - 1)) | (rv << sh)
                };
                self.wr(al, 8, nw)?;
            }
            0x31 => self.s.f[rt] = self.rd(ea, 4)? as u32,
            0x39 => self.wr(ea, 4, self.s.f[rt].into())?,
            0x36 => {
                let a = ea & !0xF;
                if rt != 0 {
                    let mut words = [0u32; 4];
                    for (k, w) in words.iter_mut().enumerate() {
                        *w = self.rd32(a + 4 * k as u32)?;
                    }
                    self.s.vf[rt] = words;
                }
            }
            0x3E => {
                let a = ea & !0xF;
                for k in 0..4 {
                    self.wr(a + 4 * k as u32, 4, self.s.vf[rt][k].into())?;
                }
            }
            0x2F | 0x33 => {}
            _ => return Err(format!("opcode {op:#x} at {pc:#x}")),
        }
        Ok(())
    }

    /// MFC0 / MTC0 of Status (others read 0 and drop writes); DI and EI.
    fn cop0(&mut self, i: u32) {
        let rs = (i >> 21) & 31;
        let rt = ((i >> 16) & 31) as usize;
        let rd = (i >> 11) & 31;
        match rs {
            0x00 => self.set32(rt, if rd == 12 { self.s.status.into() } else { 0 }),
            0x04 => {
                if rd == 12 {
                    self.s.status = self.s.r[rt] as u32;
                }
            }
            0x10 if i & 0x3F == 0x39 => self.s.status &= !0x10000,
            0x10 if i & 0x3F == 0x38 => self.s.status |= 0x10000,
            _ => {}
        }
    }
}

/// MULT (signed) / MULTU: LO and HI, each its half sign-extended.
pub fn multiply(signed: bool, a: u64, b: u64) -> (u64, u64) {
    let p = if signed {
        (i64::from(a as u32 as i32) * i64::from(b as u32 as i32)) as u64
    } else {
        u64::from(a as u32) * u64::from(b as u32)
    };
    let hi = if signed {
        ((p as i64) >> 32) as u64
    } else {
        p >> 32
    };
    (sx32(p), sx32(hi))
}

/// DIV / DIVU: LO the quotient and HI the remainder, sign-extended; the
/// signed quotient is Python's `int(x / y)` (a double's division,
/// truncated), and a zero divisor gives 0 and the dividend.
pub fn divide(signed: bool, a: u64, b: u64) -> (u64, u64) {
    let (q, r) = if signed {
        let (x, y) = (i64::from(a as u32 as i32), i64::from(b as u32 as i32));
        if y == 0 {
            (0, x)
        } else {
            let q = (x as f64 / y as f64).trunc() as i64;
            (q, x - q * y)
        }
    } else {
        let (x, y) = (a & M32, b & M32);
        x.checked_div(y)
            .map_or((0, x as i64), |q| (q as i64, (x % y) as i64))
    };
    (sx32(q as u64), sx32(r as u64))
}
