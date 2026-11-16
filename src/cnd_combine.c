/* cnd_combine 0x1c77c0: byte for byte the original's (match_check.py: MATCH, 2026-11-15, plain nested if/else:
 * each operator's test is negated, so its clear case falls through and its set case is the else block, which gives
 * the original's block order, and each leaf returns its combination's and-groups, && binding tighter than ||).
 * Joins a condition's six truth values: the word after each value is the operator to the next, 0 = and, non-zero =
 * or, and binds tighter than or. Returns 0 or 1.
 * The original's 509 words hold one leaf for each of the 32 combinations of the five operators, with the
 * operators' tests forming the tree above them, so the code here is that tree: five tests nested through their
 * clear arms, then the all-and leaf, then the other 31 leaves in ascending order, each after its group's tests. No
 * goto is left in the file.
 * The record is read through the pointer the caller passes: the original loads 0(a0)..40(a0) and has no frame,
 * which a by-value CndTermsRaw parameter cannot give (EE GCC 2.9 copies such a parameter into the frame, 48
 * bytes). Its six callers hand over a copy of their record and take its address, which compiles to the words they
 * had before.
 */
#include "script.h"

int cnd_combine(CndTermsRaw *terms)
{
    int *w = terms->w;

    if (!w[1]) {
        if (!w[3]) {
            if (!w[5]) {
                if (!w[7]) {
                    if (!w[9]) {
                        return w[0] && w[2] && w[4] && w[6] && w[8] && w[10];
                    } else {
                        return w[0] && w[2] && w[4] && w[6] && w[8] || w[10];
                    }
                } else {
                    if (!w[9]) {
                        return w[0] && w[2] && w[4] && w[6] || w[8] && w[10];
                    } else {
                        return w[0] && w[2] && w[4] && w[6] || w[8] || w[10];
                    }
                }
            } else {
                if (!w[7]) {
                    if (!w[9]) {
                        return w[0] && w[2] && w[4] || w[6] && w[8] && w[10];
                    } else {
                        return w[0] && w[2] && w[4] || w[6] && w[8] || w[10];
                    }
                } else {
                    if (!w[9]) {
                        return w[0] && w[2] && w[4] || w[6] || w[8] && w[10];
                    } else {
                        return w[0] && w[2] && w[4] || w[6] || w[8] || w[10];
                    }
                }
            }
        } else {
            if (!w[5]) {
                if (!w[7]) {
                    if (!w[9]) {
                        return w[0] && w[2] || w[4] && w[6] && w[8] && w[10];
                    } else {
                        return w[0] && w[2] || w[4] && w[6] && w[8] || w[10];
                    }
                } else {
                    if (!w[9]) {
                        return w[0] && w[2] || w[4] && w[6] || w[8] && w[10];
                    } else {
                        return w[0] && w[2] || w[4] && w[6] || w[8] || w[10];
                    }
                }
            } else {
                if (!w[7]) {
                    if (!w[9]) {
                        return w[0] && w[2] || w[4] || w[6] && w[8] && w[10];
                    } else {
                        return w[0] && w[2] || w[4] || w[6] && w[8] || w[10];
                    }
                } else {
                    if (!w[9]) {
                        return w[0] && w[2] || w[4] || w[6] || w[8] && w[10];
                    } else {
                        return w[0] && w[2] || w[4] || w[6] || w[8] || w[10];
                    }
                }
            }
        }
    } else {
        if (!w[3]) {
            if (!w[5]) {
                if (!w[7]) {
                    if (!w[9]) {
                        return w[0] || w[2] && w[4] && w[6] && w[8] && w[10];
                    } else {
                        return w[0] || w[2] && w[4] && w[6] && w[8] || w[10];
                    }
                } else {
                    if (!w[9]) {
                        return w[0] || w[2] && w[4] && w[6] || w[8] && w[10];
                    } else {
                        return w[0] || w[2] && w[4] && w[6] || w[8] || w[10];
                    }
                }
            } else {
                if (!w[7]) {
                    if (!w[9]) {
                        return w[0] || w[2] && w[4] || w[6] && w[8] && w[10];
                    } else {
                        return w[0] || w[2] && w[4] || w[6] && w[8] || w[10];
                    }
                } else {
                    if (!w[9]) {
                        return w[0] || w[2] && w[4] || w[6] || w[8] && w[10];
                    } else {
                        return w[0] || w[2] && w[4] || w[6] || w[8] || w[10];
                    }
                }
            }
        } else {
            if (!w[5]) {
                if (!w[7]) {
                    if (!w[9]) {
                        return w[0] || w[2] || w[4] && w[6] && w[8] && w[10];
                    } else {
                        return w[0] || w[2] || w[4] && w[6] && w[8] || w[10];
                    }
                } else {
                    if (!w[9]) {
                        return w[0] || w[2] || w[4] && w[6] || w[8] && w[10];
                    } else {
                        return w[0] || w[2] || w[4] && w[6] || w[8] || w[10];
                    }
                }
            } else {
                if (!w[7]) {
                    if (!w[9]) {
                        return w[0] || w[2] || w[4] || w[6] && w[8] && w[10];
                    } else {
                        return w[0] || w[2] || w[4] || w[6] && w[8] || w[10];
                    }
                } else {
                    if (!w[9]) {
                        return w[0] || w[2] || w[4] || w[6] || w[8] && w[10];
                    } else {
                        return w[0] || w[2] || w[4] || w[6] || w[8] || w[10];
                    }
                }
            }
        }
    }
}
