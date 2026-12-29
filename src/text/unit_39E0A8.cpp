/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Two functions of one source file: a function here calls another as a
 * routine of its own file, and the compiler makes the call so only when it
 * has both.
 *
 * * `sub_39E0A8`: a routine of one call and three branches.
 * * `sub_39E150`: a routine of one call and one branch.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_39E0A8`
 * Address  : 0x0039E0A8
 * Extent   : 0x0039E0A8 .. 0x0039E150 (168 bytes, 42 instructions)
 * Symbol   : `sub_39E150`
 * Address  : 0x0039E150
 * Extent   : 0x0039E150 .. 0x0039E1A0 (80 bytes, 20 instructions)
 * Global   : `g_1035E998`, at 0x1035E998 (disc)
 * TOC      : 0x0089FF20 (disc)
 * Slot     : 0x008A2D6C (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only unit_39E0A8.cpp
 *
 * The names, the types and the layouts are inferences.
 *
 * The file is C++, as the game's own files are where these functions lie
 * (docs/COMPILER.md, the language of the game's files).  `extern "C"`
 * keeps the aliases as the symbols the gate places.
 */

struct Event {
    int type;
    char pad_4[0x18];
    unsigned int value;
};

struct Listener {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void notify(Event *);
};

struct Subject {
    char pad_0[0x90];
    Listener *listeners[16];
    unsigned int count;
};

extern "C" void sub_39E0A8(Subject *subject, Event *event)
{
    for (unsigned int i = 0; i < subject->count; i++) {
        Listener *listener = subject->listeners[i];
        if (listener)
            listener->notify(event);
    }
}

struct Data {
    char pad_0[4];
    unsigned int f_4;
};

struct Source {
    char pad_0[0x40];
    Data *data;
};

extern Subject *g_1035E998;

extern "C" void sub_39E150(Source *source)
{
    Event event;
    if (g_1035E998) {
        event.value = source->data->f_4;
        event.type = 4;
        sub_39E0A8(g_1035E998, &event);
    }
}
