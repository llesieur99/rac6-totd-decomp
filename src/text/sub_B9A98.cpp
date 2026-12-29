/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * The Lua constructor of `BotConfig`.  The source path is a string of the
 * retail at 0x10019668, and the function's name is 0x308 bytes into the
 * pool of names at 0x100062E0; both are declared here, not defined.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_B9A98`
 * Address  : 0x000B9A98
 * Extent   : 0x000B9A98 .. 0x000B9BC0 (296 bytes, 74 instructions)
 * Callee   : `sub_10F20`, at 0x00010F20 (disc)
 * Callee   : `sub_11280`, at 0x00011280 (disc)
 * Callee   : `sub_12880`, at 0x00012880 (disc)
 * Callee   : `sub_12CF0`, at 0x00012CF0 (disc)
 * Callee   : `sub_13C80`, at 0x00013C80 (disc)
 * Global   : `lua_config_methods_file`, at 0x10019668 (disc)
 * Global   : `g_100062E0`, at 0x100062E0 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x0088B2AC, 0x0088B2F4, 0x0088B32C, 0x00890070, 0x00890074,
 *            0x00890094 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers -mno-sum-in-toc
 *            -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_B9A98.cpp
 *
 * The source is by cadelass, who wrote it from the European build,
 * BCES00052 v01.00, and matched it there.  Here it has the disc's
 * addresses and is written in C++.  The names, the types and the layouts
 * are inferences.
 *
 * The file is C++, as the game's own files are where this function lies
 * (docs/COMPILER.md, the language of the game's files).  `extern "C"`
 * keeps the aliases as the symbols the gate places.
 */

struct lua_check {
    int a[3];
};

struct BotConfig {
    float f_0;
    float f_4;
    int f_8;
    int f_c;
    int f_10;
    float f_14;
    float f_18;
    int f_1c;
    int f_20;
    float f_24;
    float f_28;
    float f_2c;
    int f_30;
    float f_34;
};

extern const char lua_config_methods_file[];
extern const char g_100062E0[];

extern "C" struct BotConfig *sub_10F20(int, int, const char *, int, unsigned long long);
extern "C" void sub_11280(int, const char *, struct lua_check *);
extern "C" int sub_12880(int, int, struct lua_check *);
extern "C" int sub_12CF0(int, int, const char *, int, struct lua_check *);
extern "C" void sub_13C80(int, struct BotConfig *, const char *);

extern "C" int sub_B9A98(int state)
{
    struct lua_check err;
    if ((bool)(!sub_12CF0(state, 1, "BotConfig", 0, &err) || !sub_12880(state, 2, &err))) {
        goto report;
    } else {
        struct BotConfig *self = sub_10F20(0, sizeof(struct BotConfig), lua_config_methods_file,
                                           695, (unsigned int)g_100062E0 + 0x308ull);
        self->f_0 = 1.0f;
        self->f_4 = 1.0f;
        self->f_8 = 0;
        self->f_c = 0;
        self->f_10 = 0;
        self->f_14 = 1.0f;
        self->f_18 = 1.0f;
        self->f_1c = 0;
        self->f_20 = 0;
        self->f_24 = 8.0f;
        self->f_28 = 0.0f;
        self->f_2c = 1.0f;
        self->f_30 = 0;
        self->f_34 = 0.0f;
        sub_13C80(state, self, "BotConfig");
    }
    return 1;
report:
    sub_11280(state, "#ferror in function 'new'.", &err);
    return 0;
}
