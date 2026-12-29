/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Pack the 6-bit tag, 26-bit middle field and 32-bit low field.
 *
 * Symbol   : `sub_510C70`
 * Address  : 0x00510C70
 * Extent   : 0x00510C70 .. 0x00510C8C (28 bytes, 7 instructions)
 * Package  : NPUA80965 v01.00, at 0x005455C4 .. 0x005455E0
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-exceptions
 *            -ffunction-sections
 *
 * In both builds the module descriptor names the entry. The complete
 * straight-line leaf ends at the return following its one 64-bit store.
 * Of the three identical bodies, this one has no incoming direct branch in
 * either build. The other two have distinct sets of callers.
 *
 * The alias gives the disc address. The masks and shifts give the field
 * widths. The original type and the meanings of the fields are unknown.
 * Reproduce the comparison at both addresses with
 *     python tools/verify_bodies.py sub_510C70.cpp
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

extern "C" void sub_510C70(unsigned long long *word,
                           unsigned long long tag,
                           unsigned long long middle,
                           unsigned long long low)
{
    unsigned long long header = (tag << 58) | ((middle & 0x03ffffffULL) << 32);

    *word = (low & 0xffffffffULL) | header;
}
