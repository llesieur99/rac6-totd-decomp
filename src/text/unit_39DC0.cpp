/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Two functions of one source file: a function here calls another as a
 * routine of its own file, and the compiler makes the call so only when it
 * has both.
 *
 * * `sub_39DC0`: a routine of four calls and one branch.
 * * `sub_39E40`: a routine of five calls.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_39DC0`
 * Address  : 0x00039DC0
 * Extent   : 0x00039DC0 .. 0x00039E40 (128 bytes, 32 instructions)
 * Symbol   : `sub_39E40`
 * Address  : 0x00039E40 (disc)
 * Extent   : 0x00039E40 .. 0x00039EBC (124 bytes, 31 instructions)
 * Callee   : `sub_10C10`, at 0x00010C10 (disc)
 * Callee   : `sub_117D0`, at 0x000117D0 (disc)
 * Callee   : `sub_13CF0`, at 0x00013CF0 (disc)
 * Callee   : `sub_12A70`, at 0x00012A70 (disc)
 * Callee   : `sub_13ED0`, at 0x00013ED0 (disc)
 * Global   : `g_101AFD88`, at 0x101AFD88 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x00889E04, 0x00889E08 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only unit_39DC0.cpp
 *
 * The source of `sub_39E40` is by cadelass, who wrote it from the European
 * build, BCES00052 v01.00, and matched it there.  Here it has the disc's
 * addresses, and callers and callees stand in one file.  The names, the
 * types and the layouts are inferences; a type or a global that two
 * functions see differently is written twice.
 *
 * The file is C++, as the game's own files are where these functions lie
 * (docs/COMPILER.md, the language of the game's files).  `extern "C"`
 * keeps the aliases as the symbols the gate places.
 */

extern char g_101AFD88[];

extern "C" char *sub_10C10(void);

extern "C" void sub_117D0(void);

extern "C" void sub_13CF0(void *);

extern "C" void sub_39DC0(void)
{
    char *v0 = *(char *const *)g_101AFD88;
    if (v0 != 0) {
        char *v1 = *(char *const *)v0;
        char *v2 = *(char *const *)(v1 + 0xC);
        ((void (*)(void *))v2)(v0);
        char *r1 = sub_10C10();
        sub_13CF0(r1);
        sub_117D0();
        *(unsigned int *)g_101AFD88 = 0;
    }
}

extern "C" int sub_12A70(int, int);

extern "C" int sub_13ED0(int, int, float, float);

extern "C" void sub_39E40(void)
{
    sub_39DC0();
    sub_12A70(2, 1);
    sub_12A70(7, 1);
    sub_13ED0(2, 0, 1.0f, 1.0f);
    sub_13ED0(7, 0, 1.0f, 1.0f);
}
