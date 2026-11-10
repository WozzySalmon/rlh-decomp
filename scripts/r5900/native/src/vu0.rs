//! VU0 in macro mode (COP2): moves to and from the EE, and the vector ops.

use crate::float::{SIGN, divide, f2u, py_max, py_min, val};
use crate::{Machine, Res};

/// VU0's R register: the exponent of 1.0 over 23 random bits.
const R_ONE: u32 = 0x3F80_0000;
const R_BITS: u32 = 0x007F_FFFF;

/// One step of R's generator: shifted left one, bit 0 the XOR of bits 4
/// and 22 (PCSX2's rule, which its interpreter and recompiler share; the
/// replays are checked against PCSX2's traces).
const fn next_random(r: u32) -> u32 {
    let bit = ((r >> 4) ^ (r >> 22)) & 1;
    R_ONE | (((r << 1) ^ bit) & R_BITS)
}

impl Machine<'_> {
    pub fn cop2(&mut self, i: u32, pc: u32) -> Res<()> {
        let rs = (i >> 21) & 31;
        let rt = ((i >> 16) & 31) as usize;
        let rd = ((i >> 11) & 31) as usize;
        if i & (1 << 25) == 0 {
            match rs {
                0x01 => {
                    // QMFC2
                    let [x, y, z, w] = self.s.vf[rd].map(u64::from);
                    self.set(rt, x | y << 32);
                    self.s.rh[rt] = if rt != 0 { z | w << 32 } else { 0 };
                }
                0x05 => {
                    // QMTC2
                    let (lo, hi) = (self.s.r[rt], self.s.rh[rt]);
                    if rd != 0 {
                        self.s.vf[rd] =
                            [lo as u32, (lo >> 32) as u32, hi as u32, (hi >> 32) as u32];
                    }
                }
                0x02 => {
                    // CFC2
                    let v = match rd {
                        0..16 => self.s.vi[rd],
                        20 => self.s.vu_r,
                        22 => f2u(self.s.q),
                        21 => f2u(self.s.i),
                        _ => 0,
                    };
                    self.set32(rt, v.into());
                }
                0x06 => {
                    // CTC2
                    match rd {
                        1..16 => self.s.vi[rd] = (self.s.r[rt] & 0xFFFF) as u32,
                        20 => self.s.vu_r = R_ONE | (self.s.r[rt] as u32 & R_BITS),
                        22 => self.s.q = val(self.s.r[rt] as u32),
                        21 => self.s.i = val(self.s.r[rt] as u32),
                        _ => {}
                    }
                }
                0x08 => return Err(format!("BC2 at {pc:#x}")),
                _ => return Err(format!("COP2 rs {rs:#x} at {pc:#x}")),
            }
            return Ok(());
        }
        self.vector(i, pc)
    }

    fn vector(&mut self, i: u32, pc: u32) -> Res<()> {
        let dest = [24, 23, 22, 21].map(|b| (i >> b) & 1 != 0);
        let ft = ((i >> 16) & 31) as usize;
        let fs = ((i >> 11) & 31) as usize;
        let fd = ((i >> 6) & 31) as usize;
        let (sb, tb) = (self.s.vf[fs], self.s.vf[ft]);
        let (s, t) = (sb.map(val), tb.map(val));
        let bc = (i & 3) as usize;
        let acc = self.s.acc;
        let (q, iv) = (self.s.q, self.s.i);
        // Products, rounded before a multiply-add's add: lane k's, computed where an op uses it (2026-11-09: all
        // sixteen for every op were most of VU0's time). A product of two of these finite values is finite, so
        // none of them could stop the machine (`bits` on a NaN) where it isn't used.
        let nearest = self.nearest;
        let st = |k: usize| crate::float::r32f(s[k] * t[k], nearest);
        let sbc = |k: usize| crate::float::r32f(s[k] * t[bc], nearest);
        let sq = |k: usize| crate::float::r32f(s[k] * q, nearest);
        let si = |k: usize| crate::float::r32f(s[k] * iv, nearest);
        let lanes = |g: &dyn Fn(usize) -> f64| -> [f64; 4] { std::array::from_fn(g) };

        let put_bits = |m: &mut Self, reg: usize, words: [u32; 4]| {
            if reg != 0 {
                for k in 0..4 {
                    if dest[k] {
                        m.s.vf[reg][k] = words[k];
                    }
                }
            }
        };
        let put = |m: &mut Self, reg: usize, vals: [f64; 4]| {
            let words = vals.map(|v| m.bits(v));
            put_bits(m, reg, words);
        };
        let put_acc = |m: &mut Self, vals: [f64; 4]| {
            for k in 0..4 {
                if dest[k] {
                    m.s.acc[k] = m.r32f(vals[k]);
                }
            }
        };

        let f = i & 0x3F;
        if f < 0x3C {
            let v = match f {
                0x00..0x04 => lanes(&|k| s[k] + t[bc]),
                0x04..0x08 => lanes(&|k| s[k] - t[bc]),
                0x08..0x0C => lanes(&|k| acc[k] + sbc(k)),
                0x0C..0x10 => lanes(&|k| acc[k] - sbc(k)),
                0x10..0x14 => lanes(&|k| py_max(s[k], t[bc])),
                0x14..0x18 => lanes(&|k| py_min(s[k], t[bc])),
                0x18..0x1C => lanes(&|k| s[k] * t[bc]),
                0x1C => lanes(&|k| s[k] * q),
                0x1D => lanes(&|k| py_max(s[k], iv)),
                0x1E => lanes(&|k| s[k] * iv),
                0x1F => lanes(&|k| py_min(s[k], iv)),
                0x20 => lanes(&|k| s[k] + q),
                0x21 => lanes(&|k| acc[k] + sq(k)),
                0x22 => lanes(&|k| s[k] + iv),
                0x23 => lanes(&|k| acc[k] + si(k)),
                0x24 => lanes(&|k| s[k] - q),
                0x25 => lanes(&|k| acc[k] - sq(k)),
                0x26 => lanes(&|k| s[k] - iv),
                0x27 => lanes(&|k| acc[k] - si(k)),
                0x28 => lanes(&|k| s[k] + t[k]),
                0x29 => lanes(&|k| acc[k] + st(k)),
                0x2A => lanes(&|k| s[k] * t[k]),
                0x2B => lanes(&|k| py_max(s[k], t[k])),
                0x2C => lanes(&|k| s[k] - t[k]),
                0x2D => lanes(&|k| acc[k] - st(k)),
                0x2E => {
                    // VOPMSUB
                    let cross = [
                        self.r32f(s[1] * t[2]),
                        self.r32f(s[2] * t[0]),
                        self.r32f(s[0] * t[1]),
                    ];
                    [acc[0] - cross[0], acc[1] - cross[1], acc[2] - cross[2], 0.0]
                }
                0x2F => lanes(&|k| py_min(s[k], t[k])),
                0x30 => {
                    // VIADD id, is, it
                    if fd & 15 != 0 {
                        self.s.vi[fd & 15] =
                            self.s.vi[fs & 15].wrapping_add(self.s.vi[ft & 15]) & 0xFFFF;
                    }
                    return Ok(());
                }
                _ => return Err(format!("VU0 special1 {f:#x} at {pc:#x}")),
            };
            put(self, fd, v);
            return Ok(());
        }
        let op2 = ((i >> 4) & 0x7C) | (i & 3);
        let fsf = ((i >> 21) & 3) as usize;
        let ftf = ((i >> 23) & 3) as usize;
        match op2 {
            0x00..0x04 => put_acc(self, lanes(&|k| s[k] + t[bc])),
            0x04..0x08 => put_acc(self, lanes(&|k| s[k] - t[bc])),
            0x08..0x0C => put_acc(self, lanes(&|k| acc[k] + sbc(k))),
            0x0C..0x10 => put_acc(self, lanes(&|k| acc[k] - sbc(k))),
            0x10..0x14 => {
                // VITOF
                let sh = [0, 4, 12, 15][(op2 - 0x10) as usize];
                put(
                    self,
                    ft,
                    lanes(&|k| f64::from(sb[k] as i32) / f64::from(1u32 << sh)),
                );
            }
            0x14..0x18 => {
                // VFTOI: integers, kept as raw bits
                let sh = [0, 4, 12, 15][(op2 - 0x14) as usize];
                let words = s.map(|x| {
                    let v = (x * f64::from(1u32 << sh)).trunc();
                    v.clamp(-2_147_483_648.0, 2_147_483_647.0) as i64 as u32
                });
                put_bits(self, ft, words);
            }
            0x18..0x1C => put_acc(self, lanes(&|k| sbc(k))),
            0x1C => put_acc(self, lanes(&|k| s[k] * q)),
            0x1D => put_bits(self, ft, sb.map(|w| w & !SIGN)),
            0x1E => put_acc(self, lanes(&|k| s[k] * iv)),
            0x20 => put_acc(self, lanes(&|k| s[k] + q)),
            0x21 => put_acc(self, lanes(&|k| acc[k] + sq(k))),
            0x22 => put_acc(self, lanes(&|k| s[k] + iv)),
            0x23 => put_acc(self, lanes(&|k| acc[k] + si(k))),
            0x24 => put_acc(self, lanes(&|k| s[k] - q)),
            0x25 => put_acc(self, lanes(&|k| acc[k] - sq(k))),
            0x26 => put_acc(self, lanes(&|k| s[k] - iv)),
            0x27 => put_acc(self, lanes(&|k| acc[k] - si(k))),
            0x28 => put_acc(self, lanes(&|k| s[k] + t[k])),
            0x29 => put_acc(self, lanes(&|k| acc[k] + st(k))),
            0x2A => put_acc(self, lanes(&|k| st(k))),
            0x2C => put_acc(self, lanes(&|k| s[k] - t[k])),
            0x2D => put_acc(self, lanes(&|k| acc[k] - st(k))),
            0x2E => put_acc(self, [s[1] * t[2], s[2] * t[0], s[0] * t[1], 0.0]),
            0x2F | 0x3B => {}
            0x30 => put_bits(self, ft, sb),
            0x31 => put_bits(self, ft, [sb[1], sb[2], sb[3], sb[0]]),
            0x38 => self.s.q = val(divide(s[fsf], t[ftf], sb[fsf], tb[ftf], self.nearest)),
            0x39 => self.s.q = self.r32f(t[ftf].abs().sqrt()),
            0x3A => {
                self.s.q = val(divide(
                    s[fsf],
                    t[ftf].abs().sqrt(),
                    sb[fsf],
                    tb[ftf],
                    self.nearest,
                ));
            }
            0x3C => {
                // VMTIR it, fs.fsf
                if ft & 15 != 0 {
                    self.s.vi[ft & 15] = sb[fsf] & 0xFFFF;
                }
            }
            0x3D => {
                // VMFIR ft, is
                let w = self.s.vi[fs & 15] as u16 as i16 as u32;
                put_bits(self, ft, [w; 4]);
            }
            0x40 => {
                // VRNEXT ft: R steps on, then is written to ft
                self.s.vu_r = next_random(self.s.vu_r);
                put_bits(self, ft, [self.s.vu_r; 4]);
            }
            0x41 => put_bits(self, ft, [self.s.vu_r; 4]), // VRGET ft
            0x42 => self.s.vu_r = R_ONE | (sb[fsf] & R_BITS), // VRINIT R, fs.fsf
            0x43 => self.s.vu_r = R_ONE | ((self.s.vu_r ^ sb[fsf]) & R_BITS), // VRXOR R, fs.fsf
            _ => return Err(format!("VU0 special2 {op2:#x} at {pc:#x}")),
        }
        Ok(())
    }
}
