/* tweaker_process_script 0x1e1350: byte for byte the original's (match_check.py: MATCH, 2026-11-09 ).
 * Runs the debug tweaker script `name`: loads the file (-1 if it can't be opened), drops its carriage returns and
 * walks the text word by word (verified from the words). A ';' at a word start skips the rest of the line. Braces
 * nest. At depth 0 it reads a packet's header: the packet type from name table 6, then the template type from
 * table 2 unless the type is 1, then the model from table 1. A '{' at depth 0 starts the commands; at depth 1 it
 * reads a command name (table 5), at depth 2 a parameter name (table 7) and its value. Which parameters a command
 * takes is its stat number's switch (stats 0 to 4 and 6; 5 takes none). A value is an animation (table 0), an
 * attack type (table 3), an int, a float stored as its bits, or four floats packed as 0xAABBGGRR bytes. A '}' at
 * depth 2 ends a command, at depth 1 runs the packet through tweaker_dispatch_command (verified). Any error prints
 * and stops reading; the summary still prints (verified). It returns 0, or -1 when the file can't be opened
 * (verified).
 *
 * The 11 `goto done`s stay, all of them error exits: each prints its message and jumps to the one epilogue after
 * the read loop. They sit one to three switches inside the loop; `break` leaves only its own switch, and `return`
 * would skip the epilogue. With a flag variable instead, 597 of 672 words differ: the original's error path is one
 * branch with no store, and its loop test has no test for an error.
 *
 * The roles of the names in the packet and of each stat's fields are inferred from the strings (SET_DAMAGE,
 * SET_ATTACK_RANGE, SET_DAMAGE_TYPE, SET_DAMAGE_SCALE, DISPLACEMENT_MAP, TRANSFORM) and from
 * tweaker_set_creature_stat. */
#include "game_init.h"
#include "tweaker.h"
#include "creature.h"
#include "special_fx.h"
#include "file.h"
#include "mem.h"
#include "system.h"

/* The packet on the stack (verified: 272 bytes memset, the entries at +0x10 of 32 bytes each). */
typedef struct TweakerPacket {
    int kind;                    /* +0x00 packet type, name table 6 (verified) */
    int type;                    /* +0x04 the template type (verified) */
    int group;                   /* +0x08 the model (verified) */
    int count;                   /* +0x0c entries so far (verified) */
    TweakerEntry entries[8];     /* +0x10 (verified) */
} TweakerPacket;

#define BAD_VALUE(what) \
    { debug_printf("[TweakerProcessScript]\tERROR : In packet %d, command %d, %s is not a valid %s!  Quitting...\n", \
                      packets, commands, word, what); goto done; }

