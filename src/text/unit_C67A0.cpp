/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Five functions of one source file: a function here calls another as a
 * routine of its own file, and the compiler makes the call so only when it
 * has both.
 *
 * * `sub_C67A0`: a leaf routine.
 * * `sub_C67C8`: a leaf routine.
 * * `sub_C67F0`: a routine of one call.
 * * `sub_C6840`: a routine of one call.
 * * `sub_C6878`: a routine of 16 calls and 16 branches.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_C67A0`
 * Address  : 0x000C67A0
 * Extent   : 0x000C67A0 .. 0x000C67C8 (40 bytes, 10 instructions)
 * Symbol   : `sub_C67C8`
 * Address  : 0x000C67C8
 * Extent   : 0x000C67C8 .. 0x000C67EC (36 bytes, 9 instructions)
 * Symbol   : `sub_C67F0`
 * Address  : 0x000C67F0
 * Extent   : 0x000C67F0 .. 0x000C683C (76 bytes, 19 instructions)
 * Symbol   : `sub_C6840`
 * Address  : 0x000C6840
 * Extent   : 0x000C6840 .. 0x000C6878 (56 bytes, 14 instructions)
 * Symbol   : `sub_C6878`
 * Address  : 0x000C6878
 * Extent   : 0x000C6878 .. 0x000C6CA0 (1064 bytes, 266 instructions)
 * Callee   : `sub_12960`, at 0x00012960 (disc)
 * Callee   : `sub_14000`, at 0x00014000 (disc)
 * Callee   : `sub_137E0`, at 0x000137E0 (disc)
 * Callee   : `sub_11070`, at 0x00011070 (disc)
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * Global   : `g_10731DA0`, at 0x10731DA0 (disc)
 * Global   : `g_10063D08`, at 0x10063D08 (disc)
 * Global   : `g_106755B0`, at 0x106755B0 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x00890298, 0x0089029C, 0x008902A0, 0x008902A4,
 *            0x008902A8, 0x008902AC, 0x008902B0 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only unit_C67A0.cpp
 *
 * The source of `sub_C6878` is by cadelass, who wrote it from the European
 * build, BCES00052 v01.00, and matched it there.  Here it has the disc's
 * addresses, and callers and callees stand in one file and share their
 * types.  The names, the types and the layouts are inferences.
 *
 * The file is C++, as the game's own files are where these functions lie
 * (docs/COMPILER.md, the language of the game's files).  `extern "C"`
 * keeps the aliases as the symbols the gate places.
 */

typedef unsigned int Word;

struct Entry;

struct Clock { char pad0[0xB4]; float now; };

struct Settings { char pad0[0x24]; int duration; };

struct Part { char pad0[0x210]; bool enabled; };

extern Clock g_10731D00;

struct Actor {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8();
    virtual Part *part(int);
    virtual void v10();
    virtual void hide();
    virtual void show();
    char pad4[4];
    char queue[12];
    Entry *entry;
};

struct Unit {
    char pad0[0x40];
    Actor *actor;
    char pad44[0x11C];
    int duration, kind;
    char pad168[4];
    int limit;
};

struct Key { Word value; };

struct Vec { float x, y, z, w; } __attribute__((aligned(16)));

struct Request {
    Entry *entry;
    char pad4[12];
    Vec position, axes[3];
    char pad50[0x14];
    Word attached;
    char pad68[24];
};

extern Settings g_10063D08;

extern Word g_106755B0;

extern "C" void sub_137E0(Request *, int);

extern "C" void sub_11070(Key *, Request *);

struct State {
    Word state;
    float time;
    bool entered;

    inline bool take() { bool old = entered; entered = 0; return old; }
    inline void set(Word next) { state = next; entered = 1; time = g_10731D00.now; }
};

static inline float random_unit()
{
    Word next = g_106755B0 * 214013u + 2531011u;
    g_106755B0 = next >> 1;
    return (float)(next >> 8) * (1.0f / 16777216.0f);
}

static inline float random_between(float low, float high) { return random_unit() * (high - low) + low; }

struct Trap {
    void (*on_idle)();
    void (*on_active)();
    int kind;
    Unit *unit;
    State state;
    float delay, low, high;
    bool enabled;

    inline Key effect(int id)
    {
        Actor *actor = unit->actor;
        Request request;
        Key key;
        sub_137E0(&request, id);
        request.entry = actor->entry;
        request.attached = 1;
        sub_11070(&key, &request);
        return key;
    }
    inline void enter_idle()
    {
        unit->duration = g_10063D08.duration;
        unit->limit = 64;
        unit->kind = kind;
        unit->actor->part(111)->enabled = false;
        unit->actor->hide();
        if (on_idle) on_idle();
    }
    inline void enter_active()
    {
        delay = 0.0f;
        unit->duration = 0;
        unit->kind = 0;
        unit->actor->part(111)->enabled = true;
        unit->actor->show();
        delay = random_between(low, high);
        if (on_active) on_active();
    }
};

extern char g_10731DA0[];

extern "C" int sub_12960(char *, int);
extern "C" bool sub_14000(char *, float *, float);

extern "C" void sub_C67A0(Trap *trap)
{
    trap->state.set(3);
}

extern "C" void sub_C67C8(Trap *trap)
{
    trap->state.set(1);
}

extern "C" bool sub_C67F0(Trap *trap)
{
    return sub_12960(trap->unit->actor->queue, 105);
}

extern "C" bool sub_C6840(Trap *trap)
{
    return sub_14000(g_10731DA0, &trap->delay, 1.0f);
}

extern "C" void sub_C6878(Trap *trap)
{
    State *state = &trap->state;
    switch (state->state) {
    case 0:
        if (state->take()) trap->enter_idle();
        if (trap->enabled && sub_C67F0(trap)) sub_C67C8(trap);
        break;
    case 1:
        if (state->take()) { trap->delay = 0.5f; trap->effect(24); }
        if (sub_14000(g_10731DA0, &trap->delay, 1.0f)) state->set(2);
        break;
    case 2:
        if (state->take()) trap->enter_active();
        if (trap->enabled && sub_C6840(trap)) sub_C67A0(trap);
        break;
    case 3:
        if (state->take()) { trap->delay = 0.5f; trap->effect(139); }
        if (sub_14000(g_10731DA0, &trap->delay, 1.0f)) state->set(0);
        break;
    }
}
