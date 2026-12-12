/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * The classes more than one file of src/text needs.  Each is named after
 * the address of its vtable on the disc, and declares what the files'
 * code shows of it: an inline destructor when the derived destructors
 * store its vtable pointer, one that is not inline when they call it,
 * and its key function - the first virtual function that is not inline -
 * when its vtable and its own destructors come from another file than
 * the derived classes'.  A class whose name ends in `_base` or `_base2`
 * is one only the form of the code shows.  The layouts are unknown beyond
 * the vtable pointer; a prototype is the code's when a file gives the
 * evidence, and `void ()` otherwise.  tools/class_bodies.py adds the
 * classes it needs before the end.
 */

#ifndef CLASSES_H
#define CLASSES_H

/* the second argument of class_8562F0's first method (class_841830.cpp) */
struct source {
    char pad[64];
    int value;
};

/* vtable at 0x008562F0; its key function is its first method */
class class_8562F0 {
public:
    virtual ~class_8562F0() {}
    virtual void method_61B6D0(int, source *);
    virtual void method_61B6E8();
    virtual void method_61B6F0();
    virtual void method_61B6F8();
};

/* vtable at 0x00841820; no virtual function but its destructors */
class class_841820 {
public:
    virtual ~class_841820() {}
};

/* a base of class_84EDF0, whose own store is dropped */
class class_84EDF0_base2 : public class_841820 {
public:
    virtual ~class_84EDF0_base2() {}
};

/* a base of class_84EDF0, whose own store is dropped */
class class_84EDF0_base : public class_84EDF0_base2 {
public:
    virtual ~class_84EDF0_base() {}
};

/* vtable at 0x0084EDF0; its key function is its first own method */
class class_84EDF0 : public class_84EDF0_base {
public:
    virtual ~class_84EDF0() {}
    virtual void method_317640();
};

/* a base of class_841CD0, whose own store is dropped */
class class_841CD0_base : public class_8562F0 {
public:
    virtual ~class_841CD0_base() {}
};

/* vtable at 0x00841CD0; its key function is its first own method */
class class_841CD0 : public class_841CD0_base {
public:
    virtual ~class_841CD0() {}
    virtual void method_61B6D0(int, source *);
};

/* a base of class_841A30, whose own store is dropped */
class class_841A30_base : public class_8562F0 {
public:
    virtual ~class_841A30_base() {}
};

/* vtable at 0x00841A30; its key function is its first own method */
class class_841A30 : public class_841A30_base {
public:
    virtual ~class_841A30() {}
    virtual void method_61B6D0(int, source *);
};

/* a base of class_84ED90, whose own store is dropped */
class class_84ED90_base2 : public class_841820 {
public:
    virtual ~class_84ED90_base2() {}
};

/* a base of class_84ED90, whose own store is dropped */
class class_84ED90_base : public class_84ED90_base2 {
public:
    virtual ~class_84ED90_base() {}
};

/* vtable at 0x0084ED90; its key function is its first own method */
class class_84ED90 : public class_84ED90_base {
public:
    virtual ~class_84ED90() {}
    virtual void method_315748();
};

/* a base of class_8428A0, whose own store is dropped */
class class_8428A0_base2 : public class_841820 {
public:
    virtual ~class_8428A0_base2() {}
};

/* a base of class_8428A0, whose own store is dropped */
class class_8428A0_base : public class_8428A0_base2 {
public:
    virtual ~class_8428A0_base() {}
};

/* vtable at 0x008428A0; its key function is its first own method */
class class_8428A0 : public class_8428A0_base {
public:
    virtual ~class_8428A0() {}
    virtual void method_638F8();
};

/* a base of class_842720, whose own store is dropped */
class class_842720_base : public class_841820 {
public:
    virtual ~class_842720_base() {}
};

/* vtable at 0x00842720; its key function is its first own method */
class class_842720 : public class_842720_base {
public:
    virtual ~class_842720() {}
    virtual void method_61D78();
};

/* a base of class_842F60, whose own store is dropped */
class class_842F60_base2 : public class_841820 {
public:
    virtual ~class_842F60_base2() {}
};

/* a base of class_842F60, whose own store is dropped */
class class_842F60_base : public class_842F60_base2 {
public:
    virtual ~class_842F60_base() {}
};

/* vtable at 0x00842F60; its key function is its first own method */
class class_842F60 : public class_842F60_base {
public:
    virtual ~class_842F60() {}
    virtual void method_678A0();
};

/* a base of class_842BA0, whose own store is dropped */
class class_842BA0_base2 : public class_841820 {
public:
    virtual ~class_842BA0_base2() {}
};

/* a base of class_842BA0, whose own store is dropped */
class class_842BA0_base : public class_842BA0_base2 {
public:
    virtual ~class_842BA0_base() {}
};

/* vtable at 0x00842BA0; its key function is its first own method */
class class_842BA0 : public class_842BA0_base {
public:
    virtual ~class_842BA0() {}
    virtual void method_65DA8();
};

/* a base of class_8429C0, whose own store is dropped */
class class_8429C0_base2 : public class_841820 {
public:
    virtual ~class_8429C0_base2() {}
};

