/*
 * Target   : EU (BCES00052)
 * Address  : 0x0008E368 (disc)
 * Extent   : 0x0008E368 .. 0x0008E448 (224 bytes, 56 instructions)
 * Callee   : `sub_11280`, at 0x00011280 (disc)
 * Callee   : `sub_11F20`, at 0x00011F20 (disc)
 * Callee   : `memcpy`, at 0x00012BB0 (disc)
 * Callee   : `sub_13380`, at 0x00013380 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x0088B2E0, 0x0088FAF8, 0x0088FB9C (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *
 * The setter of the variable `CuttingLaser` (`WeaponConfig`),
 * the 0x6D4-byte record at 0xC7B0 of the object.
 */

struct lua_check {
    int a[3];
};

struct WeaponConfig {
    unsigned int w[437];
};

struct sub_8E368_s0 {
    char pad_0[0xC7B0];
    struct WeaponConfig f_c7b0;
};

extern void sub_11280(int, const char *, struct lua_check *);
extern void *sub_11F20(int, int, int);
extern int sub_13380(int, int, const char *, int, struct lua_check *);

int sub_8E368(int state)
{
    struct lua_check err;
    struct sub_8E368_s0 *self = sub_11F20(state, 1, 0);
    if (self == 0) {
        sub_11280(state,
                  "invalid 'self' in accessing variable 'CuttingLaser'",
                  0);
    }
    if (!sub_13380(state, 2, "WeaponConfig", 0, &err)) {
        sub_11280(state, "#vinvalid type in variable assignment.", &err);
    }
    struct WeaponConfig *val = sub_11F20(state, 2, 0);
    self->f_c7b0 = *val;
    return 0;
}
