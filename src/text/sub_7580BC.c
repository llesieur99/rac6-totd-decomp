/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Test whether the float at offset 0 exceeds the float at offset 20.
 * The result is zero or one. The address supplies the alias.
 *
 * Address  : 0x007580BC
 * Extent   : 0x007580BC .. 0x007580D4 (24 bytes, 6 instructions)
 * Package  : NPUA80965 v01.00, at 0x007834F8 .. 0x00783510
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, revision 1835)
 * Flags    : -O2 -falign-functions=4 -mtune=power4
 *
 * The module descriptor identifies each start. The body ends at its
 * return and its six instructions occur together only once per build.
 * The comparison can be reproduced with POWER4 tuning. The original
 * build options and enclosing object types are unknown.
 *
 *     python tools/verify_bodies.py sub_7580BC.c
 */

unsigned long long sub_7580BC(const char *object)
{
    return *(const float *)object > *(const float *)(object + 20);
}
