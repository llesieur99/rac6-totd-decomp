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
 * TOC      : 0x008AFE5C (disc)
 * Slots    : 0x008A8684, 0x008A8688, 0x008A868C (disc)
 * Global   : `g_106D1A80`, at 0x106D1A80 (disc)
 * Global   : `job_1019DB00`, at 0x1019DB00 (disc)
 * Global   : `job_1019DB00_size`, at 0x00000B90 (disc)
 * Callee   : `sub_7E4380`, at 0x007E4380 (disc)
 * Callee   : `sub_7E7838`, at 0x007E7838 (disc)
 * Callee   : `sub_7E7268`, at 0x007E7268 (disc)
 * Symbol   : `_Z41__static_initialization_and_destruction_0ii`
 * Address  : 0x005CDC70
 * Extent   : 0x005CDC70 .. 0x005CDD28 (184 bytes)
 * Symbol   : `_GLOBAL__D_registration_5CDC70`
 * Address  : 0x005CDD28
 * Extent   : 0x005CDD28 .. 0x005CDD38 (16 bytes)
 * Symbol   : `_GLOBAL__I_registration_5CDC70`
 * Address  : 0x005CDD38
 * Extent   : 0x005CDD38 .. 0x005CDD48 (16 bytes)
 *
 * The image header places the SPU entry within the stored bytes.
 * A linker symbol models the third argument, a size of 2960 bytes.
 * Its value is passed as a count and never dereferenced. The first
 * section includes four bytes of assembler alignment after the return.
 *
 * Verify all three linked sections and the three TOC entries together.
 *     python tools/verify_bodies.py --disc-only unit_5CDC70.cpp
 * Move the size symbol or the registration call as negative controls.
 */

typedef unsigned long long Address;

extern "C" {
    extern char g_106D1A80[];
    extern char job_1019DB00[];
    extern char job_1019DB00_size[];
    void sub_7E4380(Address, Address, int);
    void sub_7E7838(Address, char *, unsigned int, int);
    void sub_7E7268(Address);
}

struct JobRegistration_5CDC70 {
    JobRegistration_5CDC70()
    {
        const Address base = (unsigned int)g_106D1A80;
        sub_7E4380(base, base + 0x80, 0x100);
        sub_7E7838(base + 0x180, job_1019DB00,
                   (unsigned int)job_1019DB00_size, 0);
    }

    ~JobRegistration_5CDC70()
    {
        const Address base = (unsigned int)g_106D1A80;
        sub_7E7268(base + 0x180);
    }
};

JobRegistration_5CDC70 registration_5CDC70;
