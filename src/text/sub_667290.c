/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Read the execute input once. The byte after the pointer records
 * whether the text has been returned. Later reads give a null pointer
 * and zero length.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Address  : 0x00667290
 * Extent   : 0x00667290 .. 0x00667320 (144 bytes)
 * Package  : not claimed
 * Callee   : `sub_81E9B8`, at 0x0081E9B8 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing
 *
 * The extent includes four bytes of section alignment after the body.
 *
 * Verify the complete linked body at each claimed placement.
 *     python tools/verify_bodies.py --disc-only sub_667290.c
 *
 * The names are aliases. Types and layout are inferred from the code.
 * See docs/LUA.md for the Lua 5.0.2 reference, licence and controls.
 */

#include "lua_vm.h"

extern unsigned int sub_81E9B8(const char *);

const char *sub_667290(struct State *unused, struct Input *input,
                       unsigned int *size)
{
    if (input->read) {
        *size = 0;
        return 0;
    }
    *size = sub_81E9B8(input->text);
    input->read = 1;
    return input->text;
}
