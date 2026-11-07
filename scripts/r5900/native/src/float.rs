//! The EE FPU's and VU0's float rules, on bit patterns and exact (f64)
//! values, exactly as `r5900.py` states them (audit finding 42): denormal
//! inputs read as zero, results round toward zero (or to nearest) and
//! flush below 2^-126, the largest exponent is an ordinary number, and the
//! FPU's adder keeps one guard bit of the smaller operand.

pub const FMAX: u32 = 0x7F7F_FFFF;
pub const SIGN: u32 = 0x8000_0000;

/// 2^k for the exponents a float's value spans.
fn pow2(k: i32) -> f64 {
    f64::from_bits(u64::from((k + 1023).cast_unsigned()) << 52)
}

/// The value the EE reads from bit pattern `u`.
pub fn val(u: u32) -> f64 {
    let exponent = (u >> 23) & 0xFF;
    let sign = if u & SIGN != 0 { -1.0 } else { 1.0 };
    if exponent == 0 {
        return 0.0_f64.copysign(sign);
    }
    let mantissa = f64::from(0x0080_0000 | (u & 0x007F_FFFF));
    sign * (mantissa * pow2(exponent.cast_signed() - 150))
}

/// `math.frexp` of a finite non-negative x: a fraction in [0.5, 1) and an
/// exponent, x = fraction * 2^exponent.
fn frexp(x: f64) -> (f64, i32) {
    if x == 0.0 {
        return (0.0, 0);
    }
    let b = x.to_bits();
    let e = ((b >> 52) & 0x7FF) as i32;
    if e == 0 {
        let (f, e2) = frexp(x * pow2(64));
        return (f, e2 - 64);
    }
    (
        f64::from_bits((b & !(0x7FF << 52)) | (1022 << 52)),
        e - 1022,
    )
}

/// The bit pattern the EE gives for the exact result x.
///
/// # Panics
/// On a NaN, which the PS2's arithmetic never makes (`Unsupported`).
pub fn bits(x: f64, nearest: bool) -> u32 {
    assert!(!x.is_nan(), "NaN result");
    let sign = if x.is_sign_negative() { SIGN } else { 0 };
    let (fraction, mut exponent) = frexp(x.abs());
    let scaled = fraction * f64::from(1u32 << 24);
    let mut mantissa = if nearest {
        scaled.round_ties_even()
    } else {
        scaled.trunc()
    } as u64;
    if mantissa == 1 << 24 {
        mantissa = 1 << 23;
        exponent += 1;
    }
    let biased = exponent + 126;
    if biased < 1 || mantissa == 0 {
        return sign;
    }
    if biased > 254 {
        return sign | FMAX;
    }
    sign | (biased.cast_unsigned() << 23) | (mantissa as u32 & 0x007F_FFFF)
}

/// x rounded as the EE rounds it, as a value.
pub fn r32f(x: f64, nearest: bool) -> f64 {
    val(bits(x, nearest))
}

/// a + b on bit patterns, through the FPU's adder: toward zero, the
/// operand with the smaller exponent keeps one guard bit; to nearest, exact.
pub fn add(mut a: u32, mut b: u32, nearest: bool) -> u32 {
    if !nearest {
        if (a >> 23 & 0xFF) < (b >> 23 & 0xFF) {
            std::mem::swap(&mut a, &mut b);
        }
        let shift = (a >> 23 & 0xFF) - (b >> 23 & 0xFF);
        if shift >= 25 {
            b &= SIGN;
        } else if shift != 0 {
            b &= 0xFFFF_FFFF << (shift - 1);
        }
    }
    bits(val(a) + val(b), nearest)
}

/// n / d given the operands' bit patterns: a zero divisor gives the
/// largest float signed by both.
pub fn divide(n: f64, d: f64, nbits: u32, dbits: u32, nearest: bool) -> u32 {
    if dbits & 0x7F80_0000 == 0 {
        return ((nbits ^ dbits) & SIGN) | FMAX;
    }
    bits(n / d, nearest)
}

/// Python's `struct.pack("<f", x)` read back as a word: to nearest, and a
/// finite value past the largest float is the signed largest (`f2u`).
pub fn f2u(x: f64) -> u32 {
    let y = x as f32;
    if y.is_infinite() && !x.is_infinite() {
        return if x > 0.0 { FMAX } else { FMAX | SIGN };
    }
    y.to_bits()
}

/// Python's `max(a, b)` and `min(a, b)`: the first unless the second is
/// strictly greater (smaller), which keeps their choice between zeros.
pub fn py_max(a: f64, b: f64) -> f64 {
    if b > a { b } else { a }
}

pub fn py_min(a: f64, b: f64) -> f64 {
    if b < a { b } else { a }
}
