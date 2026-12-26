/*
 * Target   : EU (BCES00052)
 * Address  : 0x0007A348 (disc)
 * Extent   : 0x0007A348 .. 0x0007A368 (32 bytes, 8 instructions)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 *
 * Records the chosen entry of the object: its value, its index and its
 * byte at 0x71.
 */

struct Entry {
    char pad_00[0x71];
    unsigned char f_71;
    char pad_72[0x200 - 0x72];
};

struct Owner {
    char pad_0000[0xc0];
    struct Entry entries[1];
    char pad_02c0[0x2118 - 0x2c0];
    int f_2118;
    int f_211c;
    int f_2120;
};

void sub_7A348(struct Entry *entry, struct Owner *owner, int value)
{
    owner->f_2118 = value;
    owner->f_211c = (unsigned)((char *)entry - (char *)owner->entries) / sizeof(struct Entry);
    owner->f_2120 = entry->f_71;
}
