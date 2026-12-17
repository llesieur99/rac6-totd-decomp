/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Static registration of an embedded SPU job. The two callers pass
 * priority 0xffff and select destruction (0) or construction (1).
 * The constructor sets up storage and registers the image. The
 * destructor releases the same handle. The names and the original
 * types are hypotheses. Offsets are in bytes.
 *
 * Parked on the disc. This candidate models registration with a
 * static C++ object whose constructor also sets up the storage.
 * GCC loads the capacity before the priority branch. At 0x5CB8F0
 * (+88) the disc branches first, then reads the base through the TOC
 * and loads the capacity. Only the words at +88, +92 and +96 differ.
 * The branch reaches the same destination. Both callers match but
 * the complete file stays unclaimed.
 *
 * Reopen with evidence for a construction order or dependency that
 * keeps the capacity load in the block after the priority test.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-exceptions -ffunction-sections
 * TOC      : 0x008AFE5C (disc)
 * Slots    : 0x008A85BC, 0x008A85F8, 0x008A85FC (disc)
 * Global   : `g_106D1580`, at 0x106D1580 (disc)
 * Global   : `job_1019C280`, at 0x1019C280 (disc)
 * Global   : `job_1019C280_size`, at 0x00001850 (disc)
 * Callee   : `sub_7E4380`, at 0x007E4380 (disc)
 * Callee   : `sub_7E7838`, at 0x007E7838 (disc)
 * Callee   : `sub_7E7268`, at 0x007E7268 (disc)
 * Symbol   : `_Z41__static_initialization_and_destruction_0ii`
 * Address  : 0x005CB898
 * Extent   : 0x005CB898 .. 0x005CB950 (184 bytes)
 * Symbol   : `_GLOBAL__D_registration_5CB898`
 * Address  : 0x005CB950
 * Extent   : 0x005CB950 .. 0x005CB960 (16 bytes)
 * Symbol   : `_GLOBAL__I_registration_5CB898`
 * Address  : 0x005CB960
 * Extent   : 0x005CB960 .. 0x005CB970 (16 bytes)
 *
 * The image header places the SPU entry within the stored bytes.
 * A linker symbol models the third argument, a size of 6224 bytes.
 * Its value is passed as a count and never dereferenced. The first
 * section includes four bytes of assembler alignment after the return.
 *
 * Verify all three linked sections and the three TOC entries together.
 *     python tools/verify_bodies.py --disc-only --src nonmatching/text \
 *         unit_5CB898.cpp
 * Move the size symbol or the registration call as negative controls.
 */

typedef unsigned long long Address;

extern "C" {
    extern char g_106D1580[];
    extern char job_1019C280[];
    extern char job_1019C280_size[];
    void sub_7E4380(Address, Address, int);
    void sub_7E7838(Address, char *, unsigned int, int);
    void sub_7E7268(Address);
}

struct JobRegistration_5CB898 {
    JobRegistration_5CB898()
    {
        const Address base = (unsigned int)g_106D1580;
        sub_7E4380(base + 0xf8, base + 0x180, 0x80);
        sub_7E7838(base + 0xf0, job_1019C280,
                   (unsigned int)job_1019C280_size, 0);
    }

    ~JobRegistration_5CB898()
    {
        const Address base = (unsigned int)g_106D1580;
        sub_7E7268(base + 0xf0);
    }
};

JobRegistration_5CB898 registration_5CB898;
