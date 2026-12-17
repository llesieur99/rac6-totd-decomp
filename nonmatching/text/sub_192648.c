/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Calls a local routine with three consecutive indices. The comparison
 * uses the index before its increment. The pointer and the mode are
 * inferred from the callee's reads.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Address  : 0x00192648
 * Extent   : 0x00192648 .. 0x001926A8 (96 bytes)
 * Package  : not claimed
 * Callee   : `sub_1922E8`, at 0x001922E8 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *
 * The separate file gives 100 bytes plus four of alignment.
 * At 0x192680 (+56) the disc
 * compares the index while this candidate leaves a call patch point.
 * A hidden declaration reproduces the 96 bytes in the screen.
 * Reopen when the callee can be linked in the same unit and verified.
 *
 *     python tools/verify_bodies.py --disc-only --src nonmatching/text \
 *         sub_192648.c
 */

extern void sub_1922E8(void *, int, int);

void sub_192648(void *object, int mode)
{
    int index = 0;
    _Bool again;
    do {
        sub_1922E8(object, index, mode);
        again = index != 2;
        ++index;
    } while (again);
}