/* a base of class_8429C0, whose own store is dropped */
class class_8429C0_base : public class_8429C0_base2 {
public:
    virtual ~class_8429C0_base() {}
};

/* vtable at 0x008429C0; its key function is its first own method */
class class_8429C0 : public class_8429C0_base {
public:
    virtual ~class_8429C0() {}
    virtual void method_64E20();
};

/* vtable at 0x008421D8; its key function is its first method */
class class_8421D8 {
public:
    virtual ~class_8421D8() {}
    virtual void method_43E50();
};

/* vtable at 0x00856538; its key function is its first method */
class class_856538 {
public:
    virtual ~class_856538() {}
    virtual void method_832780();
};

/* vtable at 0x00856580; its key function is its first method */
class class_856580 {
public:
    virtual ~class_856580() {}
    virtual void method_63C1B0();
};

/* a base of class_843300, whose own store is dropped */
class class_843300_base : public class_856580 {
public:
    virtual ~class_843300_base() {}
};

/* vtable at 0x00843300; its key function is its first own method */
class class_843300 : public class_843300_base {
public:
    virtual ~class_843300() {}
    virtual void method_63C1B0();
};

/* a base of class_843B90, whose own store is dropped */
class class_843B90_base : public class_841820 {
public:
    virtual ~class_843B90_base() {}
};

/* vtable at 0x00843B90; its key function is its first own method */
class class_843B90 : public class_843B90_base {
public:
    virtual ~class_843B90() {}
    virtual void method_6418C8();
};

/* vtable at 0x00856928; its key function is its first method */
class class_856928 {
public:
    virtual ~class_856928() {}
    virtual void method_667488();
};

/* vtable at 0x00856320; its key function is its first method */
class class_856320 {
public:
    virtual ~class_856320() {}
    virtual void method_61BF60();
};

/* a base of class_8441D8, whose own store is dropped */
class class_8441D8_base : public class_841820 {
public:
    virtual ~class_8441D8_base() {}
};

/* vtable at 0x008441D8; its key function is its first own method */
class class_8441D8 : public class_8441D8_base {
public:
    virtual ~class_8441D8() {}
    virtual void method_CB2C0();
};

/* a base of class_844220, whose own store is dropped */
class class_844220_base : public class_841820 {
public:
    virtual ~class_844220_base() {}
};

/* vtable at 0x00844220; its key function is its first own method */
class class_844220 : public class_844220_base {
public:
    virtual ~class_844220() {}
    virtual void method_CB688();
};

/* a base of class_84F320, whose own store is dropped */
class class_84F320_base2 : public class_841820 {
public:
    virtual ~class_84F320_base2() {}
};

/* a base of class_84F320, whose own store is dropped */
class class_84F320_base : public class_84F320_base2 {
public:
    virtual ~class_84F320_base() {}
};

/* vtable at 0x0084F320; its key function is its first own method */
class class_84F320 : public class_84F320_base {
public:
    virtual ~class_84F320() {}
    virtual void method_331078();
};

/* a base of class_84E958, whose own store is dropped */
class class_84E958_base : public class_841820 {
public:
    virtual ~class_84E958_base() {}
};

/* vtable at 0x0084E958; its key function is its first own method */
class class_84E958 : public class_84E958_base {
public:
    virtual ~class_84E958() {}
    virtual void method_309A78();
};

/* a base of class_844AB8, whose own store is dropped */
class class_844AB8_base : public class_8562F0 {
public:
    virtual ~class_844AB8_base() {}
};

/* vtable at 0x00844AB8; its key function is its first own method */
class class_844AB8 : public class_844AB8_base {
public:
    virtual ~class_844AB8() {}
    virtual void method_61B6D0(int, source *);
};

/* a base of class_844B18, whose own store is dropped */
class class_844B18_base : public class_8562F0 {
public:
    virtual ~class_844B18_base() {}
};

/* vtable at 0x00844B18; its key function is its first own method */
class class_844B18 : public class_844B18_base {
public:
    virtual ~class_844B18() {}
    virtual void method_61B6D0(int, source *);
};

/* a base of class_844BA8, whose own store is dropped */
class class_844BA8_base : public class_8562F0 {
public:
    virtual ~class_844BA8_base() {}
};

/* vtable at 0x00844BA8; its key function is its first own method */
class class_844BA8 : public class_844BA8_base {
public:
    virtual ~class_844BA8() {}
    virtual void method_61B6D0(int, source *);
};

/* a base of class_844C78, whose own store is dropped */
class class_844C78_base : public class_8562F0 {
public:
    virtual ~class_844C78_base() {}
};

/* vtable at 0x00844C78; its key function is its first own method */
class class_844C78 : public class_844C78_base {
public:
    virtual ~class_844C78() {}
    virtual void method_61B6D0(int, source *);
};

/* a base of class_844CA8, whose own store is dropped */
class class_844CA8_base : public class_8562F0 {
public:
    virtual ~class_844CA8_base() {}
};

/* vtable at 0x00844CA8; its key function is its first own method */
class class_844CA8 : public class_844CA8_base {
public:
    virtual ~class_844CA8() {}
    virtual void method_61B6D0(int, source *);
};

