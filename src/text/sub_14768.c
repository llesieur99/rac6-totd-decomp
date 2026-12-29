/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A leaf routine.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Address  : 0x00014768
 * Extent   : 0x00014768 .. 0x00014790 (40 bytes, 10 instructions)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4
 *
 *     python tools/verify_bodies.py --disc-only sub_14768.c
 *
 * The source is by cadelass, who wrote it from the European build,
 * BCES00052 v01.00, and matched it there.  Here it has the disc's
 * addresses.  The names, the types and the layouts are inferences.
 */

/* A 16-byte record passed by value: it arrives in r5:r6 and is spilled to
 * the caller's parameter area, from which the word at 8 is read back. */
struct Pair {
    unsigned long long a;
    unsigned int b;
};

void sub_14768(char *p0, int p1, struct Pair p2)
{
    *(unsigned int *)(p0 + 0x68) = p2.b;
    *(unsigned short *)(p0 + 0x58) = 1;
    *(unsigned short *)(p0 + 0x5A) = 1;
    *(unsigned long long *)(p0 + 0x60) = p2.a;
    *(unsigned int *)(p0 + 0x54) = p1;
}
