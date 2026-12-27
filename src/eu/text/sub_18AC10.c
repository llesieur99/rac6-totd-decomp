/*
 * Target   : EU (BCES00052)
 * Address  : 0x0018AC10 (disc)
 * Extent   : 0x0018AC10 .. 0x0018AC38 (40 bytes, 10 instructions)
 * Flags    : -O2 -falign-functions=4
 */

struct Pair {
    unsigned long long a;
    unsigned int b;
};

void sub_18AC10(char *p0, int p1, struct Pair p2)
{
    *(unsigned int *)(p0 + 0x608) = p2.b;
    *(unsigned short *)(p0 + 0x5f8) = 1;
    *(unsigned short *)(p0 + 0x5fa) = 1;
    *(unsigned long long *)(p0 + 0x600) = p2.a;
    *(unsigned int *)(p0 + 0x5f4) = p1;
}