/* a base of class_844960, whose own store is dropped */
class class_844960_base : public class_8562F0 {
public:
    virtual ~class_844960_base() {}
};

/* vtable at 0x00844960; its key function is its first own method */
class class_844960 : public class_844960_base {
public:
    virtual ~class_844960() {}
    virtual void method_61B6D0(int, source *);
};

/* a base of class_844E30, whose own store is dropped */
class class_844E30_base : public class_8562F0 {
public:
    virtual ~class_844E30_base() {}
};

/* vtable at 0x00844E30; its key function is its first own method */
class class_844E30 : public class_844E30_base {
public:
    virtual ~class_844E30() {}
    virtual void method_61B6D0(int, source *);
};

/* a base of class_8449F8, whose own store is dropped */
class class_8449F8_base : public class_8562F0 {
public:
    virtual ~class_8449F8_base() {}
};

/* vtable at 0x008449F8; its key function is its first own method */
class class_8449F8 : public class_8449F8_base {
public:
    virtual ~class_8449F8() {}
    virtual void method_61B6D0(int, source *);
};

/* a base of class_844C48, whose own store is dropped */
class class_844C48_base : public class_8562F0 {
public:
    virtual ~class_844C48_base() {}
};

/* vtable at 0x00844C48; its key function is its first own method */
class class_844C48 : public class_844C48_base {
public:
    virtual ~class_844C48() {}
    virtual void method_61B6D0(int, source *);
};

/* a base of class_8448E8, whose own store is dropped */
class class_8448E8_base : public class_8562F0 {
public:
    virtual ~class_8448E8_base() {}
};

/* vtable at 0x008448E8; its key function is its first own method */
class class_8448E8 : public class_8448E8_base {
public:
    virtual ~class_8448E8() {}
    virtual void method_61B6D0(int, source *);
};

/* a base of class_844A28, whose own store is dropped */
class class_844A28_base : public class_8562F0 {
public:
    virtual ~class_844A28_base() {}
};

/* vtable at 0x00844A28; its key function is its first own method */
class class_844A28 : public class_844A28_base {
public:
    virtual ~class_844A28() {}
    virtual void method_61B6D0(int, source *);
};

/* a base of class_844998, whose own store is dropped */
class class_844998_base : public class_8562F0 {
public:
    virtual ~class_844998_base() {}
};

/* vtable at 0x00844998; its key function is its first own method */
class class_844998 : public class_844998_base {
public:
    virtual ~class_844998() {}
    virtual void method_61B6D0(int, source *);
};

/* a base of class_844DA0, whose own store is dropped */
class class_844DA0_base : public class_8562F0 {
public:
    virtual ~class_844DA0_base() {}
};

/* vtable at 0x00844DA0; its key function is its first own method */
class class_844DA0 : public class_844DA0_base {
public:
    virtual ~class_844DA0() {}
    virtual void method_61B6D0(int, source *);
};

/* a base of class_846360, whose own store is dropped */
class class_846360_base : public class_8562F0 {
public:
    virtual ~class_846360_base() {}
};

/* vtable at 0x00846360; its key function is its first own method */
class class_846360 : public class_846360_base {
public:
    virtual ~class_846360() {}
    virtual void method_61B6D0(int, source *);
};

/* a base of class_844A88, whose own store is dropped */
class class_844A88_base : public class_8562F0 {
public:
    virtual ~class_844A88_base() {}
};

/* vtable at 0x00844A88; its key function is its first own method */
class class_844A88 : public class_844A88_base {
public:
    virtual ~class_844A88() {}
    virtual void method_61B6D0(int, source *);
};

/* a base of class_844AE8, whose own store is dropped */
class class_844AE8_base : public class_8562F0 {
public:
    virtual ~class_844AE8_base() {}
};

/* vtable at 0x00844AE8; its key function is its first own method */
class class_844AE8 : public class_844AE8_base {
public:
    virtual ~class_844AE8() {}
    virtual void method_61B6D0(int, source *);
};

/* a base of class_844C18, whose own store is dropped */
class class_844C18_base : public class_8562F0 {
public:
    virtual ~class_844C18_base() {}
};

/* vtable at 0x00844C18; its key function is its first own method */
class class_844C18 : public class_844C18_base {
public:
    virtual ~class_844C18() {}
    virtual void method_61B6D0(int, source *);
};

/* a base of class_844E60, whose own store is dropped */
class class_844E60_base : public class_8562F0 {
public:
    virtual ~class_844E60_base() {}
};

/* vtable at 0x00844E60; its key function is its first own method */
class class_844E60 : public class_844E60_base {
public:
    virtual ~class_844E60() {}
    virtual void method_61B6D0(int, source *);
};

/* a base of class_847418, whose own store is dropped */
class class_847418_base : public class_8562F0 {
public:
    virtual ~class_847418_base() {}
};

/* vtable at 0x00847418; its key function is its first own method */
class class_847418 : public class_847418_base {
public:
    virtual ~class_847418() {}
    virtual void method_61B6D0(int, source *);
};

