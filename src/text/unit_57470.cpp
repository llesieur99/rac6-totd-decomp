/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Two functions of one source file: a function here calls another as a
 * routine of its own file, and the compiler makes the call so only when it
 * has both.
 *
 * * `sub_57470`: a routine of one call.
 * * `sub_574A8`: a routine of two calls.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_57470`
 * Address  : 0x00057470 (disc)
 * Extent   : 0x00057470 .. 0x000574A4 (52 bytes, 13 instructions)
 * Symbol   : `sub_574A8`
 * Address  : 0x000574A8 (disc)
 * Extent   : 0x000574A8 .. 0x000574E4 (60 bytes, 15 instructions)
 * Callee   : `sub_13960`, at 0x00013960 (disc)
 * Callee   : `sub_C6E38`, at 0x000C6E38 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only unit_57470.cpp
 *
 * The source of `sub_574A8` is by cadelass, who wrote it from the European
 * build, BCES00052 v01.00, and matched it there.  Here it has the disc's
 * addresses, and callers and callees stand in one file and share their
 * types.  The names, the types and the layouts are inferences.
 *
 * The file is C++, as the game's own files are where these functions lie
 * (docs/COMPILER.md, the language of the game's files).  `extern "C"`
 * keeps the aliases as the symbols the gate places.
 */

struct Object {
    char pad_0[0x14];
    void *actor;
    char pad_18[0x458];
    char link[1];
};

extern "C" {
void sub_C6E38(void *link, void *actor);
void sub_13960(void *actor);
}

extern "C" void sub_57470(Object *object)
{
    sub_C6E38(object->link, object->actor);
}

extern "C" void sub_574A8(Object *object)
{
    sub_57470(object);
    sub_13960(object->actor);
}
