/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of six calls.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Address  : 0x000143D0
 * Extent   : 0x000143D0 .. 0x00014424 (84 bytes, 21 instructions)
 * Callee   : `sub_839628`, at 0x00839628 (disc)
 * Callee   : `sub_122C0`, at 0x000122C0 (disc)
 * Callee   : `sub_103A0`, at 0x000103A0 (disc)
 * Callee   : `sub_13B20`, at 0x00013B20 (disc)
 * Callee   : `sub_13B60`, at 0x00013B60 (disc)
 * Callee   : `sub_13840`, at 0x00013840 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4
 *
 *     python tools/verify_bodies.py --disc-only sub_143D0.c
 *
 * The source is by cadelass, who wrote it from the European build,
 * BCES00052 v01.00, and matched it there.  Here it has the disc's
 * addresses.  The names, the types and the layouts are inferences.
 */

extern void sub_839628(void);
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
