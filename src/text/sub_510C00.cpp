/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Replace the low 58 bits and preserve the six-bit tag.
 *
 * Symbol   : `sub_510C00`
 * Address  : 0x00510C00
 * Extent   : 0x00510C00 .. 0x00510C18 (24 bytes, 6 instructions)
 * Package  : NPUA80965 v01.00, at 0x00545538 .. 0x00545550
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-exceptions
 *            -ffunction-sections
 *
 * In both builds the module descriptor names the entry. The complete
 * straight-line leaf ends at the return following its one 64-bit store.
 * Its complete body occurs once in each executable text segment.
 *
 * The alias gives the disc address. The masks and shifts give the field
 * widths. The original type and the meanings of the fields are unknown.
 * Reproduce the comparison at both addresses with
 *     python tools/verify_bodies.py sub_510C00.cpp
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

extern "C" void sub_510C00(unsigned long long *word,
                           unsigned long long payload)
{
    *word = (*word & 0xfc00000000000000ULL) |
            (payload & 0x03ffffffffffffffULL);
}
