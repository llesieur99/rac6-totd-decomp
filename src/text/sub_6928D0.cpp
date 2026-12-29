/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Search the array up to the stored count. A hit returns its first index.
 * Exhaustion returns an all-ones word. The count field bounds the inferred
 * array layout.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Symbol   : `sub_6928D0`
 * Address  : 0x006928D0
 * Extent   : 0x006928D0 .. 0x00692928 (88 bytes)
 * Package  : not claimed
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-exceptions
 *            -ffunction-sections
 *
 * Compare the complete linked section at each claimed placement.
 *     python tools/verify_bodies.py --disc-only sub_6928D0.cpp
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

struct sub_6928D0_table {
    int items[8];
    int count;
};

extern "C" int sub_6928D0(const struct sub_6928D0_table *table, int target)
{
    int i;
    for (i = 0; i < table->count; ++i)
        if (table->items[i] == target)
            return i;
    return -1;
}