int tweaker_process_script(const char *name)
{
    char word[256];
    TweakerPacket packet;
    char *cursor;
    int fd, size;
    char *end, *text, *src, *dst;
    int packets, depth, state, commands;
    int value, param;
    float flt;         /* the float read, kept apart from `bits`: it changes the register choice (verified) */
    union { int i; float f; } bits;

    debug_printf("\n[TweakerProcessScript]\tReading tweaker script...\n");
    size = file_size(name);
    if (size < 0 || (fd = file_open_read(name, 1)) < 0) {
        debug_printf("[TweakerProcessScript]\tERROR : Unable to load %s!\n", name);
        return -1;
    }
    special_fx_table_clear();
    text = mem_alloc_tracked(size);
    file_read_wait(fd, text, size);
    file_close(fd);
    dst = text;
    for (src = text; *src; src++)
        if (*src != 13)
            *dst++ = *src;
    end = text + (dst - text);      /* not `end = dst`: the compiler then merges the two pointers (verified) */
    *end = 0;
    cursor = text;
    memset(&packet, 0, 272);
    packets = 0;
    commands = 0;
    depth = 0;
    state = 6;
    while (cursor < end) {
        if (*cursor == ';') {
            tweaker_skip_line(&cursor);
            continue;
        }
        while (TWEAKER_IS_SPACE(*cursor))
            cursor++;
        tweaker_read_string(&cursor, word);
        switch (tweaker_token_kind(word)) {
        case 2:
            if (depth == 2) {
                debug_printf("[TweakerProcessScript]\tERROR : Invalid open brace in packet %d!\n", packets);
                goto done;
            } else if (depth == 1) {
                state = 7;
            } else if (depth == 0) {
                debug_printf("\n[TweakerProcessScript]\tReading packet %d...\n", packets);
                state = 5;
            }
            depth++;
            break;
        case 3:
            if (depth == 2) {
                commands++;
                state = 5;
                packet.count++;
            } else if (depth == 1) {
                tweaker_dispatch_command((TweakerCommand *)&packet);
                commands = 0;
                state = 6;
                debug_printf("[TweakerProcessScript]\tPacket %d complete...\n", packets);
                packets++;
                memset(&packet, 0, 272);
            } else if (depth == 0) {
                debug_printf("[TweakerProcessScript]\tERROR : Invalid close brace in packet %d!\n", packets);
                goto done;
            }
            depth--;
            break;
        case 4:
            switch (depth) {
            case 0:
                switch (state) {
                case 6:
                    if ((value = packet.kind = tweaker_value_for_name(6, word)) == -1)
                        BAD_VALUE("packet type")
                    else if (value == 1) {
                        packet.type = 0;
                        state = 1;
                    } else
                        state = 2;
                    break;
                case 2:
                    if ((packet.type = tweaker_value_for_name(2, word)) == -1)
                        BAD_VALUE("template type")
                    else
                        state = 1;
                    break;
                case 1:
                    if ((packet.group = tweaker_value_for_name(1, word)) == -1)
                        BAD_VALUE("model")
                    break;
                default:
                    debug_printf("[TweakerProcessScript]\tERROR : Invalid token in packet %d!\n", packets);
                    goto done;
                }
                break;
            case 1:
                if (state == 5) {
                    if ((packet.entries[packet.count].stat = tweaker_value_for_name(5, word)) == -1)
                        BAD_VALUE("command")
                } else {
                    debug_printf("[TweakerProcessScript]\tERROR : Invalid token in packet %d!\n", packets);
                    goto done;
                }
                break;
            case 2:
                param = tweaker_value_for_name(7, word);
                switch (packet.entries[packet.count].stat) {
                case 0:
                    switch (param) {
                    case 0:
                        tweaker_read_string(&cursor, word);
                        tweaker_read_string(&cursor, word);
                        packet.entries[packet.count].key = tweaker_value_for_name(0, word);
                        if (packet.entries[packet.count].key == 0xffffffffU)
                            BAD_VALUE("animation")
                        break;
                    case 1:
                        tweaker_read_string(&cursor, word);
                        tweaker_read_string(&cursor, word);
                        packet.entries[packet.count].table = tweaker_value_for_name(3, word);
                        if (packet.entries[packet.count].table == 0xffffffffU)
                            BAD_VALUE("attack type")
                        break;
                    case 2:
                        tweaker_read_string(&cursor, word);
                        packet.entries[packet.count].value = tweaker_read_int(&cursor);
                        break;
                    default:
                        debug_printf("[TweakerProcessScript]\tERROR : Invalid parameter for command SET_DAMAGE in packet %d!\n", packets);
                        goto done;
                    }
                    break;
                case 1:
                    switch (param) {
                    case 0:
                        tweaker_read_string(&cursor, word);
                        tweaker_read_string(&cursor, word);
                        packet.entries[packet.count].key = tweaker_value_for_name(0, word);
                        if (packet.entries[packet.count].key == 0xffffffffU)
                            BAD_VALUE("animation")
                        break;
                    case 1:
                        tweaker_read_string(&cursor, word);
                        tweaker_read_string(&cursor, word);
                        packet.entries[packet.count].table = tweaker_value_for_name(3, word);
                        if (packet.entries[packet.count].table == 0xffffffffU)
                            BAD_VALUE("attack type")
                        break;
                    case 4:
                        tweaker_read_string(&cursor, word);
                        flt = tweaker_read_float(&cursor);
                        bits.f = flt;
                        packet.entries[packet.count].value = bits.i;
                        break;
                    default:
                        debug_printf("[TweakerProcessScript]\tERROR : Invalid parameter for command SET_ATTACK_RANGE in packet %d!\n", packets);
                        goto done;
                    }
                    break;
                case 2:
                    switch (param) {
                    case 0:
                        tweaker_read_string(&cursor, word);
                        tweaker_read_string(&cursor, word);
                        packet.entries[packet.count].key = tweaker_value_for_name(0, word);
                        if (packet.entries[packet.count].key == 0xffffffffU)
                            BAD_VALUE("animation")
                        break;
                    case 1:
                        tweaker_read_string(&cursor, word);
                        tweaker_read_string(&cursor, word);
                        packet.entries[packet.count].table = tweaker_value_for_name(3, word);
                        if (packet.entries[packet.count].table == 0xffffffffU)
                            BAD_VALUE("attack type")
                        break;
                    case 4:
                        tweaker_read_string(&cursor, word);
                        packet.entries[packet.count].value = tweaker_read_int(&cursor);
                        break;
                    default:
                        debug_printf("[TweakerProcessScript]\tERROR : Invalid parameter for command SET_DAMAGE_TYPE in packet %d!\n", packets);
                        goto done;
                    }
                    break;
                case 3:
                    if (param == 3) {
                        tweaker_read_string(&cursor, word);
                        flt = tweaker_read_float(&cursor);
                        bits.f = flt;
                        packet.entries[packet.count].key = bits.i;
                    } else {
                        debug_printf("[TweakerProcessScript]\tERROR : Invalid parameter for command SET_DAMAGE_SCALE in packet %d!\n", packets);
                        goto done;
                    }
                    break;
                case 4:
                    switch (param) {
                    case 7:
                        tweaker_read_string(&cursor, word);
                        flt = tweaker_read_float(&cursor);
                        bits.f = flt;
                        packet.entries[packet.count].key = bits.i;
                        break;
                    case 8:
                        tweaker_read_string(&cursor, word);
                        flt = tweaker_read_float(&cursor);
                        bits.f = flt;
                        packet.entries[packet.count].table = bits.i;
                        break;
                    case 9: {
                        float r, g, b, a;

                        tweaker_read_string(&cursor, word);
                        r = tweaker_read_float(&cursor);
                        g = tweaker_read_float(&cursor);
                        b = tweaker_read_float(&cursor);
                        a = tweaker_read_float(&cursor);
                        packet.entries[packet.count].value = ((int)(r * 255.0f) & 0xff) + (((int)(g * 255.0f) & 0xff) << 8) + (((int)(b * 255.0f) & 0xff) << 16) + ((int)(a * 255.0f) << 24);
                        break;
                    }
                    case 10: {
                        float r, g, b, a;

                        tweaker_read_string(&cursor, word);
                        r = tweaker_read_float(&cursor);
                        g = tweaker_read_float(&cursor);
                        b = tweaker_read_float(&cursor);
                        a = tweaker_read_float(&cursor);
                        *(int *)packet.entries[packet.count].unknown_10 = ((int)(r * 255.0f) & 0xff) + (((int)(g * 255.0f) & 0xff) << 8) + (((int)(b * 255.0f) & 0xff) << 16) + ((int)(a * 255.0f) << 24);
                        break;
                    }
                    default:
                        debug_printf("[TweakerProcessScript]\tERROR : Invalid parameter for command DISPLACEMENT_MAP in packet %d!\n", packets);
                        goto done;
                    }
                    break;
                case 6:
                    switch (param) {
                    case 11:
                        tweaker_read_string(&cursor, word);
                        flt = tweaker_read_float(&cursor);
                        bits.f = flt;
                        packet.entries[packet.count].key = bits.i;
                        break;
                    case 12:
                        tweaker_read_string(&cursor, word);
                        flt = tweaker_read_float(&cursor);
                        bits.f = flt;
                        packet.entries[packet.count].table = bits.i;
                        break;
                    case 13:
                        tweaker_read_string(&cursor, word);
                        flt = tweaker_read_float(&cursor);
                        bits.f = flt;
                        packet.entries[packet.count].value = bits.i;
                        break;
                    case 14:
                        tweaker_read_string(&cursor, word);
                        flt = tweaker_read_float(&cursor);
                        bits.f = flt;
                        *(int *)packet.entries[packet.count].unknown_10 = bits.i;
                        break;
                    default:
                        debug_printf("[TweakerProcessScript]\tERROR : Invalid parameter for command TRANSFORM in packet %d!\n", packets);
                        goto done;
                    }
                    break;
                }
                break;
            }
            break;
        }
    }
done:
    debug_printf("\n[TweakerProcessScript]\tDone reading tweaker script!  %d packet%sprocessed.\n\n", packets, packets >= 2 ? "s " : " ");
    mem_free_tracked(text);
    return 0;
}
