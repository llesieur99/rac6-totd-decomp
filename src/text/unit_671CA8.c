/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Lua protected execution. The parser and protected call invoke the
 * same routine inside this translation unit. The callback is entered
 * on the first return only. Raising an error transfers back through
 * the saved context or invokes the panic hook and exits.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * TOC      : 0x008AFE5C (disc)
 * Slots    : 0x008A9FF4, 0x008A9FF8, 0x008A9FFC (disc)
 * Function : `sub_672360`, at 0x00672360 (disc), its descriptor at 0x0087E038
 * Callee   : `sub_59E630`, at 0x0059E630 (disc), to 0x826A10
 * Callee   : `sub_59DE10`, at 0x0059DE10 (disc), to 0x826B34
 * Callee   : `sub_814608`, at 0x00814608 (disc)
 * Callee   : `sub_674D50`, at 0x00674D50 (disc)
 * Callee   : `sub_678518`, at 0x00678518 (disc)
 * Callee   : `sub_67EFA8`, at 0x0067EFA8 (disc)
 * Symbol   : `sub_671CA8`
 * Address  : 0x00671CA8
 * Extent   : 0x00671CA8 .. 0x00671D38 (144 bytes)
 * Symbol   : `sub_671D38`
 * Address  : 0x00671D38
 * Extent   : 0x00671D38 .. 0x00671DA4 (108 bytes)
 * Symbol   : `sub_671DA8`
 * Address  : 0x00671DA8
 * Extent   : 0x00671DA8 .. 0x00671F10 (360 bytes)
 * Symbol   : `sub_671F10`
 * Address  : 0x00671F10
 * Extent   : 0x00671F10 .. 0x00672130 (544 bytes)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -ffunction-sections
 *
 * The first handler ends at its return. The throw ends with the exit
 * call and its patch point. The parser includes four alignment bytes.
 * The protected call extends through the last error case.
 *
 *     python tools/verify_bodies.py --disc-only unit_671CA8.c
 *
 * Verify each section, the callback descriptor and both error strings.
 * The names and types are inferences. See docs/LUA.md for the reference
 * to Lua 5.0.2, licence, frame offsets and negative controls.
 */

#include "lua_vm.h"

extern int sub_59E630(unsigned int *) __attribute__((returns_twice));

int sub_671CA8(struct State *state, Action run, void *data)
{
    struct Handler current;
    current.status = 0;
    current.previous = state->handler;
    state->handler = &current;
    if (!sub_59E630(current.context))
        run(state, data);
    state->handler = current.previous;
    return current.status;
}

extern void sub_59DE10(unsigned int *, int) __attribute__((noreturn));
extern void sub_814608(int) __attribute__((noreturn));

void sub_671D38(struct State *state, int error)
{
    if (state->handler) {
        state->handler->status = error;
        sub_59DE10(state->handler->context, 1);
    } else {
        state->runtime->panic(state);
        sub_814608(1);
    }
}

extern void *sub_67EFA8(struct State *, const char *, unsigned int);

static inline void error_value(struct State *s, int status,
                               struct Value *result)
{
    switch (status) {
    case 4:
        result->tag = 4;
        result->data.pointer = sub_67EFA8(s, "not enough memory", 17);
        break;
    case 5:
        result->tag = 4;
        result->data.pointer = sub_67EFA8(s, "error in error handling", 23);
        break;
    case 1:
    case 3:
        *result = s->top[-1];
        break;
    }
    s->top = result + 1;
}

struct Parser {
    struct Stream *reader;
    void *buffer;
    unsigned int capacity;
    int binary;
};

extern void *sub_678518(struct State *, void *, unsigned int, unsigned int);
extern void sub_672360(struct State *, void *);

int sub_671DA8(struct State *s, struct Stream *stream, int binary)
{
    int status;
    struct Parser p;
    int start = (char *)s->top - (char *)s->stack;
    p.reader = stream;
    p.binary = binary;
    p.buffer = 0;
    p.capacity = 0;
    status = sub_671CA8(s, sub_672360, &p);
    p.buffer = sub_678518(s, p.buffer, p.capacity, 0);
    p.capacity = 0;
    if (status)
        error_value(s, status, (struct Value *)((char *)s->stack + start));
    return status;
}

extern void sub_674D50(struct State *, struct Value *);

int sub_671F10(struct State *s, Action run, void *data,
               int oldtop, int handler)
{
    unsigned short depth = s->depth;
    int frame = (char *)s->frame - (char *)s->frames;
    unsigned char allowed = s->allow;
    int saved = s->error_index;
    int status;
    s->error_index = handler;
    status = sub_671CA8(s, run, data);
    if (status) {
        struct Value *result =
            (struct Value *)((char *)s->stack + oldtop);
        sub_674D50(s, result);
        error_value(s, status, result);
        s->depth = depth;
        s->frame = (struct Frame *)((char *)s->frames + frame);
        s->base = s->frame->base;
        s->allow = allowed;
        s->limit = s->stack + s->stack_size - 1;
        if (s->capacity > 4096 && s->frame - s->frames + 1 < 4096) {
            struct Frame *start = s->frames;
            s->frames = sub_678518(s, start,
                s->capacity * sizeof(*start), 4096 * sizeof(*start));
            s->capacity = 4096;
            s->frame = s->frames + (s->frame - start);
            s->end = s->frames + s->capacity;
        }
    }
    s->error_index = saved;
    return status;
}
