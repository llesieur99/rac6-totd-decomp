/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Store a vector repeatedly at a byte stride. The vector accesses assume
 * aligned destinations. A zero count performs no store. The value is loaded
 * through the TOC.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Symbol   : `sub_48E878`
 * Address  : 0x0048E878
 * Extent   : 0x0048E878 .. 0x0048E8B0 (56 bytes)
 * Package  : not claimed
 * TOC      : 0x0089FF20 (disc)
 * Slot     : 0x008A6ABC (disc)
 * Global   : `g_10027710`, at 0x10027710 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-exceptions
 *            -ffunction-sections
 *
 * The extent includes four bytes of assembler alignment after the body.
 * Compare the complete linked section at each claimed placement.
 *     python tools/verify_bodies.py --disc-only sub_48E878.cpp
 *
 * Names and original types are hypotheses. See docs/LIFTING.md for
 * the structural evidence, placement checks and negative controls.
 *
 * The file is C++, as the game's own files are where this function lies:
 * classes and their destructors are found all around it, and the source
 * names the executable keeps end in `.cpp`.  The code does not show it:
 * the same statements in C give the same bytes (docs/COMPILER.md, the
 * language of the game's files).
 *
 * `extern "C"` keeps the aliases as the symbols the gate places; the
 * authors' names, and their parameters' types, are not known.
 * `-fno-exceptions` keeps the file from naming the exception runtime, and
 * `-ffunction-sections` places the function; neither is measured on the
 * code.
 */

extern "C" {
extern const vector unsigned int g_10027710;
}

extern "C" void sub_48E878(char *p, unsigned int count, int stride)
{
    unsigned int i;
    for (i = 0; i < count; ++i) {
        *(vector unsigned int *)p = g_10027710;
        p += stride;
    }
}
