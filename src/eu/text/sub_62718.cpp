/*
 * Target   : EU (BCES00052)
 * Symbol   : `_ZN12class_627180D1Ev`
 * Address  : 0x00062718 (disc)
 * Extent   : 0x00062718 .. 0x00062724 (12 bytes, 3 instructions)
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

class class_627180_base : public class_841820 {
public:
    virtual ~class_627180_base() {}
};

class class_627180 : public class_627180_base {
public:
    virtual ~class_627180();
};

class_627180::~class_627180()
{
}
