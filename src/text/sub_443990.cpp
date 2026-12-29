/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Visit two arrays of five words, then the word at offset 0x14. The loop
 * tests the current byte offset before advancing it. A final alignment word
 * follows the return.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Symbol   : `sub_443990`
 * Address  : 0x00443990
 * Extent   : 0x00443990 .. 0x00443A08 (120 bytes)
 * Package  : not claimed
 * Callee   : `sub_51F9E0`, at 0x0051F9E0 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-exceptions
 *            -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_443990.cpp
 *
 * Names and original types are hypotheses. See docs/LIFTING.md for
 * the comparison rules, placement evidence and negative controls.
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
extern void sub_51F9E0(unsigned int);
}

extern "C" void sub_443990(char *object)
{
    int offset = 0;
    bool again;
    do {
        sub_51F9E0(*(unsigned int const *)(object + offset + 0x40));
        sub_51F9E0(*(unsigned int const *)(object + offset + 0x54));
        again = offset != 0x10;
        offset += 4;
    } while (again);
    sub_51F9E0(*(unsigned int const *)(object + 0x14));
}