/* a base of class_843FA8, whose own store is dropped */
class class_843FA8_base : public class_841820 {
public:
    virtual ~class_843FA8_base() {}
};

/* vtable at 0x00843FA8; its key function is its first own method */
class class_843FA8 : public class_843FA8_base {
public:
    virtual ~class_843FA8() {}
    virtual void method_BFE70();
};

/* a base of class_851FF8, whose own store is dropped */
class class_851FF8_base : public class_841820 {
public:
    virtual ~class_851FF8_base() {}
};

/* vtable at 0x00851FF8; its key function is its first own method */
class class_851FF8 : public class_851FF8_base {
public:
    virtual ~class_851FF8() {}
    virtual void method_3C2E20();
};

/* a base of class_853D58, whose own store is dropped */
class class_853D58_base2 : public class_841820 {
public:
    virtual ~class_853D58_base2() {}
};

/* a base of class_853D58, whose own store is dropped */
class class_853D58_base : public class_853D58_base2 {
public:
    virtual ~class_853D58_base() {}
};

/* vtable at 0x00853D58; its key function is its first own method */
class class_853D58 : public class_853D58_base {
public:
    virtual ~class_853D58() {}
    virtual void method_43DB50();
};

/* vtable at 0x008567D8; its key function is its first method */
class class_8567D8 {
public:
    virtual ~class_8567D8() {}
    virtual void method_658F00();
};

/* vtable at 0x00855078; its key function is its first method */
class class_855078 {
public:
    virtual ~class_855078() {}
    virtual void method_466D58();
};

/* a base of class_84A480, whose own store is dropped */
class class_84A480_base : public class_8562F0 {
public:
    virtual ~class_84A480_base() {}
};

/* vtable at 0x0084A480; its key function is its first own method */
class class_84A480 : public class_84A480_base {
public:
    virtual ~class_84A480() {}
    virtual void method_61B6D0(int, source *);
};

/* a base of class_84BF48, whose own store is dropped */
class class_84BF48_base : public class_8562F0 {
public:
    virtual ~class_84BF48_base() {}
};

/* vtable at 0x0084BF48; its key function is its first own method */
class class_84BF48 : public class_84BF48_base {
public:
    virtual ~class_84BF48() {}
    virtual void method_61B6D0(int, source *);
};

/* a base of class_84B850, whose own store is dropped */
class class_84B850_base : public class_8562F0 {
public:
    virtual ~class_84B850_base() {}
};

/* vtable at 0x0084B850; its key function is its first own method */
class class_84B850 : public class_84B850_base {
public:
    virtual ~class_84B850() {}
    virtual void method_61B6D0(int, source *);
};

/* a base of class_84BA30, whose own store is dropped */
class class_84BA30_base : public class_8562F0 {
public:
    virtual ~class_84BA30_base() {}
};

/* vtable at 0x0084BA30; its key function is its first own method */
class class_84BA30 : public class_84BA30_base {
public:
    virtual ~class_84BA30() {}
    virtual void method_61B6D0(int, source *);
};

/* a base of class_84BB78, whose own store is dropped */
class class_84BB78_base : public class_8562F0 {
public:
    virtual ~class_84BB78_base() {}
};

/* vtable at 0x0084BB78; its key function is its first own method */
class class_84BB78 : public class_84BB78_base {
public:
    virtual ~class_84BB78() {}
    virtual void method_61B6D0(int, source *);
};

/* a base of class_84BED8, whose own store is dropped */
class class_84BED8_base : public class_8562F0 {
public:
    virtual ~class_84BED8_base() {}
};

/* vtable at 0x0084BED8; its key function is its first own method */
class class_84BED8 : public class_84BED8_base {
public:
    virtual ~class_84BED8() {}
    virtual void method_61B6D0(int, source *);
};

/* a base of class_84A320, whose own store is dropped */
class class_84A320_base2 : public class_841820 {
public:
    virtual ~class_84A320_base2() {}
};

/* a base of class_84A320, whose own store is dropped */
class class_84A320_base : public class_84A320_base2 {
public:
    virtual ~class_84A320_base() {}
};

/* vtable at 0x0084A320; its key function is its first own method */
class class_84A320 : public class_84A320_base {
public:
    virtual ~class_84A320() {}
    virtual void method_1E0E10();
};

/* vtable at 0x008567F0; its key function is its first method */
class class_8567F0 {
public:
    virtual ~class_8567F0() {}
    virtual void method_65C868();
};

/* a base of class_84CFA0, whose own store is dropped */
class class_84CFA0_base : public class_841820 {
public:
    virtual ~class_84CFA0_base() {}
};

/* vtable at 0x0084CFA0; its key function is its first own method */
class class_84CFA0 : public class_84CFA0_base {
public:
    virtual ~class_84CFA0() {}
    virtual void method_2DD710();
};

/* a base of class_84D860, whose own store is dropped */
class class_84D860_base : public class_841820 {
public:
    virtual ~class_84D860_base() {}
};

/* vtable at 0x0084D860; its key function is its first own method */
class class_84D860 : public class_84D860_base {
public:
    virtual ~class_84D860() {}
    virtual void method_2E9CD8();
};

