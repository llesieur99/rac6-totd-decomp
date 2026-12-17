/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Two SPU job registrations sharing one static object. The first call
 * fills the eight bytes immediately before the four initialised fields.
 * Each setup is followed by a registration. The handles at offsets
 * 0x800 and 0x900 are released in reverse order.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-exceptions -ffunction-sections
 * TOC      : 0x0089FF20 (disc)
 * Slots    : 0x008A7610, 0x008A7618, 0x008A761C, 0x008A7620,
 *            0x008A7624, 0x008A7628, 0x008A762C, 0x008A7630 (disc)
 * Global   : `g_1064FC80`, at 0x1064FC80 (disc)
 * Global   : `job_10198080`, at 0x10198080 (disc)
 * Global   : `job_10198080_size`, at 0x00000C10 (disc)
 * Global   : `job_1019A980`, at 0x1019A980 (disc)
 * Global   : `job_1019A980_size`, at 0x00001890 (disc)
 * Callee   : `sub_510C20`, at 0x00510C20 (disc)
 * Callee   : `sub_250488`, at 0x00250488 (disc), to 0x7E4380
 * Callee   : `sub_2529F8`, at 0x002529F8 (disc), to 0x7E7838
 * Callee   : `sub_251658`, at 0x00251658 (disc), to 0x7E7268
 * Symbol   : `_Z41__static_initialization_and_destruction_0ii`
 * Address  : 0x0051F6F0
 * Extent   : 0x0051F6F0 .. 0x0051F808 (280 bytes)
 * Symbol   : `_GLOBAL__D_registration_51F6F0`
 * Address  : 0x0051F808
 * Extent   : 0x0051F808 .. 0x0051F818 (16 bytes)
 * Symbol   : `_GLOBAL__I_registration_51F6F0`
 * Address  : 0x0051F818
 * Extent   : 0x0051F818 .. 0x0051F828 (16 bytes)
 *
 * The TOC holds the two image addresses and their absolute size symbols.
 * The two thunks select mode 0 or 1 at priority 0xffff. The names, field
 * types and source layout are hypotheses. Address models the untruncated
 * sums at the calls, including the call to the setter at 0x510C20.
 * Only the four stores and the offsets constrain the shared state here.
 *
 *     python tools/verify_bodies.py --disc-only unit_51F6F0.cpp
 *
 * Controls move the TOC slots and callees, change each image or count,
 * or reverse the order of the two releases.
 */

typedef unsigned long long Address;

struct State_51F6F0 {
    char prefix[0x610];
    float f_610;
    unsigned int f_614;
    float f_618;
    float f_61c;
    char storage[0x2e8];
};

extern "C" {
    extern State_51F6F0 g_1064FC80;
    extern char job_10198080[];
    extern char job_10198080_size[];
    extern char job_1019A980[];
    extern char job_1019A980_size[];
    void sub_510C20(Address);
    void sub_250488(Address, Address, int);
    void sub_2529F8(Address, char *, unsigned int, int);
    void sub_251658(Address);
}

struct JobRegistration_51F6F0 {
    JobRegistration_51F6F0()
    {
        const Address base = (unsigned int)&g_1064FC80;
        sub_510C20(base + 0x608);
        g_1064FC80.f_610 = 5.0f;
        g_1064FC80.f_614 = 0;
        g_1064FC80.f_618 = 100.0f;
        g_1064FC80.f_61c = 1.0f;
        sub_250488(base + 0x620, base + 0x680, 0x180);
        sub_2529F8(base + 0x800, job_10198080,
                   (unsigned int)job_10198080_size, 0);
        sub_250488(base + 0x808, base + 0x880, 0x80);
        sub_2529F8(base + 0x900, job_1019A980,
                   (unsigned int)job_1019A980_size, 0);
    }

    ~JobRegistration_51F6F0()
    {
        const Address base = (unsigned int)&g_1064FC80;
        sub_251658(base + 0x900);
        sub_251658(base + 0x800);
    }
};

JobRegistration_51F6F0 registration_51F6F0;
