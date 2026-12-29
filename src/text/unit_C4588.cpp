/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Two functions of one source file: `sub_C45F0` calls `sub_C4588`, a
 * routine of its own file.
 *
 * The call at 0x000C462C has no `nop` after it.  With the callee defined in
 * the same file and returning `_Bool`, the compiler keeps the call, extends
 * the result with `extsw` and writes `mtlr` before `addi`, as in the retail
 * build.  With the same callee only declared (hidden), it masks the result
 * to its low byte and writes `addi` first.  The caller of `sub_C45F0`, at
 * 0x000CD480, is of another file (`nop` after the call) and keeps the low
 * byte of the result, so the wrapper returns a truth value too.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_C4588`
 * Address  : 0x000C4588 (disc)
 * Extent   : 0x000C4588 .. 0x000C45D0 (72 bytes, 18 instructions)
 * Symbol   : `sub_C45F0`
 * Address  : 0x000C45F0 (disc)
 * Extent   : 0x000C45F0 .. 0x000C4614 (36 bytes, 9 instructions)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -ffunction-sections -fno-exceptions
 *
 *     python tools/verify_bodies.py --disc-only unit_C4588.cpp
 *
 * The source is by cadelass, who wrote it from the European build,
 * BCES00052 v01.00, and matched it there.  Here it has the disc's
 * addresses and is written in C++.  The names, the types and the layouts
 * are inferences.
 *
 * The file is C++, as the game's own files are where these functions lie
 * (docs/COMPILER.md, the language of the game's files).  `extern "C"`
 * keeps the aliases as the symbols the gate places.
 */

typedef struct {
    char pad[8];
    int state;
} StateObject;

/* Whether the object is in its fourth or its fifth state. */
extern "C" bool sub_C4588(const StateObject *object)
{
    bool fourth = object->state == 4;
    bool fifth = object->state == 5;
    return fourth | fifth;
}

/* The same test, as the other files call it. */
extern "C" bool sub_C45F0(const StateObject *object)
{
    return sub_C4588(object);
}
