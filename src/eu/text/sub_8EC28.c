/*
 * Target   : EU (BCES00052)
 * Address  : 0x0008EC28 (disc)
 * Extent   : 0x0008EC28 .. 0x0008ED08 (224 bytes, 56 instructions)
 * Callee   : `sub_11280`, at 0x00011280 (disc)
 * Callee   : `sub_11F20`, at 0x00011F20 (disc)
 * Callee   : `memcpy`, at 0x00012BB0 (disc)
 * Callee   : `sub_13380`, at 0x00013380 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x0088B2E0, 0x0088FAF8, 0x0088FBC4 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *
 * tolua setter for the `ConfusionGas` field (`WeaponConfig`, offset 0x8368,
 * size 0x6D4).
 */

struct WeaponConfig {
    char raw[0x6D4];
};

struct WeaponsConfig {
    char pad_0[0x8368];
    struct WeaponConfig ConfusionGas;
};

extern void sub_11280(int, char *, char *);
extern void *sub_11F20(int, int, int);
extern int sub_13380(int, int, char *, int, char *);

int sub_8EC28(int p0)
{
    unsigned int l0;
    struct WeaponsConfig *r0 = sub_11F20(p0, 1, 0);
    if (r0 == 0) {
        sub_11280(p0, "invalid 'self' in accessing variable 'ConfusionGas'", 0);
    }
    int r1 = sub_13380(p0, 2, "WeaponConfig", 0, (char *)&l0);
    if (r1 == 0) {
        sub_11280(p0, "#vinvalid type in variable assignment.", (char *)&l0);
    }
    struct WeaponConfig *r3 = sub_11F20(p0, 2, 0);
    r0->ConfusionGas = *r3;
    return 0;
}
