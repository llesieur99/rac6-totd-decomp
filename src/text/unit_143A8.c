/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Four functions of one source file: a function here calls another as a
 * routine of its own file, and the compiler makes the call so only when it
 * has both.
 *
 * * `sub_143A8`: a routine of one call.
 * * `sub_143D0`: a routine of six calls.
 * * `sub_14428`: a routine of one call.
 * * `sub_14458`: a routine of three calls.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_143A8`
 * Address  : 0x000143A8
 * Extent   : 0x000143A8 .. 0x000143D0 (40 bytes, 10 instructions)
 * Symbol   : `sub_143D0`
 * Address  : 0x000143D0
 * Extent   : 0x000143D0 .. 0x00014424 (84 bytes, 21 instructions)
 * Symbol   : `sub_14428`
 * Address  : 0x00014428
 * Extent   : 0x00014428 .. 0x00014454 (44 bytes, 11 instructions)
 * Symbol   : `sub_14458`
 * Address  : 0x00014458
 * Extent   : 0x00014458 .. 0x00014494 (60 bytes, 15 instructions)
 * Callee   : `sub_103A0`, at 0x000103A0 (disc)
 * Callee   : `sub_11B90`, at 0x00011B90 (disc)
 * Callee   : `sub_122C0`, at 0x000122C0 (disc)
 * Callee   : `sub_13840`, at 0x00013840 (disc)
 * Callee   : `sub_13B20`, at 0x00013B20 (disc)
 * Callee   : `sub_13B60`, at 0x00013B60 (disc)
 * Callee   : `sub_839628`, at 0x00839628 (disc)
 * Callee   : `sub_83976C`, at 0x0083976C (disc)
 * Callee   : `sub_83980C`, at 0x0083980C (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only unit_143A8.c
 *
 * The source of `sub_143D0` is by cadelass, who wrote it from the European
 * build, BCES00052 v01.00, and matched it there.  Here it has the disc's
 * addresses, and callers and callees stand in one file and share their
 * types.  The names, the types and the layouts are inferences.
 *
 * The file is C: the functions lie before the game's own files, with the
 * routines that start the program (docs/COMPILER.md, the language of the
 * game's files).
 */

extern void sub_83976C(int);
extern void sub_839628(void);
extern void sub_11B90(void);
extern void sub_83980C(int);
void sub_143A8(void);
void sub_143D0(void);
void sub_14428(void);
void sub_14458(int p0);

void sub_143A8(void)
{
    sub_83976C(0);
}

/* A weak reference nothing defines: the link step turns its call into a nop. */
extern void sub_weak(void) __attribute__((weak));
extern void sub_122C0(void);
extern void sub_103A0(void);
extern void sub_13B20(void);
extern void sub_13B60(void);
extern void sub_13840(void);

void sub_143D0(void)
{
    sub_839628();
    sub_weak();
    sub_122C0();
    sub_103A0();
    sub_13B20();
    sub_13B60();
    sub_13840();
}

void sub_14428(void)
{
    sub_11B90();
    sub_143D0();
}

void sub_14458(int p0)
{
    sub_143A8();
    sub_143D0();
    sub_83980C((int)p0);
}
