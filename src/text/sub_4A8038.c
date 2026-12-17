/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Clear eight adjacent aligned vectors and set a separate word. The scalar
 * destination is outside the cleared range.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Address  : 0x004A8038
 * Extent   : 0x004A8038 .. 0x004A808C (84 bytes)
 * Package  : not claimed
 * TOC      : 0x0089FF20 (disc)
 * Slot     : 0x008A6C5C (disc)
 * Global   : `g_105F9B80`, at 0x105F9B80 (disc)
 * Global   : `g_1060ED00`, at 0x1060ED00 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *
 * Compare the complete linked section at each claimed placement.
 *     python tools/verify_bodies.py --disc-only sub_4A8038.c
 *
 * Names and original types are hypotheses. See docs/LIFTING.md for
 * the structural evidence, placement checks and negative controls.
 */

extern vector unsigned int g_105F9B80[];
extern unsigned int g_1060ED00;

void sub_4A8038(void)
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
