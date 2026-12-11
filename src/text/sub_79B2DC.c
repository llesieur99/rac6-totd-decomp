/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Compare the signed 32-bit fields at offset 8 of two objects.
 * The result is zero or one. The address supplies the alias.
 *
 * Address  : 0x0079B2DC
 * Extent   : 0x0079B2DC .. 0x0079B2F4 (24 bytes, 6 instructions)
 * Package  : NPUA80965 v01.00, at 0x007C6718 .. 0x007C6730
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, revision 1835)
 * Flags    : -O2 -falign-functions=4 -mtune=power4
 *
 * The module descriptor identifies each start. The body ends at its
 * return and its six instructions occur together only once per build.
 * The comparison can be reproduced with POWER4 tuning. The original
 * build options and enclosing object types are unknown.
 *
 *     python tools/verify_bodies.py sub_79B2DC.c
 */

unsigned long long sub_79B2DC(const char *left, const char *right)
{
    return *(const int *)(left + 8) < *(const int *)(right + 8);
}
