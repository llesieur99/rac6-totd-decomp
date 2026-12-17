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
 * Slots    : 0x008A8FE8, 0x008A8FEC, 0x008A8FF0 (disc)
 * Global   : `g_1071A880`, at 0x1071A880 (disc)
 * Global   : `job_10198D00`, at 0x10198D00 (disc)
 * Global   : `job_10198D00_size`, at 0x00001C30 (disc)
 * Callee   : `sub_7E4380`, at 0x007E4380 (disc)
 * Callee   : `sub_7E7838`, at 0x007E7838 (disc)
 * Callee   : `sub_7E7268`, at 0x007E7268 (disc)
 * Callee   : `sub_7E6A68`, at 0x007E6A68 (disc)
 * Symbol   : `_Z41__static_initialization_and_destruction_0ii`
 * Address  : 0x006076B8
 * Extent   : 0x006076B8 .. 0x00607788 (208 bytes)
 * Symbol   : `_GLOBAL__D_registration_6076B8`
 * Address  : 0x00607788
 * Extent   : 0x00607788 .. 0x00607798 (16 bytes)
 * Symbol   : `_GLOBAL__I_registration_6076B8`
 * Address  : 0x00607798
 * Extent   : 0x00607798 .. 0x006077A8 (16 bytes)
 *
 * The image header places the SPU entry within the stored bytes.
 * A linker symbol models the third argument, a size of 7216 bytes.
 * Its value is passed as a count and never dereferenced.
 * The first section includes four bytes of alignment after the return.
 *
 * Verify the three linked sections together with their TOC entries.
 *     python tools/verify_bodies.py --disc-only unit_6076B8.cpp
 * Move the size symbol or the registration call as negative controls.
 */

typedef unsigned long long Address;

extern "C" {
    extern char g_1071A880[];
    extern char job_10198D00[];
    extern char job_10198D00_size[];
    void sub_7E6A68(Address, Address, int, int);
    void sub_7E4380(Address, Address, int);
    void sub_7E7838(Address, char *, unsigned int, int);
    void sub_7E7268(Address);
}

struct JobRegistration_6076B8 {
    JobRegistration_6076B8()
    {
        const Address base = (unsigned int)g_1071A880;
        sub_7E6A68(base + 0x160, base + 0x200, 0x80, 0);
        sub_7E4380(base + 0x280, base + 0x300, 0x180);
        sub_7E7838(base + 0x480, job_10198D00,
                   (unsigned int)job_10198D00_size, 0);
    }

    ~JobRegistration_6076B8()
    {
        const Address base = (unsigned int)g_1071A880;
        sub_7E7268(base + 0x480);
    }
};

JobRegistration_6076B8 registration_6076B8;
