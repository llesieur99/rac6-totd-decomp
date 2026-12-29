/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Return the address and size of the parameter block of a raw SPU
 * image. Reject the dead marker and the missing offset before writing
 * either output. The offset is relative to the end of the descriptor.
 * The return terminates the 100-byte leaf before the alignment word.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_5AAEA0`
 * Address  : 0x005AAEA0
 * Extent   : 0x005AAEA0 .. 0x005AAF04 (100 bytes, 25 instructions)
 * TOC      : 0x008AFE5C (disc)
 * Slot     : 0x008A8050 (disc)
 * Global   : `g_106766E8`, at 0x106766E8 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-exceptions
 *            -ffunction-sections
 *
 * Compare the linked body and its TOC entry at their disc addresses.
 *     python tools/verify_bodies.py --disc-only sub_5AAEA0.cpp
 *
 * The names are aliases. The layout in raw_spu.h models the measured
 * accesses and stride. Unused ranges and original types remain unknown.
 * The flags describe this source. Removing each optional flag changes
 * the result, as do moving the TOC slot and changing the table stride.
 *
 * The file is C++, as the game's own files are where this function lies:
 * classes and their destructors are found all around it, and the source
 * names the executable keeps end in `.cpp`.  The code does not show it:
 * the same statements in C give the same bytes (docs/COMPILER.md, the
 * language of the game's files).
 *
 * `extern "C"` keeps the aliases as the symbols the gate places; the
 * authors' names, and their parameters' types, are not known.
 * `-fno-exceptions` keeps the file from naming the exception runtime, and
 * `-ffunction-sections` places the function; neither is measured on the
 * code.
 */

#include "raw_spu.h"

extern "C" int sub_5AAEA0(int index, unsigned int *address, unsigned int *size)
{
    struct RawImage *image = g_106766E8.instances[index].image;
    if (image->marker != 0xDEADDEADu && image->params != ~0u) {
        *address = (unsigned int)((unsigned long long)(unsigned int)image
                                + (image->params + sizeof(*image)));
        *size = image->bytes;
        return 1;
    }
    return 0;
}
