/*
 * Target   : EU (BCES00052)
 * Symbol   : `_ZN12class_626E00D0Ev`
 * Address  : 0x000626E0 (disc)
 * Extent   : 0x000626E0 .. 0x00062714 (52 bytes, 13 instructions)
 * Callee   : `_ZdlPv`, at 0x00013D20 (disc)
 * Global   : `_ZTV12class_841820`, at 0x00841820 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slot     : 0x0088A678 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 *            -fno-rtti -fno-exceptions -ffunction-sections
 */
class class_841820 {
public:
    virtual ~class_841820() {}
};

class class_626E00_base : public class_841820 {
public:
    virtual ~class_626E00_base() {}
};

class class_626E00 : public class_626E00_base {
public:
    virtual ~class_626E00();
};

class_626E00::~class_626E00()
{
}
