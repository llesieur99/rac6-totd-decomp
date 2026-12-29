/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * 17 functions of one source file: a function here calls another as a
 * routine of its own file, and the compiler makes the call so only when it
 * has both.
 *
 * * `sub_36A10`: a routine of one call and four branches.
 * * `sub_36AC8`: a routine of one call.
 * * `sub_36B00`: a routine of one call and three branches.
 * * `sub_36C50`: a leaf routine.
 * * `sub_36DE0`: a routine of two calls and two branches.
 * * `sub_36E78`: a routine of two calls and two branches.
 * * `sub_36F08`: a routine of two calls and two branches.
 * * `sub_36FC0`: a routine of three calls and one branch.
 * * `sub_37048`: a routine of five calls and one branch.
 * * `sub_37140`: a routine of one call.
 * * `sub_37168`: a routine of two calls and three branches.
 * * `sub_37208`: a routine of three calls and four branches.
 * * `sub_372B8`: a routine of two calls and two branches.
 * * `sub_37318`: a routine of two calls and two branches.
 * * `sub_37378`: a routine of two calls and two branches.
 * * `sub_373D8`: a routine of four calls and two branches.
 * * `sub_375B0`: a routine of five calls and one branch.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_36A10`
 * Address  : 0x00036A10 (disc)
 * Extent   : 0x00036A10 .. 0x00036AC8 (184 bytes, 46 instructions)
 * Symbol   : `sub_36AC8`
 * Address  : 0x00036AC8 (disc)
 * Extent   : 0x00036AC8 .. 0x00036AEC (36 bytes, 9 instructions)
 * Symbol   : `sub_36B00`
 * Address  : 0x00036B00 (disc)
 * Extent   : 0x00036B00 .. 0x00036C50 (336 bytes, 84 instructions)
 * Symbol   : `sub_36C50`
 * Address  : 0x00036C50 (disc)
 * Extent   : 0x00036C50 .. 0x00036C58 (8 bytes, 2 instructions)
 * Symbol   : `sub_36DE0`
 * Address  : 0x00036DE0 (disc)
 * Extent   : 0x00036DE0 .. 0x00036E78 (152 bytes, 38 instructions)
 * Symbol   : `sub_36E78`
 * Address  : 0x00036E78 (disc)
 * Extent   : 0x00036E78 .. 0x00036F08 (144 bytes, 36 instructions)
 * Symbol   : `sub_36F08`
 * Address  : 0x00036F08 (disc)
 * Extent   : 0x00036F08 .. 0x00036F98 (144 bytes, 36 instructions)
 * Symbol   : `sub_36FC0`
 * Address  : 0x00036FC0 (disc)
 * Extent   : 0x00036FC0 .. 0x00037048 (136 bytes, 34 instructions)
 * Symbol   : `sub_37048`
 * Address  : 0x00037048 (disc)
 * Extent   : 0x00037048 .. 0x00037118 (208 bytes, 52 instructions)
 * Symbol   : `sub_37140`
 * Address  : 0x00037140 (disc)
 * Extent   : 0x00037140 .. 0x00037168 (40 bytes, 10 instructions)
 * Symbol   : `sub_37168`
 * Address  : 0x00037168 (disc)
 * Extent   : 0x00037168 .. 0x00037208 (160 bytes, 40 instructions)
 * Symbol   : `sub_37208`
 * Address  : 0x00037208 (disc)
 * Extent   : 0x00037208 .. 0x000372B8 (176 bytes, 44 instructions)
 * Symbol   : `sub_372B8`
 * Address  : 0x000372B8 (disc)
 * Extent   : 0x000372B8 .. 0x00037318 (96 bytes, 24 instructions)
 * Symbol   : `sub_37318`
 * Address  : 0x00037318 (disc)
 * Extent   : 0x00037318 .. 0x00037378 (96 bytes, 24 instructions)
 * Symbol   : `sub_37378`
 * Address  : 0x00037378 (disc)
 * Extent   : 0x00037378 .. 0x000373D8 (96 bytes, 24 instructions)
 * Symbol   : `sub_373D8`
 * Address  : 0x000373D8 (disc)
 * Extent   : 0x000373D8 .. 0x00037438 (96 bytes, 24 instructions)
 * Symbol   : `sub_375B0`
 * Address  : 0x000375B0 (disc)
 * Extent   : 0x000375B0 .. 0x00037680 (208 bytes, 52 instructions)
 * Callee   : `sub_10B10`, at 0x00010B10 (disc)
 * Callee   : `sub_10D70`, at 0x00010D70 (disc)
 * Callee   : `sub_119B0`, at 0x000119B0 (disc)
 * Callee   : `sub_11D30`, at 0x00011D30 (disc)
 * Callee   : `sub_12150`, at 0x00012150 (disc)
 * Callee   : `sub_121C0`, at 0x000121C0 (disc)
 * Callee   : `sub_12470`, at 0x00012470 (disc)
 * Callee   : `sub_12920`, at 0x00012920 (disc)
 * Callee   : `sub_13600`, at 0x00013600 (disc)
 * Callee   : `sub_137A0`, at 0x000137A0 (disc)
 * Callee   : `sub_137C0`, at 0x000137C0 (disc)
 * Callee   : `sub_13C00`, at 0x00013C00 (disc)
 * Callee   : `sub_13E10`, at 0x00013E10 (disc)
 * Callee   : `sub_36178`, at 0x00036178 (disc)
 * Callee   : `sub_36F98`, at 0x00036F98 (disc)
 * Global   : `g_101AEF28`, at 0x101AEF28 (disc)
 * Global   : `g_101AF0D8`, at 0x101AF0D8 (disc)
 * Global   : `g_101EFB20`, at 0x101EFB20 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x00889AF4, 0x00889AF8, 0x00889AFC, 0x00889B00, 0x00889B04,
 *            0x00889B08, 0x00889B0C, 0x00889B10, 0x00889B14, 0x00889B18,
 *            0x00889B1C, 0x00889B20, 0x00889B24, 0x00889B28, 0x00889B2C,
 *            0x00889B30, 0x00889B34, 0x00889B38, 0x00889B3C, 0x00889B40,
 *            0x00889B44, 0x00889B48 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only unit_36A10.cpp
 *
 * The source of `sub_36B00`, `sub_36DE0`, `sub_36E78`, `sub_36F08`,
 * `sub_36FC0`, `sub_37048` and `sub_375B0` is by cadelass, who wrote it
 * from the European build, BCES00052 v01.00, and matched it there.  Here
 * it has the disc's addresses, and callers and callees stand in one file
 * and share their types.  The names, the types and the layouts are
 * inferences.
 *
 * The file is C++, as the game's own files are where these functions lie
 * (docs/COMPILER.md, the language of the game's files).  `extern "C"`
 * keeps the aliases as the symbols the gate places.
 */

struct Channel {
    char pad_0[0x400];
    bool active;
    char pad_401;
    bool locked;
    char pad_403[5];
};

struct Channels {
    char pad_0[0x488];
    Channel row[1];
};

struct Record {
    unsigned int title;
    unsigned int text;
    unsigned int flags;
};

struct Entry {
    char pad_0[8];
    const char *text;
};

struct Table;

extern Channels g_101EFB20;
extern bool g_101AEF28;
extern Table g_101AF0D8;

extern "C" {
bool sub_36AC8(unsigned int kind);
Record *sub_11D30(unsigned int kind, unsigned int number);
int sub_12470(unsigned int kind);
int sub_137C0(unsigned int kind);
int sub_10D70(unsigned int kind);
const char *sub_10B10(unsigned int kind);
const char *sub_121C0(unsigned int kind);
const char *sub_12150(unsigned int kind);
int sub_119B0(Channel *channel);
int sub_13600(unsigned int kind);
void sub_36178(unsigned int kind);
void sub_13C00(Table *table);
void sub_13E10(void (*function)());
void sub_36F98();
int sub_137A0(Table *table, unsigned int name);
Entry *sub_12920(Table *table, unsigned int key, int);
}

extern "C" bool sub_36A10(unsigned int kind)
{
    if (kind == 3 && sub_36A10(18))
        return false;
    Channel *c = &g_101EFB20.row[kind];
    return c->active && !c->locked && kind != 0;
}

extern "C" bool sub_36AC8(unsigned int kind)
{
    return sub_36A10(kind);
}

/* The kind asked for, or the one that stands for it. */
static inline unsigned long long actual(unsigned long long kind)
{
    if (kind == 3)
        return sub_36AC8(18) ? 18 : 3;
    return kind;
}

static inline unsigned int actual_of(unsigned int kind)
{
    if (kind == 3)
        return sub_36AC8(18) ? 18 : 3;
    return kind;
}

extern "C" const char *sub_36B00(unsigned int kind)
{
    if (kind == 3 && sub_36AC8(18))
        kind = 18;
    switch (kind) {
    case 0: return "GM_IMAGE_01";
    case 1: return "GM_IMAGE_02";
    case 2: return "GM_IMAGE_03";
    case 3: return "GM_IMAGE_04";
    case 4: return "GM_IMAGE_05";
    case 5: return "GM_IMAGE_06";
    case 6: return "GM_IMAGE_07";
    case 7: return "GM_IMAGE_08";
    case 8: return "GM_IMAGE_09";
    case 9: return "GM_IMAGE_10";
    case 10: return "GM_IMAGE_11";
    case 11: return "GM_IMAGE_12";
    case 12: return "GM_IMAGE_13";
    case 13: return "GM_IMAGE_14";
    case 14: return "GM_IMAGE_15";
    case 15: return "GM_IMAGE_16";
    case 16: return "GM_IMAGE_17";
    case 17: return "GM_IMAGE_18";
    case 18: return "GM_IMAGE_19";
    default: return "none";
    }
}

extern "C" bool sub_36C50(unsigned int)
{
    return true;
}

extern "C" bool sub_36DE0(unsigned long long kind, unsigned int number)
{
    Record *record = sub_11D30(actual(kind), number - 1);
    if (!record)
        return false;
    return !(record->flags & 2);
}

extern "C" bool sub_36E78(unsigned long long kind, unsigned int number)
{
    Record *record = sub_11D30(actual(kind), number - 1);
    if (!record)
        return false;
    return record->flags & 1;
}

extern "C" bool sub_36F08(unsigned long long kind, unsigned int number)
{
    Record *record = sub_11D30(actual(kind), number - 1);
    if (!record)
        return false;
    return record->flags & 2;
}

extern "C" int sub_36FC0(unsigned long long kind)
{
    return sub_12470(actual(kind));
}

extern "C" int sub_37048(unsigned long long kind)
{
    kind = actual(kind);
    return sub_137C0(kind) + sub_12470(kind);
}

extern "C" int sub_37140(unsigned int kind)
{
    return sub_13600(kind);
}

static inline bool holds(int number, unsigned int kind)
{
    return number == sub_37140(kind) && sub_36AC8(kind);
}

extern "C" bool sub_37168(int number)
{
    for (unsigned long long i = 0; i != 19; i++) {
        if (holds(number, i))
            return true;
    }
    return false;
}

extern "C" int sub_37208(unsigned int kind)
{
    if (kind == 3 && sub_36AC8(18))
        kind = 18;
    if (kind == 19) {
        unsigned int sum = 0;
        for (unsigned long long i = 0; i != 19; i++)
            sum += sub_10D70(i);
        return sum;
    }
    return sub_10D70(kind);
}

extern "C" const char *sub_372B8(unsigned int kind)
{
    if (kind == 3 && sub_36AC8(18))
        kind = 18;
    return sub_10B10(kind);
}

extern "C" const char *sub_37318(unsigned int kind)
{
    if (kind == 3 && sub_36AC8(18))
        kind = 18;
    return sub_121C0(kind);
}

extern "C" const char *sub_37378(unsigned int kind)
{
    if (kind == 3 && sub_36AC8(18))
        kind = 18;
    return sub_12150(kind);
}

extern "C" void sub_373D8(unsigned int kind)
{
    if (sub_36A10(kind) && sub_36C50(sub_37140(kind)))
        sub_36178(kind);
}

extern "C" int sub_375B0(unsigned long long kind)
{
    kind = actual(kind);
    return sub_137C0(kind) + sub_12470(kind);
}

static inline Table *table()
{
    if (!g_101AEF28) {
        sub_13C00(&g_101AF0D8);
        g_101AEF28 = true;
        sub_13E10(sub_36F98);
    }
    return &g_101AF0D8;
}

static inline const char *text_of(unsigned int name)
{
    name = sub_137A0(table(), name);
    Entry *entry = sub_12920(table(), name, 0);
    return entry ? entry->text : "";
}
