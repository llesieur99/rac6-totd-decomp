/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Static registration of an embedded SPU job. The two callers pass
 * priority 0xffff and select destruction (0) or construction (1).
 * The constructor sets up storage and registers the image. The
 * destructor releases the same handle. The names and the original
 * types are hypotheses. Offsets are in bytes.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-exceptions -ffunction-sections
 * TOC      : 0x0089FF20 (disc)
 * Slots    : 0x008A6E8C, 0x008A6E94, 0x008A6E98 (disc)
 * Global   : `g_10615900`, at 0x10615900 (disc)
 * Global   : `job_10173680`, at 0x10173680 (disc)
 * Global   : `job_10173680_size`, at 0x00000E90 (disc)
 * Callee   : `sub_250488`, at 0x00250488 (disc), to 0x7E4380
 * Callee   : `sub_2529F8`, at 0x002529F8 (disc), to 0x7E7838
 * Callee   : `sub_251658`, at 0x00251658 (disc), to 0x7E7268
 * Symbol   : `_Z41__static_initialization_and_destruction_0ii`
 * Address  : 0x004BE000
 * Extent   : 0x004BE000 .. 0x004BE0B8 (184 bytes)
 * Symbol   : `_GLOBAL__D_registration_4BE000`
 * Address  : 0x004BE0B8
 * Extent   : 0x004BE0B8 .. 0x004BE0C8 (16 bytes)
 * Symbol   : `_GLOBAL__I_registration_4BE000`
 * Address  : 0x004BE0C8
 * Extent   : 0x004BE0C8 .. 0x004BE0D8 (16 bytes)
 *
 * The image header places the SPU entry within the stored bytes.
 * A linker symbol models the third argument, a size of 3728 bytes.
 * Its value is passed as a count and never dereferenced. The first
 * section includes four bytes of assembler alignment after the return.
 *
 * Verify all three linked sections and the three TOC entries together.
 *     python tools/verify_bodies.py --disc-only unit_4BE000.cpp
 * Move the size symbol or the registration call as negative controls.
 */

typedef unsigned long long Address;

extern "C" {
    extern char g_10615900[];
    extern char job_10173680[];
    extern char job_10173680_size[];
    void sub_250488(Address, Address, int);
    void sub_2529F8(Address, char *, unsigned int, int);
    void sub_251658(Address);
}

struct JobRegistration_4BE000 {
    JobRegistration_4BE000()
    {
        const Address base = (unsigned int)g_10615900;
        sub_250488(base + 0x4, base + 0x80, 0x80);
        sub_2529F8(base + 0x100, job_10173680,
                   (unsigned int)job_10173680_size, 0);
    }

    ~JobRegistration_4BE000()
    {
        const Address base = (unsigned int)g_10615900;
        sub_251658(base + 0x100);
    }
};

JobRegistration_4BE000 registration_4BE000;
