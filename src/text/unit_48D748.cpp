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
 * Slots    : 0x008A6A88, 0x008A6A90, 0x008A6A94 (disc)
 * Global   : `g_1036BD00`, at 0x1036BD00 (disc)
 * Global   : `job_10170200`, at 0x10170200 (disc)
 * Global   : `job_10170200_size`, at 0x00003420 (disc)
 * Callee   : `sub_250488`, at 0x00250488 (disc), to 0x7E4380
 * Callee   : `sub_2529F8`, at 0x002529F8 (disc), to 0x7E7838
 * Callee   : `sub_251658`, at 0x00251658 (disc), to 0x7E7268
 * Symbol   : `_Z41__static_initialization_and_destruction_0ii`
 * Address  : 0x0048D748
 * Extent   : 0x0048D748 .. 0x0048D800 (184 bytes)
 * Symbol   : `_GLOBAL__D_registration_48D748`
 * Address  : 0x0048D800
 * Extent   : 0x0048D800 .. 0x0048D810 (16 bytes)
 * Symbol   : `_GLOBAL__I_registration_48D748`
 * Address  : 0x0048D810
 * Extent   : 0x0048D810 .. 0x0048D820 (16 bytes)
 *
 * The image header places the SPU entry within the stored bytes.
 * A linker symbol models the third argument, a size of 13344 bytes.
 * Its value is passed as a count and never dereferenced. The first
 * section includes four bytes of assembler alignment after the return.
 *
 * Verify all three linked sections and the three TOC entries together.
 *     python tools/verify_bodies.py --disc-only unit_48D748.cpp
 * Move the size symbol or the registration call as negative controls.
 */

typedef unsigned long long Address;

extern "C" {
    extern char g_1036BD00[];
    extern char job_10170200[];
    extern char job_10170200_size[];
    void sub_250488(Address, Address, int);
    void sub_2529F8(Address, char *, unsigned int, int);
    void sub_251658(Address);
}

struct JobRegistration_48D748 {
    JobRegistration_48D748()
    {
        const Address base = (unsigned int)g_1036BD00;
        sub_250488(base + 0x4, base + 0x80, 0x80);
        sub_2529F8(base + 0x100, job_10170200,
                   (unsigned int)job_10170200_size, 0);
    }

    ~JobRegistration_48D748()
    {
        const Address base = (unsigned int)g_1036BD00;
        sub_251658(base + 0x100);
    }
};

JobRegistration_48D748 registration_48D748;
