/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Four functions of one source file: a function here calls another as a
 * routine of its own file, and the compiler makes the call so only when it
 * has both.
 *
 * * `sub_7EAB8`: a leaf routine.
 * * `sub_7EB48`: a routine of two calls and four branches.
 * * `sub_7EBF0`: a routine of four calls and two branches.
 * * `sub_7EC90`: a routine of five calls and two branches.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_7EAB8`
 * Address  : 0x0007EAB8 (disc)
 * Extent   : 0x0007EAB8 .. 0x0007EB44 (140 bytes, 35 instructions)
 * Symbol   : `sub_7EB48`
 * Address  : 0x0007EB48 (disc)
 * Extent   : 0x0007EB48 .. 0x0007EBF0 (168 bytes, 42 instructions)
 * Symbol   : `sub_7EBF0`
 * Address  : 0x0007EBF0 (disc)
 * Extent   : 0x0007EBF0 .. 0x0007EC90 (160 bytes, 40 instructions)
 * Symbol   : `sub_7EC90`
 * Address  : 0x0007EC90 (disc)
 * Extent   : 0x0007EC90 .. 0x0007ED88 (248 bytes, 62 instructions)
 * Callee   : `sub_11E40`, at 0x00011E40 (disc)
 * Callee   : `sub_12BB0`, at 0x00012BB0 (disc)
 * Callee   : `sub_13490`, at 0x00013490 (disc)
 * Callee   : `sub_13E90`, at 0x00013E90 (disc)
 * Callee   : `sub_7B350`, at 0x0007B350 (disc)
 * Callee   : `sub_7D748`, at 0x0007D748 (disc)
 * Global   : `g_1036BA44`, at 0x1036BA44 (disc)
 * Global   : `g_1036BC0C`, at 0x1036BC0C (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x0088B1F8, 0x0088B200, 0x0088B204 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only unit_7EAB8.cpp
 *
 * The source of `sub_7EAB8`, `sub_7EB48`, `sub_7EBF0` and `sub_7EC90` is
 * by cadelass, who wrote it from the European build, BCES00052 v01.00, and
 * matched it there.  Here it has the disc's addresses, and callers and
 * callees stand in one file and share their types.  The names, the types
 * and the layouts are inferences.
 *
 * The file is C++, as the game's own files are where these functions lie
 * (docs/COMPILER.md, the language of the game's files).  `extern "C"`
 * keeps the aliases as the symbols the gate places.
 */

typedef unsigned int Word;
typedef float Vec __attribute__((vector_size(16)));

struct Matrix {
    Vec row[4];
};

struct Entry {
    Word field[16];
    Matrix matrix;
};

struct Queue {
    Entry entries[8];
    Word next, count;
};

struct Holder {
    char pad_0[0x58];
    Word pending;
};

struct State {
    char pad_0[0x20];
    Word mode;
};

extern State g_1036BA44;
extern Word g_1036BC0C;

extern "C" {
bool sub_13490();
Holder *sub_7B350();
void sub_7D748(Holder *, Entry *);
void sub_12BB0(void *, const void *, unsigned int);
void sub_11E40(Entry *, void *);
void sub_13E90(void *, int);
}

static inline Word wrap(Word index)
{
    Word adjusted = index + 8;
    Word negative = ((long long)index - 0xfffffff8LL) >> 63;
    Word value = adjusted - ((adjusted - index) & negative);
    Word below = ((long long)value - 8) >> 63;
    Word reduced = value - 8;
    return reduced - ((reduced - value) & below);
}

extern "C" Entry *sub_7EAB8(Queue *q)
{
    Entry *e = &q->entries[q->next];
    e->field[11] = e->field[10] = -1;
    e->field[13] = e->field[12] = 1;
    e->field[14] = 0;
    q->next = wrap(q->next + 1);
    q->count++;
    return e;
}

extern "C" bool sub_7EB48(Queue *)
{
    Holder *holder = sub_7B350();
    if (holder->pending == 0 && g_1036BC0C - 7 > 2) {
        if (sub_13490()) {
            if (g_1036BA44.mode != 7)
                return g_1036BA44.mode == 9;
            else
                return true;
        } else {
            return false;
        }
    } else {
        return true;
    }
}

extern "C" void sub_7EBF0(Queue *q, void *arg)
{
    if (!q->count && !sub_7EB48(q)) {
        sub_13E90(arg, 0);
        return;
    }
    Entry *e = sub_7EAB8(q);
    sub_11E40(e, arg);
    e->field[9] = 1;
}

extern "C" void sub_7EC90(Queue *q, Word a, Word b, Word c, Word d, Word e, Word f, Matrix matrix)
{
    Entry item;
    item.field[8] = a;
    item.field[9] = 0;
    item.field[10] = b;
    item.field[11] = c;
    item.field[14] = d;
    item.field[12] = e;
    item.field[13] = f;
    item.matrix = matrix;
    if (!q->count && !sub_7EB48(q)) {
        sub_7D748(sub_7B350(), &item);
        return;
    }
    sub_12BB0(sub_7EAB8(q), &item, sizeof(item));
}
