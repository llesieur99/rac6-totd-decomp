/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A leaf routine.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_690000`
 * Address  : 0x00690000 (disc)
 * Extent   : 0x00690000 .. 0x00690020 (32 bytes, 8 instructions)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_690000.c
 *
 * The names, the types and the layouts are inferences.
 *
 * The file is C: the function lies among those of Lua, which is C
 * (docs/COMPILER.md, the language of the game's files).
 */

struct sub_690000_ivec4 {
    unsigned int x;
    unsigned int y;
    unsigned int z;
    unsigned int w;
} __attribute__((aligned(16)));

struct sub_690000_ivec4 sub_690000(void)
{
    struct sub_690000_ivec4 out;
    out.x = 0;
    out.y = 0;
    out.z = 0;
    out.w = 0;
    return out;
}
