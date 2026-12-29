/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Three functions of one source file: a function here calls another as a
 * routine of its own file, and the compiler makes the call so only when it
 * has both.
 *
 * * `sub_24B08`: a leaf routine and one branch.
 * * `sub_24B38`: a routine of one call and one branch.
 * * `sub_26FC0`: a routine of one call and one branch.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_24B08`
 * Address  : 0x00024B08
 * Extent   : 0x00024B08 .. 0x00024B38 (48 bytes, 12 instructions)
 * Symbol   : `sub_24B38`
 * Address  : 0x00024B38
 * Extent   : 0x00024B38 .. 0x00024B88 (80 bytes, 20 instructions)
 * Symbol   : `sub_26FC0`
 * Address  : 0x00026FC0 (disc)
 * Extent   : 0x00026FC0 .. 0x00027008 (72 bytes, 18 instructions)
 * Global   : `g_101EFB20`, at 0x101EFB20 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slot     : 0x00888624 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only unit_24B08.cpp
 *
 * The source of `sub_26FC0` is by cadelass, who wrote it from the European
 * build, BCES00052 v01.00, and matched it there.  Here it has the disc's
 * addresses, and callers and callees stand in one file.  The names, the
 * types and the layouts are inferences; a type or a global that two
 * functions see differently is written twice.
 *
 * The file is C++, as the game's own files are where these functions lie
 * (docs/COMPILER.md, the language of the game's files).  `extern "C"`
 * keeps the aliases as the symbols the gate places.
 */

struct sub_24B08_a0 {
    char pad_0[0xC];
    unsigned int a[1];
};

extern struct sub_24B08_a0 g_101EFB20;

extern "C" int sub_24B08(int p0)
{
    if (g_101EFB20.a[p0 + 276] != 0) {
        return 1;
    } else {
        return 0;
    }
}

extern "C" int sub_24B38(int p0)
{
    if (p0 != 7) {
        return 1;
    } else {
        unsigned char r0 = sub_24B08(7);
        return (unsigned char)r0;
    }
}

struct sub_26FC0_s0 {
    char pad_0[0x480];
    int f_480;
};

extern "C" int sub_26FC0(int p0)
{
    if (((long long)sub_24B08(p0)) != 0) {
        ((struct sub_26FC0_s0 *)&g_101EFB20)->f_480 = p0;
        return 1;
    }
    return 0;
}
