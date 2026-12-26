/*
 * Target   : EU (BCES00052)
 * Address  : 0x0008DE28 (disc)
 * Extent   : 0x0008DE28 .. 0x0008DF08 (224 bytes, 56 instructions)
 * Callee   : `sub_11280`, at 0x00011280 (disc)
 * Callee   : `sub_11F20`, at 0x00011F20 (disc)
 * Callee   : `sub_13380`, at 0x00013380 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x0088B2A0, 0x0088FAF8, 0x0088FB84 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 *
 * The setter of the variable `HazardGravTubeSaw` (`HazardConfig`),
 * the 0x8-byte record at 0xE9DC of the object.
 */

struct lua_check {
    int a[3];
};

struct HazardConfig {
    unsigned int w[2];
};

struct sub_8DE28_s0 {
    char pad_0[0xE9DC];
    struct HazardConfig f_e9dc;
};

extern void sub_11280(int, const char *, struct lua_check *);
extern void *sub_11F20(int, int, int);
extern int sub_13380(int, int, const char *, int, struct lua_check *);

int sub_8DE28(int state)
{
    struct lua_check err;
    struct sub_8DE28_s0 *self = sub_11F20(state, 1, 0);
    if (self == 0) {
        sub_11280(state,
                  "invalid 'self' in accessing variable 'HazardGravTubeSaw'",
                  0);
    }
    if (!sub_13380(state, 2, "HazardConfig", 0, &err)) {
        sub_11280(state, "#vinvalid type in variable assignment.", &err);
    }
    struct HazardConfig *val = sub_11F20(state, 2, 0);
    self->f_e9dc = *val;
    return 0;
}
