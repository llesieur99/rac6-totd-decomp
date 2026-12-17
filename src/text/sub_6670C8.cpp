/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Run a string as the Lua chunk named execute. The method at offset 20
 * checks both statuses. It is looked up before loading, then again
 * before the protected call. A loading error skips the second call.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Symbol   : `sub_6670C8`
 * Address  : 0x006670C8
 * Extent   : 0x006670C8 .. 0x006671B4 (236 bytes)
 * Package  : not claimed
 * TOC      : 0x008AFE5C (disc)
 * Slot     : 0x008A9DE8 (disc)
 * Strings  : 0x10014730 (disc)
 * Function : `sub_667290`, at 0x00667290 (disc), its descriptor at 0x0087DA08
 * Callee   : `sub_667370`, at 0x00667370 (disc)
 * Callee   : `sub_668D58`, at 0x00668D58 (disc)
 * Callee   : `sub_6696C8`, at 0x006696C8 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-exceptions -ffunction-sections
 *
 * Verify the complete linked body at each claimed placement.
 *     python tools/verify_bodies.py --disc-only sub_6670C8.cpp
 *
 * The names are aliases. Types and layout are inferred from the code.
 * See docs/LUA.md for the Lua 5.0.2 reference, licence and controls.
 */

#include "lua_vm.h"

struct Runner;

struct Methods {
    char prefix[20];
    bool (*check)(struct Runner *, int);
};

struct Runner {
    struct Methods *methods;
    struct State *state;
    char context[1];
};

extern "C" {
    const char *sub_667290(struct State *, struct Input *, unsigned int *);
    void sub_667370(char *);
    int sub_668D58(struct State *, Reader, struct Input *, const char *);
    int sub_6696C8(struct State *, int, int, int);

bool sub_6670C8(struct Runner *self, const char *text)
{
    struct Input input;
    input.text = text;
    input.read = 0;
    sub_667370(self->context);
    bool error = self->methods->check(self,
        sub_668D58(self->state, sub_667290, &input, "execute"));
    if (!error)
        error = self->methods->check(self,
            sub_6696C8(self->state, 0, 0, 0));
    return !error;
}
}
