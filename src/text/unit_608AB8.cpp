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
 * Slots    : 0x008A9018, 0x008A901C, 0x008A9020 (disc)
 * Global   : `g_1071AE00`, at 0x1071AE00 (disc)
 * Global   : `job_10174580`, at 0x10174580 (disc)
 * Global   : `job_10174580_size`, at 0x00000B90 (disc)
 * Callee   : `sub_7E4380`, at 0x007E4380 (disc)
 * Callee   : `sub_7E7838`, at 0x007E7838 (disc)
 * Callee   : `sub_7E7268`, at 0x007E7268 (disc)
 * Callee   : `sub_7E6A68`, at 0x007E6A68 (disc)
 * Symbol   : `_Z41__static_initialization_and_destruction_0ii`
 * Address  : 0x00608AB8
 * Extent   : 0x00608AB8 .. 0x00608B88 (208 bytes)
 * Symbol   : `_GLOBAL__D_registration_608AB8`
 * Address  : 0x00608B88
 * Extent   : 0x00608B88 .. 0x00608B98 (16 bytes)
 * Symbol   : `_GLOBAL__I_registration_608AB8`
 * Address  : 0x00608B98
 * Extent   : 0x00608B98 .. 0x00608BA8 (16 bytes)
 *
 * The image header places the SPU entry within the stored bytes.
 * A linker symbol models the third argument, a size of 2960 bytes.
 * Its value is passed as a count and never dereferenced.
 * The first section includes four bytes of alignment after the return.
 *
 * Verify the three linked sections together with their TOC entries.
 *     python tools/verify_bodies.py --disc-only unit_608AB8.cpp
 * Move the size symbol or the registration call as negative controls.
 */

typedef unsigned long long Address;

extern "C" {
    extern char g_1071AE00[];
    extern char job_10174580[];
    extern char job_10174580_size[];
    void sub_7E6A68(Address, Address, int, int);
    void sub_7E4380(Address, Address, int);
    void sub_7E7838(Address, char *, unsigned int, int);
    void sub_7E7268(Address);
}

struct JobRegistration_608AB8 {
    JobRegistration_608AB8()
    {
        const Address base = (unsigned int)g_1071AE00;
        sub_7E6A68(base, base + 0x80, 0x80, 0);
        sub_7E4380(base + 0x100, base + 0x180, 0x80);
        sub_7E7838(base + 0x200, job_10174580,
                   (unsigned int)job_10174580_size, 0);
    }

    ~JobRegistration_608AB8()
    {
        const Address base = (unsigned int)g_1071AE00;
        sub_7E7268(base + 0x200);
    }
};

JobRegistration_608AB8 registration_608AB8;
