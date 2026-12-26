/*
 * Target   : EU (BCES00052)
 * Address  : 0x0008D568 (disc)
 * Extent   : 0x0008D568 .. 0x0008D648 (224 bytes, 56 instructions)
 * Callee   : `sub_11280`, at 0x00011280 (disc)
 * Callee   : `sub_11F20`, at 0x00011F20 (disc)
 * Callee   : `memcpy`, at 0x00012BB0 (disc)
 * Callee   : `sub_13380`, at 0x00013380 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x0088B2B8, 0x0088FAF8, 0x0088FB5C (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *
 * The setter of the variable `SpaceCombat` (`SpaceCombatConfig`),
 * the 0x7A8-byte record at 0x10FD4 of the object.
 */

struct lua_check {
    int a[3];
};

struct SpaceCombatConfig {
    unsigned int w[490];
};

struct sub_8D568_s0 {
    char pad_0[0x10FD4];
    struct SpaceCombatConfig f_10fd4;
};

extern void sub_11280(int, const char *, struct lua_check *);
extern void *sub_11F20(int, int, int);
extern int sub_13380(int, int, const char *, int, struct lua_check *);

int sub_8D568(int state)
{
    struct lua_check err;
    struct sub_8D568_s0 *self = sub_11F20(state, 1, 0);
    if (self == 0) {
        sub_11280(state,
                  "invalid 'self' in accessing variable 'SpaceCombat'",
                  0);
    }
    if (!sub_13380(state, 2, "SpaceCombatConfig", 0, &err)) {
        sub_11280(state, "#vinvalid type in variable assignment.", &err);
    }
    struct SpaceCombatConfig *val = sub_11F20(state, 2, 0);
    self->f_10fd4 = *val;
    return 0;
}
