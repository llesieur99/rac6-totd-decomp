/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Two functions of one source file: a function here calls another as a
 * routine of its own file, and the compiler makes the call so only when it
 * has both.
 *
 * * `sub_17828`: a leaf routine and one branch.
 * * `sub_178E0`: a routine of three calls and one branch.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_17828`
 * Address  : 0x00017828
 * Extent   : 0x00017828 .. 0x00017850 (40 bytes, 10 instructions)
 * Symbol   : `sub_178E0`
 * Address  : 0x000178E0
 * Extent   : 0x000178E0 .. 0x0001796C (140 bytes, 35 instructions)
 * Callee   : `sub_14A48`, at 0x00014A48 (disc)
 * Callee   : `sub_11230`, at 0x00011230 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x00888070, 0x00888074, 0x00888078 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only unit_17828.cpp
 *
 * The source of `sub_178E0` is by cadelass, who wrote it from the European
 * build, BCES00052 v01.00, and matched it there.  Here it has the disc's
 * addresses, and callers and callees stand in one file.  The names, the
 * types and the layouts are inferences; a type or a global that two
 * functions see differently is written twice.
 *
 * The file is C++, as the game's own files are where these functions lie
 * (docs/COMPILER.md, the language of the game's files).  `extern "C"`
 * keeps the aliases as the symbols the gate places.
 */

extern "C" void *sub_17828(const char *object)
{
    const char *entry = *(const char *const *)(object + 0x10) + 0xAC;

    if (*(const int *)(entry + 0x8) == 1506)
        return *(void *const *)entry;
    return 0;
}

struct sub_178E0_self {
    char pad_0[0x10];
    char *f_10;
    char pad_14[0xC];
    unsigned int f_20;
};

extern "C" int sub_14A48(char *, int);

extern "C" void sub_11230(char *, char *, float, float, float);

extern "C" void sub_178E0(struct sub_178E0_self *p0)
{
    unsigned int *p = ((unsigned int *)sub_17828((const char *)p0));
    p0->f_20 = *p;
    char *v0 = p0->f_10;
    int r0 = sub_14A48(v0, 66);
    if (r0 != -1) {
        char *v1 = *(char *const *)(v0 + 0x14);
        char *v2 = *(char *const *)(v1 + 0x54);
        sub_11230(v1,
                  (char *)((r0 << 5) + *(const unsigned int *)(v2 + 0x40)),
                  0.0f,
                  1.0f,
                  0.25f);
    }
}