/* a base of class_853DE8, whose own store is dropped */
class class_853DE8_base2 : public class_841820 {
public:
    virtual ~class_853DE8_base2() {}
};

/* a base of class_853DE8, whose own store is dropped */
class class_853DE8_base : public class_853DE8_base2 {
public:
    virtual ~class_853DE8_base() {}
};

/* vtable at 0x00853DE8; its key function is its first own method */
class class_853DE8 : public class_853DE8_base {
public:
    virtual ~class_853DE8() {}
    virtual void method_43EA98();
};

/* vtable at 0x00856948; its key function is its first method */
class class_856948 {
public:
    virtual ~class_856948() {}
    virtual void method_68F4D8();
};

/* a base of class_84DF90, whose own store is dropped */
class class_84DF90_base : public class_841820 {
public:
    virtual ~class_84DF90_base() {}
};

/* vtable at 0x0084DF90; its key function is its first own method */
class class_84DF90 : public class_84DF90_base {
public:
    virtual ~class_84DF90() {}
    virtual void method_2FBAB8();
};

/* a base of class_84E268, whose own store is dropped */
class class_84E268_base : public class_841820 {
public:
    virtual ~class_84E268_base() {}
};

/* vtable at 0x0084E268; its key function is its first own method */
class class_84E268 : public class_84E268_base {
public:
    virtual ~class_84E268() {}
    virtual void method_300218();
};

/* a base of class_84E7A8, whose own store is dropped */
class class_84E7A8_base2 : public class_841820 {
public:
    virtual ~class_84E7A8_base2() {}
};

/* a base of class_84E7A8, whose own store is dropped */
class class_84E7A8_base : public class_84E7A8_base2 {
public:
    virtual ~class_84E7A8_base() {}
};

/* vtable at 0x0084E7A8; its key function is its first own method */
class class_84E7A8 : public class_84E7A8_base {
public:
    virtual ~class_84E7A8() {}
    virtual void method_307A38();
};

/* a base of class_850308, whose own store is dropped */
class class_850308_base : public class_841820 {
public:
    virtual ~class_850308_base() {}
};

/* vtable at 0x00850308; its key function is its first own method */
class class_850308 : public class_850308_base {
public:
    virtual ~class_850308() {}
    virtual void method_370A80();
};

/* a base of class_850AA8, whose own store is dropped */
class class_850AA8_base : public class_841820 {
public:
    virtual ~class_850AA8_base() {}
};

/* vtable at 0x00850AA8; its key function is its first own method */
class class_850AA8 : public class_850AA8_base {
public:
    virtual ~class_850AA8() {}
    virtual void method_384758();
};

/* a base of class_850D90, whose own store is dropped */
class class_850D90_base2 : public class_841820 {
public:
    virtual ~class_850D90_base2() {}
};

/* a base of class_850D90, whose own store is dropped */
class class_850D90_base : public class_850D90_base2 {
public:
    virtual ~class_850D90_base() {}
};

/* vtable at 0x00850D90; its key function is its first own method */
class class_850D90 : public class_850D90_base {
public:
    virtual ~class_850D90() {}
    virtual void method_385BA0();
};

/* a base of class_8510E0, whose own store is dropped */
class class_8510E0_base : public class_8562F0 {
public:
    virtual ~class_8510E0_base() {}
};

/* vtable at 0x008510E0; its key function is its first own method */
class class_8510E0 : public class_8510E0_base {
public:
    virtual ~class_8510E0() {}
    virtual void method_61B6D0(int, source *);
};

/* vtable at 0x008512C8; its key function is its first method */
class class_8512C8 {
public:
    virtual ~class_8512C8() {}
    virtual void method_390970();
};

/* a base of class_851830, whose own store is dropped */
class class_851830_base : public class_841820 {
public:
    virtual ~class_851830_base() {}
};

/* vtable at 0x00851830; its key function is its first own method */
class class_851830 : public class_851830_base {
public:
    virtual ~class_851830() {}
    virtual void method_3A2788();
};

/* a base of class_8542B8, whose own store is dropped */
class class_8542B8_base : public class_841820 {
public:
    virtual ~class_8542B8_base() {}
};

/* vtable at 0x008542B8; its key function is its first own method */
class class_8542B8 : public class_8542B8_base {
public:
    virtual ~class_8542B8() {}
    virtual void method_444208();
};

/* a base of class_852698, whose own store is dropped */
class class_852698_base : public class_841820 {
public:
    virtual ~class_852698_base() {}
};

/* vtable at 0x00852698; its key function is its first own method */
class class_852698 : public class_852698_base {
public:
    virtual ~class_852698() {}
    virtual void method_3D4530();
};

/* a base of class_851C80, whose own store is dropped */
class class_851C80_base : public class_841820 {
public:
    virtual ~class_851C80_base() {}
};

/* vtable at 0x00851C80; its key function is its first own method */
class class_851C80 : public class_851C80_base {
public:
    virtual ~class_851C80() {}
    virtual void method_3B1C48();
};

