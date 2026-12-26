/*
 * Target   : EU (BCES00052)
 * Address  : 0x00061B78 (disc)
 * Extent   : 0x00061B78 .. 0x00061BD0 (88 bytes, 22 instructions)
 * Callee   : `sub_11CC0`, at 0x00011CC0 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */

extern char *sub_11CC0(char *, unsigned int);

char *sub_61B78(char *p0, unsigned int p1)
{
    switch (p1) {
    case 161:
        return p0 + 72;
    case 179:
        return p0 + 36;
    case 108:
        return p0 + 96;
    default:
        return sub_11CC0(p0, p1);
    }
}
