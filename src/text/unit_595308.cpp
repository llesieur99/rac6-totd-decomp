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
 * Slots    : 0x008A7D88, 0x008A7D90, 0x008A7D94 (disc)
 * Global   : `g_10673900`, at 0x10673900 (disc)
 * Global   : `job_101A4D00`, at 0x101A4D00 (disc)
 * Global   : `job_101A4D00_size`, at 0x00001EA0 (disc)
 * Callee   : `sub_250488`, at 0x00250488 (disc), to 0x7E4380
 * Callee   : `sub_2529F8`, at 0x002529F8 (disc), to 0x7E7838
 * Callee   : `sub_251658`, at 0x00251658 (disc), to 0x7E7268
 * Callee   : `sub_250018`, at 0x00250018 (disc), to 0x7E6A68
 * Symbol   : `_Z41__static_initialization_and_destruction_0ii`
 * Address  : 0x00595308
 * Extent   : 0x00595308 .. 0x005953D8 (208 bytes)
 * Symbol   : `_GLOBAL__D_registration_595308`
 * Address  : 0x005953D8
 * Extent   : 0x005953D8 .. 0x005953E8 (16 bytes)
 * Symbol   : `_GLOBAL__I_registration_595308`
 * Address  : 0x005953E8
 * Extent   : 0x005953E8 .. 0x005953F8 (16 bytes)
 *
 * The image header places the SPU entry within the stored bytes.
 * A linker symbol models the third argument, a size of 7840 bytes.
 * Its value is passed as a count and never dereferenced.
 * The first section includes four bytes of alignment after the return.
 *
 * Verify the three linked sections together with their TOC entries.
 *     python tools/verify_bodies.py --disc-only unit_595308.cpp
 * Move the size symbol or the registration call as negative controls.
 */

typedef unsigned long long Address;

extern "C" {
    extern char g_10673900[];
    extern char job_101A4D00[];
    extern char job_101A4D00_size[];
    void sub_250018(Address, Address, int, int);
    void sub_250488(Address, Address, int);
    void sub_2529F8(Address, char *, unsigned int, int);
    void sub_251658(Address);
}

struct JobRegistration_595308 {
    JobRegistration_595308()
    {
        const Address base = (unsigned int)g_10673900;
        sub_250018(base + 0x100, base + 0x180, 0x80, 0);
        sub_250488(base + 0x200, base + 0x280, 0x180);
        sub_2529F8(base + 0x400, job_101A4D00,
                   (unsigned int)job_101A4D00_size, 0);
    }

    ~JobRegistration_595308()
    {
        const Address base = (unsigned int)g_10673900;
        sub_251658(base + 0x400);
    }
};

JobRegistration_595308 registration_595308;
