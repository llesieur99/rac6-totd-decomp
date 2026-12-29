/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * When the node `h_8` names exists, places it on part 3 of the model of
 * the node `h_20` names (the rows permuted when `f_28` is set), or calls
 * `sub_14100` on it when the second handle does not resolve.  Then two
 * tests of the value at 0x64 of `sub_7B350`'s object and of the float of
 * `g_10616290` call the leaves below.  The extent includes the trailing
 * alignment nop.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_7BED0`
 * Address  : 0x0007BED0 (disc)
 * Extent   : 0x0007BED0 .. 0x0007C248 (888 bytes, 222 instructions)
 * Callee   : `sub_103E0`, at 0x000103E0 (disc)
 * Callee   : `sub_10970`, at 0x00010970 (disc)
 * Callee   : `sub_113A0`, at 0x000113A0 (disc)
 * Callee   : `sub_11A40`, at 0x00011A40 (disc)
 * Callee   : `sub_13750`, at 0x00013750 (disc)
 * Callee   : `sub_13960`, at 0x00013960 (disc)
 * Callee   : `sub_13F70`, at 0x00013F70 (disc)
 * Callee   : `sub_14100`, at 0x00014100 (disc)
 * Callee   : `sub_14250`, at 0x00014250 (disc)
 * Callee   : `sub_7B350`, at 0x0007B350 (disc)
 * Global   : `g_10027BE0`, at 0x10027BE0 (disc)
 * Global   : `g_10027BC0`, at 0x10027BC0 (disc)
 * Global   : `g_1064FC80`, at 0x1064FC80 (disc)
 * Global   : `g_10616290`, at 0x10616290 (disc)
 * BSS      : `g_101B9E70`, at 0x101B9E70 (disc), 48 bytes
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x0088B104, 0x0088B108, 0x0088B10C, 0x0088B110, 0x0088B128,
 *            0x0088B12C, 0x0088B130, 0x0088B134 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-rtti -fno-exceptions
 *            -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_7BED0.cpp
 *
 * The source is by cadelass, who wrote it from the European build,
 * BCES00052 v01.00, and matched it there.  Here it has the disc's
 * addresses.  The names, the types and the layouts are inferences.
 */

#include "moby.h"
#include "node.h"
static inline Moby *find2(const Handle &h) { return reinterpret_cast<Moby *>(lookup(key_of(h))); }

struct State7BEA0 {
    char pad_0[2];
    char f_2[6];
    Handle h_8;
    char pad_10[1];
    bool f_11;
    char pad_12[0xE];
    Handle h_20;
    bool f_28;
};
struct Object7B320 {
    char pad_0[0x64];
    int mode;
};
struct Record10616290 {
    char pad_0[8];
    float f_8;
};

extern "C" {
State7BEA0 g_101B9E70;
extern Record10616290 g_10616290;
void sub_103E0(void *, int);
void sub_10970(void);
unsigned char sub_113A0(void);
void sub_11A40(void);
int sub_13750(void);
void sub_13960(Moby *);
void sub_14100(Moby *);
Object7B320 *sub_7B350(void);
}

extern "C"
void sub_7BED0(void)
{
    State7BEA0 &state = g_101B9E70;
    Moby *follower = find2(state.h_8);
    if (follower) {
        Moby *source = find2(state.h_20);
        if (source) {
            Part *part = find_part(source->model->table, 3);
            sub_14250(source);

            /* The original reads the index even when the lookup returns null. */
            Matrix matrix = source->pose[part->index];
            float scale = source->scale;
            matrix.row3.x *= scale;
            matrix.row3.y *= scale;
            matrix.row3.z *= scale;
            source->transform.row0.w = 0.0f;
            source->transform.row1.w = 0.0f;
            source->transform.row2.w = 0.0f;
            source->transform.row3.w = 1.0f;
            sub_13F70(&matrix, &matrix, source);
            follower->transform.row3 = matrix.row3;
            if (state.f_28) {
                follower->transform.row0 = matrix.row1;
                follower->transform.row1 = matrix.row2;
                follower->transform.row2 = matrix.row0;
            } else {
                follower->transform.row0 = matrix.row0;
                follower->transform.row1 = matrix.row1;
                follower->transform.row2 = matrix.row2;
            }
            follower->flags = source->flags;
            sub_13960(follower);
        } else {
            sub_14100(follower);
        }
    }

    if (sub_13750() == 11 && sub_7B350()->mode == 0) {
        if (g_10616290.f_8 > 1.0f && g_10616290.f_8 < 65.0f) {
            if (!state.f_11) {
                sub_10970();
                state.f_11 = true;
            }
        } else if (state.f_11) {
            sub_11A40();
            state.f_11 = false;
        }
    }

    int mode = sub_7B350()->mode;
    if (sub_113A0() && mode == 1 && g_10616290.f_8 > 2.75f)
        sub_103E0(state.f_2, 1);
}
