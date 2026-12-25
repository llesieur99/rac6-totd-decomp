/*
 * Target   : EU (BCES00052)
 * Symbol   : `sub_54150`
 * Address  : 0x00054150 (disc)
 * Extent   : 0x00054150 .. 0x00054178 (40 bytes, 10 instructions)
 * Callee   : `sub_53460`, at 0x00053460 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slot     : 0x0088A214 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing -ffunction-sections
 *
 * Picks state 6 while the timer at 0x758 is below 10, state 1 after.  The
 * name of the field is provisional.
 */

extern void sub_53460(char *, int) __attribute__((visibility("hidden")));

void sub_54150(char *p)
{
    if (*(float *)(p + 0x758) < 10.0f)
        sub_53460(p, 6);
    else
        sub_53460(p, 1);
}
