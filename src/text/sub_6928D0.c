/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Search the array up to the stored count. A hit returns its first index.
 * Exhaustion returns an all-ones word. The count field bounds the inferred
 * array layout.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Address  : 0x006928D0
 * Extent   : 0x006928D0 .. 0x00692928 (88 bytes)
 * Package  : not claimed
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *
 * Compare the complete linked section at each claimed placement.
 *     python tools/verify_bodies.py --disc-only sub_6928D0.c
 *
 * Names and original types are hypotheses. See docs/LIFTING.md for
 * the structural evidence, placement checks and negative controls.
 */

struct sub_6928D0_table {
    int items[8];
    int count;
};

int sub_6928D0(const struct sub_6928D0_table *table, int target)
{
    int i;
    for (i = 0; i < table->count; ++i)
        if (table->items[i] == target)
            return i;
    return -1;
}
