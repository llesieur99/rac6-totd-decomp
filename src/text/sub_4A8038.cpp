/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Clear eight adjacent aligned vectors and set a separate word. The scalar
 * destination is outside the cleared range.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Symbol   : `sub_4A8038`
 * Address  : 0x004A8038
 * Extent   : 0x004A8038 .. 0x004A808C (84 bytes)
 * Package  : not claimed
 * TOC      : 0x0089FF20 (disc)
 * Slot     : 0x008A6C5C (disc)
 * Global   : `g_105F9B80`, at 0x105F9B80 (disc)
 * Global   : `g_1060ED00`, at 0x1060ED00 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-exceptions
 *            -ffunction-sections
 *
 * Compare the complete linked section at each claimed placement.
 *     python tools/verify_bodies.py --disc-only sub_4A8038.cpp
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

extern vector unsigned int g_105F9B80[];
extern unsigned int g_1060ED00;

extern "C" void sub_4A8038(void)
{
    vector unsigned int zero = {0, 0, 0, 0};
    g_105F9B80[0] = zero;
    g_105F9B80[1] = zero;
    g_105F9B80[2] = zero;
    g_105F9B80[3] = zero;
    g_105F9B80[4] = zero;
    g_105F9B80[5] = zero;
    g_105F9B80[6] = zero;
    g_105F9B80[7] = zero;
    g_1060ED00 = 1;
}