/* a base of class_852CB8, whose own store is dropped */
class class_852CB8_base : public class_841820 {
public:
    virtual ~class_852CB8_base() {}
};

/* vtable at 0x00852CB8; its key function is its first own method */
class class_852CB8 : public class_852CB8_base {
public:
    virtual ~class_852CB8() {}
    virtual void method_6901F8();
};

/* a base of class_853150, whose own store is dropped */
class class_853150_base : public class_841820 {
public:
    virtual ~class_853150_base() {}
};

/* vtable at 0x00853150; its key function is its first own method */
class class_853150 : public class_853150_base {
public:
    virtual ~class_853150() {}
    virtual void method_433000();
};

/* a base of class_8532B0, whose own store is dropped */
class class_8532B0_base : public class_841820 {
public:
    virtual ~class_8532B0_base() {}
};

/* vtable at 0x008532B0; its key function is its first own method */
class class_8532B0 : public class_8532B0_base {
public:
    virtual ~class_8532B0() {}
    virtual void method_4343F8();
};

/* a base of class_853448, whose own store is dropped */
class class_853448_base2 : public class_841820 {
public:
    virtual ~class_853448_base2() {}
};

/* a base of class_853448, whose own store is dropped */
class class_853448_base : public class_853448_base2 {
public:
    virtual ~class_853448_base() {}
};

/* vtable at 0x00853448; its key function is its first own method */
class class_853448 : public class_853448_base {
public:
    virtual ~class_853448() {}
    virtual void method_434C80();
};

/* a base of class_853548, whose own store is dropped */
class class_853548_base : public class_841820 {
public:
    virtual ~class_853548_base() {}
};

/* vtable at 0x00853548; its key function is its first own method */
class class_853548 : public class_853548_base {
public:
    virtual ~class_853548() {}
    virtual void method_436638();
};

/* a base of class_853758, whose own store is dropped */
class class_853758_base : public class_841820 {
public:
    virtual ~class_853758_base() {}
};

/* vtable at 0x00853758; its key function is its first own method */
class class_853758 : public class_853758_base {
public:
    virtual ~class_853758() {}
    virtual void method_437710();
};

/* a base of class_8538E0, whose own store is dropped */
class class_8538E0_base2 : public class_841820 {
public:
    virtual ~class_8538E0_base2() {}
};

/* a base of class_8538E0, whose own store is dropped */
class class_8538E0_base : public class_8538E0_base2 {
public:
    virtual ~class_8538E0_base() {}
};

/* vtable at 0x008538E0; its key function is its first own method */
class class_8538E0 : public class_8538E0_base {
public:
    virtual ~class_8538E0() {}
    virtual void method_439680();
};

/* a base of class_8539B0, whose own store is dropped */
class class_8539B0_base : public class_841820 {
public:
    virtual ~class_8539B0_base() {}
};

/* vtable at 0x008539B0; its key function is its first own method */
class class_8539B0 : public class_8539B0_base {
public:
    virtual ~class_8539B0() {}
    virtual void method_439F40();
};

/* a base of class_853A90, whose own store is dropped */
class class_853A90_base : public class_841820 {
public:
    virtual ~class_853A90_base() {}
};

/* vtable at 0x00853A90; its key function is its first own method */
class class_853A90 : public class_853A90_base {
public:
    virtual ~class_853A90() {}
    virtual void method_43AC00();
};

/* a base of class_853BD8, whose own store is dropped */
class class_853BD8_base : public class_841820 {
public:
    virtual ~class_853BD8_base() {}
};

/* vtable at 0x00853BD8; its key function is its first own method */
class class_853BD8 : public class_853BD8_base {
public:
    virtual ~class_853BD8() {}
    virtual void method_43BFE8();
};

/* a base of class_853F28, whose own store is dropped */
class class_853F28_base : public class_841820 {
public:
    virtual ~class_853F28_base() {}
};

/* vtable at 0x00853F28; its key function is its first own method */
class class_853F28 : public class_853F28_base {
public:
    virtual ~class_853F28() {}
    virtual void method_440200();
};

/* a base of class_854140, whose own store is dropped */
class class_854140_base : public class_841820 {
public:
    virtual ~class_854140_base() {}
};

/* vtable at 0x00854140; its key function is its first own method */
class class_854140 : public class_854140_base {
public:
    virtual ~class_854140() {}
    virtual void method_442920();
};

/* a base of class_854090, whose own store is dropped */
class class_854090_base : public class_841820 {
public:
    virtual ~class_854090_base() {}
};

/* vtable at 0x00854090; its key function is its first own method */
class class_854090 : public class_854090_base {
public:
    virtual ~class_854090() {}
    virtual void method_4421D0();
};

/* a base of class_854408, whose own store is dropped */
class class_854408_base2 : public class_841820 {
public:
    virtual ~class_854408_base2() {}
};

/* a base of class_854408, whose own store is dropped */
class class_854408_base : public class_854408_base2 {
public:
    virtual ~class_854408_base() {}
};

/* vtable at 0x00854408; its key function is its first own method */
class class_854408 : public class_854408_base {
public:
    virtual ~class_854408() {}
    virtual void method_446128();
};

