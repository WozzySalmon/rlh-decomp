/* mem_report_usage 0x1bbf98: byte for byte the original's (match_check.py: MATCH, 2026-11-13, written).
 * When its call counter reaches 91, formats a one-line report of the heap into a
 * stack buffer and prints it: each layer's bytes in use in megabytes, each followed by "+" when the layer's high
 * mark passed its size and by " " otherwise, then the bytes tracked as in use, the heap area's low address and
 * the highest end address it has reached (verified from the words and the format string's labels; the "+" reading
 * is inferred). The counter is this file's own data (gp-relative) and every call clears it again, so the report's
 * code never runs: this function holds the only four words in the game's code that touch 0x4104dc (verified). */
#include "mem.h"
#include "system.h"

OWN(0x4104dc, unsigned int mem_report_calls);   /* the call counter: each call adds one and clears it again (verified) */

void mem_report_usage(void)
{
    char text[208];

    if (++mem_report_calls >= 91) {
        sprintf(text, mem_report_format,
                mem_state.used[0] * 1e-6f,          /* und */
                mem_state.peak[0] > heap_state[0] ? mem_peak_over_mark : mem_peak_within_mark,
                mem_state.used[1] * 1e-6f,          /* stm */
                mem_state.peak[1] > heap_state[1] ? mem_peak_over_mark : mem_peak_within_mark,
                mem_state.used[2] * 1e-6f,          /* psx */
                mem_state.peak[2] > heap_state[2] ? mem_peak_over_mark : mem_peak_within_mark,
                mem_state.used[3] * 1e-6f,          /* IFCE */
                mem_state.peak[3] > heap_state[3] ? mem_peak_over_mark : mem_peak_within_mark,
                mem_state.used[4] * 1e-6f,          /* RW */
                mem_state.peak[4] > heap_state[4] ? mem_peak_over_mark : mem_peak_within_mark,
                mem_state.used[5] * 1e-6f,          /* mal */
                mem_state.peak[5] > heap_state[5] ? mem_peak_over_mark : mem_peak_within_mark,
                mem_state.used[6] * 1e-6f,          /* chr */
                mem_state.peak[6] > heap_state[6] ? mem_peak_over_mark : mem_peak_within_mark,
                mem_state.used[7] * 1e-6f,          /* txr */
                mem_state.peak[7] > heap_state[7] ? mem_peak_over_mark : mem_peak_within_mark,
                mem_state.used[8] * 1e-6f,          /* wld */
                mem_state.peak[8] > heap_state[8] ? mem_peak_over_mark : mem_peak_within_mark,
                mem_state.used[9] * 1e-6f,          /* mdl */
                mem_state.peak[9] > heap_state[9] ? mem_peak_over_mark : mem_peak_within_mark,
                mem_state.used[10] * 1e-6f,         /* anm */
                mem_state.peak[10] > heap_state[10] ? mem_peak_over_mark : mem_peak_within_mark,
                mem_state.used[11] * 1e-6f,         /* mpe */
                mem_state.peak[11] > heap_state[11] ? mem_peak_over_mark : mem_peak_within_mark,
                mem_state.used[12] * 1e-6f,         /* cln */
                mem_state.peak[12] > heap_state[12] ? mem_peak_over_mark : mem_peak_within_mark,
                mem_state.total_used * 1e-6f,       /* use */
                /* lo: the word at +0x04, which mem.h still leaves unnamed; a named field there (this batch's
                 * proposal) gives the original's instruction for it as well */
                mem_state.heap_low * 1e-6f,
                mem_state.high_water * 1e-6f);      /* hi */
        printf(text);
        mem_report_calls = 0;
    }
    mem_report_calls = 0;
}
