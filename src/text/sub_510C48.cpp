/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Store the tag with all 58 payload bits set.
 *
 * Symbol   : `sub_510C48`
 * Address  : 0x00510C48
 * Extent   : 0x00510C48 .. 0x00510C60 (24 bytes, 6 instructions)
 * Package  : NPUA80965 v01.00, at 0x00545578 .. 0x00545590
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-exceptions
 *            -ffunction-sections
 *
 * In both builds the module descriptor names the entry. The complete
 * straight-line leaf ends at the return following its one 64-bit store.
 * Of the two identical bodies, this one is reached through a stub with three
 * callers in each build. The other has no incoming direct branch.
 *
 * The alias gives the disc address. The masks and shifts give the field
 * widths. The original type and the meanings of the fields are unknown.
 * Reproduce the comparison at both addresses with
 *     python tools/verify_bodies.py sub_510C48.cpp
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

extern "C" void sub_510C48(unsigned long long *word, unsigned int tag)
{
    *word = ((unsigned long long)tag << 58) | 0x03ffffffffffffffULL;
}