/* a base of class_854600, whose own store is dropped */
class class_854600_base : public class_841820 {
public:
    virtual ~class_854600_base() {}
};

/* vtable at 0x00854600; its key function is its first own method */
class class_854600 : public class_854600_base {
public:
    virtual ~class_854600() {}
    virtual void method_449140();
};

/* a base of class_854C38, whose own store is dropped */
class class_854C38_base : public class_841820 {
public:
    virtual ~class_854C38_base() {}
};

/* vtable at 0x00854C38; its key function is its first own method */
class class_854C38 : public class_854C38_base {
public:
    virtual ~class_854C38() {}
    virtual void method_4548B0();
};

/* a base of class_854E08, whose own store is dropped */
class class_854E08_base2 : public class_841820 {
public:
    virtual ~class_854E08_base2() {}
};

/* a base of class_854E08, whose own store is dropped */
class class_854E08_base : public class_854E08_base2 {
public:
    virtual ~class_854E08_base() {}
};

/* vtable at 0x00854E08; its key function is its first own method */
class class_854E08 : public class_854E08_base {
public:
    virtual ~class_854E08() {}
    virtual void method_459A40();
};

/* a base of class_854D38, whose own store is dropped */
class class_854D38_base : public class_841820 {
public:
    virtual ~class_854D38_base() {}
};

/* vtable at 0x00854D38; its key function is its first own method */
class class_854D38 : public class_854D38_base {
public:
    virtual ~class_854D38() {}
    virtual void method_456F80();
};

/* a base of class_855130, whose own store is dropped */
class class_855130_base : public class_841820 {
public:
    virtual ~class_855130_base() {}
};

/* vtable at 0x00855130; its key function is its first own method */
class class_855130 : public class_855130_base {
public:
    virtual ~class_855130() {}
    virtual void method_46AF58();
};

/* vtable at 0x00856188; its key function is its first method */
class class_856188 {
public:
    virtual ~class_856188() {}
    virtual void method_5F5778();
};

/* vtable at 0x00856498; its key function is its first method */
class class_856498 {
public:
    virtual ~class_856498() {}
    virtual void method_62B868();
};

/* vtable at 0x00856510; its key function is its first method */
class class_856510 {
public:
    virtual ~class_856510() {}
    virtual void method_636E28();
};

/* a base of class_84B200, with a key function, whose own store is dropped */
class class_84B200_base2 : public class_8562F0 {
public:
    virtual ~class_84B200_base2() {}
    virtual void method_61B6D0(int, source *);
};

/* a base of class_84B200, with a key function, whose own store is dropped */
class class_84B200_base : public class_84B200_base2 {
public:
    virtual ~class_84B200_base() {}
    virtual void method_61B6D0(int, source *);
};

/* vtable at 0x0084B200; its key function is its first own method */
class class_84B200 : public class_84B200_base {
public:
    virtual ~class_84B200() {}
    virtual void method_61B6D0(int, source *);
};

/* a base of class_84AFF0, with a key function, whose own store is dropped */
class class_84AFF0_base2 : public class_8562F0 {
public:
    virtual ~class_84AFF0_base2() {}
    virtual void method_61B6D0(int, source *);
};

/* a base of class_84AFF0, with a key function, whose own store is dropped */
class class_84AFF0_base : public class_84AFF0_base2 {
public:
    virtual ~class_84AFF0_base() {}
    virtual void method_61B6D0(int, source *);
};

/* vtable at 0x0084AFF0; its key function is its first own method */
class class_84AFF0 : public class_84AFF0_base {
public:
    virtual ~class_84AFF0() {}
    virtual void method_61B6D0(int, source *);
};

/* a base of class_84A6C8, with a key function, whose own store is dropped */
class class_84A6C8_base2 : public class_8562F0 {
public:
    virtual ~class_84A6C8_base2() {}
    virtual void method_61B6D0(int, source *);
};

/* a base of class_84A6C8, with a key function, whose own store is dropped */
class class_84A6C8_base : public class_84A6C8_base2 {
public:
    virtual ~class_84A6C8_base() {}
    virtual void method_61B6D0(int, source *);
};

/* vtable at 0x0084A6C8; its key function is its first own method */
class class_84A6C8 : public class_84A6C8_base {
public:
    virtual ~class_84A6C8() {}
    virtual void method_61B6D0(int, source *);
};

/* a base of class_84A8A8, with a key function, whose own store is dropped */
class class_84A8A8_base2 : public class_8562F0 {
public:
    virtual ~class_84A8A8_base2() {}
    virtual void method_61B6D0(int, source *);
};

/* a base of class_84A8A8, with a key function, whose own store is dropped */
class class_84A8A8_base : public class_84A8A8_base2 {
public:
    virtual ~class_84A8A8_base() {}
    virtual void method_61B6D0(int, source *);
};

/* vtable at 0x0084A8A8; its key function is its first own method */
class class_84A8A8 : public class_84A8A8_base {
public:
    virtual ~class_84A8A8() {}
    virtual void method_61B6D0(int, source *);
};

