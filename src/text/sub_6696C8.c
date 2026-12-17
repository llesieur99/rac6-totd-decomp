/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Prepare a protected call. The handler can be a stack or pseudo-index.
 * Preserve the call and handler positions as offsets so the stack can
 * move.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Address  : 0x006696C8
 * Extent   : 0x006696C8 .. 0x006697E8 (288 bytes)
 * Package  : not claimed
 * TOC      : 0x008AFE5C (disc)
 * Slot     : 0x008A9E2C (disc)
 * Function : `sub_669060`, at 0x00669060 (disc), its descriptor at 0x0087DBD8
 * Callee   : `sub_671F10`, at 0x00671F10 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *
 * The extent includes four bytes of section alignment after the body.
 *
 * Verify the complete linked body at each claimed placement.
 *     python tools/verify_bodies.py --disc-only sub_6696C8.c
 *
 * The names are aliases. Types and layout are inferred from the code.
 * See docs/LUA.md for the Lua 5.0.2 reference, licence and controls.
 */

#include "lua_vm.h"

struct Request {
    struct Value *function;
    int results;
};

extern void sub_669060(struct State *, void *);
extern int sub_671F10(struct State *, Action, void *, int, int);

static struct Value *lookup(struct State *s, int index)
{
    if (index > 0)
        return s->base + (index - 1);
    if (index > -10000)
        return s->top + index;
    switch (index) {
    case -10000:
        return &s->runtime->registry;
    case -10001:
        return &s->globals;
    default: {
        struct Closure *fn = s->base[-1].data.pointer;
        int up = -10001 - index;
        return up <= fn->count ? &fn->values[up - 1] : 0;
    }
    }
}

int sub_6696C8(struct State *s, int args, int results, int handler)
{
    struct Request call;
    int error = handler == 0 ? 0 :
        (char *)lookup(s, handler) - (char *)s->stack;
    call.function = s->top - (args + 1);
    call.results = results;
    return sub_671F10(s, sub_669060, &call,
                      (char *)call.function - (char *)s->stack, error);
}
