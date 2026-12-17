/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Search the array up to the stored count. A hit returns its first index.
 * Exhaustion returns an all-ones word. The count field bounds the inferred
 * array layout.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Address  : 0x000CC460
 * Extent   : 0x000CC460 .. 0x000CC4C0 (96 bytes)
 * Package  : not claimed
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *
 * Compare the complete linked section at each claimed placement.
 *     python tools/verify_bodies.py --disc-only sub_CC460.c
 *
 * Names and original types are hypotheses. See docs/LIFTING.md for
 * the structural evidence, placement checks and negative controls.
 */

struct sub_CC460_key {
    char prefix[72];
    unsigned long long target;
};
struct sub_CC460_table {
    char prefix[8];
    unsigned long long items[6];
    unsigned int count;
};

unsigned int sub_CC460(const struct sub_CC460_table *table,
                       const struct sub_CC460_key *key)
{
    unsigned int i;
    unsigned long long target = key->target;
    for (i = 0; i < table->count; ++i)
        if (table->items[i] == target)
            return i;
    return -1;
}