/* a base of class_84B110, with a key function, whose own store is dropped */
class class_84B110_base2 : public class_8562F0 {
public:
    virtual ~class_84B110_base2() {}
    virtual void method_61B6D0(int, source *);
};

/* a base of class_84B110, with a key function, whose own store is dropped */
class class_84B110_base : public class_84B110_base2 {
public:
    virtual ~class_84B110_base() {}
    virtual void method_61B6D0(int, source *);
};

/* vtable at 0x0084B110; its key function is its first own method */
class class_84B110 : public class_84B110_base {
public:
    virtual ~class_84B110() {}
    virtual void method_61B6D0(int, source *);
};

/* a base of class_84B2C0, with a key function, whose own store is dropped */
class class_84B2C0_base2 : public class_8562F0 {
public:
    virtual ~class_84B2C0_base2() {}
    virtual void method_61B6D0(int, source *);
};

/* a base of class_84B2C0, with a key function, whose own store is dropped */
class class_84B2C0_base : public class_84B2C0_base2 {
public:
    virtual ~class_84B2C0_base() {}
    virtual void method_61B6D0(int, source *);
};

/* vtable at 0x0084B2C0; its key function is its first own method */
class class_84B2C0 : public class_84B2C0_base {
public:
    virtual ~class_84B2C0() {}
    virtual void method_61B6D0(int, source *);
};

/* a base of class_84B590, with a key function, whose own store is dropped */
class class_84B590_base2 : public class_8562F0 {
public:
    virtual ~class_84B590_base2() {}
    virtual void method_61B6D0(int, source *);
};

/* a base of class_84B590, with a key function, whose own store is dropped */
class class_84B590_base : public class_84B590_base2 {
public:
    virtual ~class_84B590_base() {}
    virtual void method_61B6D0(int, source *);
};

/* vtable at 0x0084B590; its key function is its first own method */
class class_84B590 : public class_84B590_base {
public:
    virtual ~class_84B590() {}
    virtual void method_61B6D0(int, source *);
};

/* vtable at 0x008568F0; its key function is its first method */
class class_8568F0 {
public:
    virtual ~class_8568F0() {}
    virtual void method_667218();
};

/* a base of class_84D3B0, whose own store is dropped */
class class_84D3B0_base : public class_841820 {
public:
    virtual ~class_84D3B0_base() {}
};

/* vtable at 0x0084D3B0; its key function is its first own method */
class class_84D3B0 : public class_84D3B0_base {
public:
    virtual ~class_84D3B0() {}
    virtual void method_2E3B40();
};

/* vtable at 0x00851550; its key function is its first method */
class class_851550 {
public:
    virtual ~class_851550() {}
    virtual void method_832780();
};

/* vtable at 0x008569E0; its key function is its first method */
class class_8569E0 {
public:
    virtual ~class_8569E0() {}
    virtual void method_690798();
};

/* vtable at 0x008527A8; its key function is its first method */
class class_8527A8 {
public:
    virtual ~class_8527A8() {}
    virtual void method_429614();
};

/* a base of class_849928, whose own store is dropped */
class class_849928_base2 : public class_841820 {
public:
    virtual ~class_849928_base2() {}
};

/* a base of class_849928, whose own store is dropped */
class class_849928_base : public class_849928_base2 {
public:
    virtual ~class_849928_base() {}
};

/* vtable at 0x00849928; its key function is its first own method */
class class_849928 : public class_849928_base {
public:
    virtual ~class_849928() {}
    virtual void method_46AF58();
};

/* a base of class_849C80, whose own store is dropped */
class class_849C80_base2 : public class_841820 {
public:
    virtual ~class_849C80_base2() {}
};

/* a base of class_849C80, whose own store is dropped */
class class_849C80_base : public class_849C80_base2 {
public:
    virtual ~class_849C80_base() {}
};

/* vtable at 0x00849C80; its key function is its first own method */
class class_849C80 : public class_849C80_base {
public:
    virtual ~class_849C80() {}
    virtual void method_309A78();
};

/* a base of class_850658, whose own store is dropped */
class class_850658_base : public class_841820 {
public:
    virtual ~class_850658_base() {}
};

/* vtable at 0x00850658; its key function is its first own method */
class class_850658 : public class_850658_base {
public:
    virtual ~class_850658() {}
    virtual void method_375EF8();
};

/* a base of class_851358, whose own store is dropped */
class class_851358_base : public class_8512C8 {
public:
    virtual ~class_851358_base() {}
};

/* vtable at 0x00851358; no method of its own */
class class_851358 : public class_851358_base {
public:
    virtual ~class_851358() {}
};

/* a base of class_852758, whose own store is dropped */
class class_852758_base : public class_841820 {
public:
    virtual ~class_852758_base() {}
};

/* vtable at 0x00852758; no method of its own */
class class_852758 : public class_852758_base {
public:
    virtual ~class_852758() {}
};

/* a base of class_852788, whose own store is dropped */
class class_852788_base : public class_841820 {
public:
    virtual ~class_852788_base() {}
};

/* vtable at 0x00852788; no method of its own */
class class_852788 : public class_852788_base {
public:
    virtual ~class_852788() {}
};

#endif
