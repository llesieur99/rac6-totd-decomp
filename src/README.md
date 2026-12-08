# src

The accepted authored C/C++ definitions, one per function.

A function reaches this directory after the body gate and the placement
gate pass, and it carries the proof of its own claim: the target, the
address, the extent, the compiler, the flags, the exact commands that
reproduce the comparison, and what is still a hypothesis.

| File | Function | Disc (the target) | Package | Bytes | Result |
|---|---|---|---|---|---|
| [`text/module_init.c`](text/module_init.c) | the engine's initialisation | `0x10210` | `0x10210` | 44 | **byte-exact on both** |
| [`text/float_to_short_6f0250.c`](text/float_to_short_6f0250.c) | a floating point conversion | `0x6CB290` | `0x6F0250` | 80 | **byte-exact on both** |
| [`text/sub_7049B4.c`](text/sub_7049B4.c) | a wrapper | `0x6D9344` | `0x7049B4` | 36 | **byte-exact on both** |
| [`text/sub_7049D8.c`](text/sub_7049D8.c) | a wrapper | `0x6D9368` | `0x7049D8` | 36 | **byte-exact on both** |
| [`text/sub_7049FC.c`](text/sub_7049FC.c) | a wrapper | `0x6D938C` | `0x7049FC` | 44 | **byte-exact on both** |
| [`text/sub_709AB8.c`](text/sub_709AB8.c) | a wrapper | `0x6DE448` | `0x709AB8` | 36 | **byte-exact on both** |
| [`text/sub_70BAD4.c`](text/sub_70BAD4.c) | a wrapper | `0x6E0464` | `0x70BAD4` | 36 | **byte-exact on both** |
| [`text/sub_70BAF8.c`](text/sub_70BAF8.c) | a wrapper | `0x6E0488` | `0x70BAF8` | 36 | **byte-exact on both** |
| [`text/sub_70BB1C.c`](text/sub_70BB1C.c) | a wrapper | `0x6E04AC` | `0x70BB1C` | 36 | **byte-exact on both** |
| [`text/sub_70BF74.c`](text/sub_70BF74.c) | a wrapper | `0x6E0904` | `0x70BF74` | 36 | **byte-exact on both** |
| [`text/sub_735B40.c`](text/sub_735B40.c) | a wrapper | `0x70A4D0` | `0x735B40` | 36 | **byte-exact on both** |
| [`text/sub_735BC0.c`](text/sub_735BC0.c) | a wrapper | `0x70A550` | `0x735BC0` | 36 | **byte-exact on both** |
| [`text/sub_770698.c`](text/sub_770698.c) | a wrapper | `0x74525C` | `0x770698` | 36 | **byte-exact on both** |
| [`text/sub_7706BC.c`](text/sub_7706BC.c) | a wrapper | `0x745280` | `0x7706BC` | 36 | **byte-exact on both** |
| [`text/sub_7706E0.c`](text/sub_7706E0.c) | a wrapper | `0x7452A4` | `0x7706E0` | 36 | **byte-exact on both** |
| [`text/sub_770704.c`](text/sub_770704.c) | a wrapper | `0x7452C8` | `0x770704` | 36 | **byte-exact on both** |
| [`text/sub_7734D8.c`](text/sub_7734D8.c) | a wrapper | `0x74809C` | `0x7734D8` | 36 | **byte-exact on both** |
| [`text/sub_7734FC.c`](text/sub_7734FC.c) | a wrapper | `0x7480C0` | `0x7734FC` | 36 | **byte-exact on both** |
| [`text/sub_773520.c`](text/sub_773520.c) | a wrapper | `0x7480E4` | `0x773520` | 36 | **byte-exact on both** |
| [`text/sub_773544.c`](text/sub_773544.c) | a wrapper | `0x748108` | `0x773544` | 36 | **byte-exact on both** |
| [`text/sub_787570.c`](text/sub_787570.c) | a wrapper | `0x75C134` | `0x787570` | 36 | **byte-exact on both** |
| [`text/sub_787594.c`](text/sub_787594.c) | a wrapper | `0x75C158` | `0x787594` | 36 | **byte-exact on both** |
| [`text/sub_7875B8.c`](text/sub_7875B8.c) | a wrapper | `0x75C17C` | `0x7875B8` | 36 | **byte-exact on both** |
| [`text/sub_7875DC.c`](text/sub_7875DC.c) | a wrapper | `0x75C1A0` | `0x7875DC` | 36 | **byte-exact on both** |
| [`text/sub_787600.c`](text/sub_787600.c) | a wrapper | `0x75C1C4` | `0x787600` | 36 | **byte-exact on both** |
| [`text/sub_787624.c`](text/sub_787624.c) | a wrapper | `0x75C1E8` | `0x787624` | 36 | **byte-exact on both** |
| [`text/sub_787648.c`](text/sub_787648.c) | a wrapper | `0x75C20C` | `0x787648` | 36 | **byte-exact on both** |
| [`text/sub_79F654.c`](text/sub_79F654.c) | a wrapper | `0x774218` | `0x79F654` | 36 | **byte-exact on both** |
| [`text/sub_79F678.c`](text/sub_79F678.c) | a wrapper | `0x77423C` | `0x79F678` | 36 | **byte-exact on both** |
| [`text/sub_79F69C.c`](text/sub_79F69C.c) | a wrapper | `0x774260` | `0x79F69C` | 36 | **byte-exact on both** |
| [`text/sub_79F6C0.c`](text/sub_79F6C0.c) | a wrapper | `0x774284` | `0x79F6C0` | 36 | **byte-exact on both** |
| [`text/sub_7C581C.c`](text/sub_7C581C.c) | a wrapper | `0x79A3E0` | `0x7C581C` | 36 | **byte-exact on both** |
| [`text/sub_7D1A7C.c`](text/sub_7D1A7C.c) | a wrapper | `0x7A6640` | `0x7D1A7C` | 36 | **byte-exact on both** |
| [`text/sub_813788.c`](text/sub_813788.c) | a wrapper | `0x7E8350` | `0x813788` | 40 | **byte-exact on both** |
| [`text/sub_24B88.c`](text/sub_24B88.c) | returns a constant | `0x24B88` | `0x25FD0` | 8 | **byte-exact on both** |
| [`text/sub_F6498.c`](text/sub_F6498.c) | an accessor: a 32-bit field | `0xF6498` | `0xFF3C0` | 8 | **byte-exact on both** |
| [`text/sub_16F368.c`](text/sub_16F368.c) | a setter: a 32-bit field | `0x16F368` | `0x17D918` | 8 | **byte-exact on both** |
| [`text/sub_17CE88.c`](text/sub_17CE88.c) | returns a constant | `0x17CE88` | `0x18C16C` | 8 | **byte-exact on both** |
| [`text/sub_18AB40.c`](text/sub_18AB40.c) | returns a constant | `0x18AB40` | `0x19AA90` | 8 | **byte-exact on both** |
| [`text/sub_18DB88.c`](text/sub_18DB88.c) | returns a constant | `0x18DB88` | `0x19DF00` | 8 | **byte-exact on both** |
| [`text/sub_1A24E0.c`](text/sub_1A24E0.c) | a setter: a 32-bit field | `0x1A24E0` | `0x1B4750` | 8 | **byte-exact on both** |
| [`text/sub_1ADD78.c`](text/sub_1ADD78.c) | returns a constant | `0x1ADD78` | `0x1C1118` | 8 | **byte-exact on both** |
| [`text/sub_1BEBE8.c`](text/sub_1BEBE8.c) | returns a constant | `0x1BEBE8` | `0x1D32A4` | 8 | **byte-exact on both** |
| [`text/sub_1E2138.c`](text/sub_1E2138.c) | an accessor: a float field | `0x1E2138` | `0x1F7F70` | 8 | **byte-exact on both** |
| [`text/sub_1EF360.c`](text/sub_1EF360.c) | a setter: a float field | `0x1EF360` | `0x2059BC` | 8 | **byte-exact on both** |
| [`text/sub_261538.c`](text/sub_261538.c) | a setter: a float field | `0x261538` | `0x27BC14` | 8 | **byte-exact on both** |
| [`text/sub_263DD8.c`](text/sub_263DD8.c) | an accessor: a float field | `0x263DD8` | `0x27E470` | 8 | **byte-exact on both** |
| [`text/sub_466D38.c`](text/sub_466D38.c) | a setter: a 32-bit field | `0x466D38` | `0x49B7DC` | 8 | **byte-exact on both** |
| [`text/sub_46A640.c`](text/sub_46A640.c) | a setter: a float field | `0x46A640` | `0x49F368` | 8 | **byte-exact on both** |
| [`text/sub_48F4A0.c`](text/sub_48F4A0.c) | an accessor: a float field | `0x48F4A0` | `0x4C8948` | 8 | **byte-exact on both** |
| [`text/sub_48F4B8.c`](text/sub_48F4B8.c) | an accessor: a 32-bit field | `0x48F4B8` | `0x4C8960` | 8 | **byte-exact on both** |
| [`text/sub_48F4E8.c`](text/sub_48F4E8.c) | a setter: a float field | `0x48F4E8` | `0x4C89E8` | 8 | **byte-exact on both** |
| [`text/sub_48F510.c`](text/sub_48F510.c) | a setter: a 32-bit field | `0x48F510` | `0x4C8A14` | 8 | **byte-exact on both** |
| [`text/sub_48F628.c`](text/sub_48F628.c) | an accessor: a float field | `0x48F628` | `0x4C8C8C` | 8 | **byte-exact on both** |
| [`text/sub_48F630.c`](text/sub_48F630.c) | a setter: a float field | `0x48F630` | `0x4C8CF4` | 8 | **byte-exact on both** |
| [`text/sub_491E50.c`](text/sub_491E50.c) | an accessor: a float field | `0x491E50` | `0x4CAF9C` | 8 | **byte-exact on both** |
| [`text/sub_491E58.c`](text/sub_491E58.c) | a setter: a float field | `0x491E58` | `0x4CAFA4` | 8 | **byte-exact on both** |
| [`text/sub_491EA0.c`](text/sub_491EA0.c) | an accessor: a 32-bit field | `0x491EA0` | `0x4CAFE4` | 8 | **byte-exact on both** |
| [`text/sub_494ED8.c`](text/sub_494ED8.c) | an accessor: a 32-bit field | `0x494ED8` | `0x4CDC88` | 8 | **byte-exact on both** |
| [`text/sub_5BB2D0.c`](text/sub_5BB2D0.c) | a setter: a float field | `0x5BB2D0` | `0x5E3EB4` | 8 | **byte-exact on both** |
| [`text/sub_5BB2E0.c`](text/sub_5BB2E0.c) | an accessor: a float field | `0x5BB2E0` | `0x5E3EC4` | 8 | **byte-exact on both** |
| [`text/sub_602C90.c`](text/sub_602C90.c) | an accessor: a 32-bit field | `0x602C90` | `0x629664` | 8 | **byte-exact on both** |
| [`text/sub_605010.c`](text/sub_605010.c) | a setter: a 32-bit field | `0x605010` | `0x62B5B8` | 8 | **byte-exact on both** |
| [`text/sub_6050F8.c`](text/sub_6050F8.c) | an accessor: a 32-bit field | `0x6050F8` | `0x62B89C` | 8 | **byte-exact on both** |
| [`text/sub_6068F0.c`](text/sub_6068F0.c) | a setter: a 32-bit field | `0x6068F0` | `0x62CE44` | 8 | **byte-exact on both** |
| [`text/sub_613358.c`](text/sub_613358.c) | returns a constant | `0x613358` | `0x6394DC` | 8 | **byte-exact on both** |
| [`text/sub_626F40.c`](text/sub_626F40.c) | a setter: a 32-bit field | `0x626F40` | `0x64F0E4` | 8 | **byte-exact on both** |
| [`text/sub_661F18.c`](text/sub_661F18.c) | a setter: a float field | `0x661F18` | `0x68AA70` | 8 | **byte-exact on both** |
| [`text/sub_662C80.c`](text/sub_662C80.c) | an accessor: a float field | `0x662C80` | `0x68B90C` | 8 | **byte-exact on both** |
| [`text/sub_662C90.c`](text/sub_662C90.c) | an accessor: a float field | `0x662C90` | `0x68B91C` | 8 | **byte-exact on both** |
| [`text/sub_6700C8.c`](text/sub_6700C8.c) | an accessor: a 32-bit field | `0x6700C8` | `0x69873C` | 8 | **byte-exact on both** |
| [`text/sub_69BA20.c`](text/sub_69BA20.c) | a setter: a 32-bit field | `0x69BA20` | `0x6C2F6C` | 8 | **byte-exact on both** |
| [`text/sub_6D933C.c`](text/sub_6D933C.c) | returns a constant | `0x6D933C` | `0x7049AC` | 8 | **byte-exact on both** |
| [`text/sub_70FC20.c`](text/sub_70FC20.c) | an accessor: a signed 32-bit field | `0x70FC20` | `0x73B290` | 12 | **byte-exact on both** |
| [`text/sub_71480C.c`](text/sub_71480C.c) | a setter: a constant byte | `0x71480C` | `0x73FE7C` | 12 | **byte-exact on both** |
| [`text/sub_720A70.c`](text/sub_720A70.c) | an accessor, through a pointer | `0x720A70` | `0x74C0E0` | 12 | **byte-exact on both** |
| [`text/sub_732920.c`](text/sub_732920.c) | an accessor: a member's address | `0x732920` | `0x75DD5C` | 12 | **byte-exact on both** |
| [`text/sub_73292C.c`](text/sub_73292C.c) | an accessor: a signed 32-bit field | `0x73292C` | `0x75DD68` | 12 | **byte-exact on both** |
| [`text/sub_732938.c`](text/sub_732938.c) | an accessor: a member's address | `0x732938` | `0x75DD74` | 12 | **byte-exact on both** |
| [`text/sub_732944.c`](text/sub_732944.c) | an accessor: a signed 32-bit field | `0x732944` | `0x75DD80` | 12 | **byte-exact on both** |
| [`text/sub_7340EC.c`](text/sub_7340EC.c) | an accessor: a signed 32-bit field | `0x7340EC` | `0x75F528` | 12 | **byte-exact on both** |
| [`text/sub_734AAC.c`](text/sub_734AAC.c) | an accessor, through a pointer | `0x734AAC` | `0x75FEE8` | 12 | **byte-exact on both** |
| [`text/sub_734AD0.c`](text/sub_734AD0.c) | an accessor: a signed 32-bit field | `0x734AD0` | `0x75FF0C` | 12 | **byte-exact on both** |
| [`text/sub_742FD8.c`](text/sub_742FD8.c) | an accessor: a member's address | `0x742FD8` | `0x76E414` | 12 | **byte-exact on both** |
| [`text/sub_745328.c`](text/sub_745328.c) | an accessor: a signed 32-bit field | `0x745328` | `0x770764` | 12 | **byte-exact on both** |
| [`text/sub_74582C.c`](text/sub_74582C.c) | an accessor, through a pointer | `0x74582C` | `0x770C68` | 12 | **byte-exact on both** |
| [`text/sub_747CB4.c`](text/sub_747CB4.c) | a setter: a constant, 32 bits | `0x747CB4` | `0x7730F0` | 12 | **byte-exact on both** |
| [`text/sub_75875C.c`](text/sub_75875C.c) | a setter: a constant, 32 bits | `0x75875C` | `0x783B98` | 12 | **byte-exact on both** |
| [`text/sub_758768.c`](text/sub_758768.c) | a setter: a constant, 32 bits | `0x758768` | `0x783BA4` | 12 | **byte-exact on both** |
| [`text/sub_761C34.c`](text/sub_761C34.c) | an accessor: a member's address | `0x761C34` | `0x78D070` | 12 | **byte-exact on both** |
| [`text/sub_769C74.c`](text/sub_769C74.c) | an accessor: a member's address | `0x769C74` | `0x7950B0` | 12 | **byte-exact on both** |
| [`text/sub_76F17C.c`](text/sub_76F17C.c) | an accessor: a member's address | `0x76F17C` | `0x79A5B8` | 12 | **byte-exact on both** |
| [`text/sub_76F538.c`](text/sub_76F538.c) | an accessor: a 32-bit field | `0x76F538` | `0x79A974` | 8 | **byte-exact on both** |
| [`text/sub_773FCC.c`](text/sub_773FCC.c) | an accessor: a member's address | `0x773FCC` | `0x79F408` | 12 | **byte-exact on both** |
| [`text/sub_773FD8.c`](text/sub_773FD8.c) | an accessor: a member's address | `0x773FD8` | `0x79F414` | 12 | **byte-exact on both** |
| [`text/sub_775BFC.c`](text/sub_775BFC.c) | an accessor: a member's address | `0x775BFC` | `0x7A1038` | 12 | **byte-exact on both** |
| [`text/sub_7ABDF0.c`](text/sub_7ABDF0.c) | an accessor, through a pointer | `0x7ABDF0` | `0x7D722C` | 12 | **byte-exact on both** |
| [`text/sub_7CE4B8.c`](text/sub_7CE4B8.c) | an accessor: a member's address | `0x7CE4B8` | `0x7F98F4` | 12 | **byte-exact on both** |
| [`text/sub_7D6AF0.c`](text/sub_7D6AF0.c) | an accessor, through a pointer | `0x7D6AF0` | `0x801F2C` | 12 | **byte-exact on both** |
| [`text/sub_7D6AFC.c`](text/sub_7D6AFC.c) | an accessor, through a pointer | `0x7D6AFC` | `0x801F38` | 12 | **byte-exact on both** |

**One hundred byte-exact bodies, on both builds.**  Since 2026-12-08 the
target is the disc's build (`BCUS98127` v02.00); every body was matched
first on the package's build (`NPUA80965` v01.00) and is now matched at
its address in each of the two, with the same source and the same flags
(see [docs/TARGET.md](../docs/TARGET.md)).  The aliases keep the package
address they were coined on; [`config/package-to-disc.tsv`](../config/package-to-disc.tsv)
gives every alias its disc address.

**The fourth wave** (2026-12-08) is the first one run on the disc, and
it took the **leaf** functions: no frame, no call, so no link step - an
accessor that returns a field, a setter that stores one, a function that
returns a constant.  Ten shapes were written as ten source forms, read
from the instruction words themselves, and **every** leaf of those shapes
whose extent the module descriptor bounds on both sides - 423 of them -
came out byte for byte on the disc, at `-O2` and at `-O1` alike.  Sixty-six
were promoted, chosen across the ten shapes and the address range, all of
them carried by the package too and matched there with the same source.
Their aliases take the disc address.

What the leaves teach is the types: the code shows them, and a wrong one
fails.  A field returned as it is loaded is unsigned (`lwz`); a signed one
carries the `extsw` the compiler writes for an `int` (`lwz`, `extsw`); a
float is `lfs`, not `lfd`; the address of a member is a 32-bit pointer
(`addi`, `clrldi`).  The gate was checked against those cases: the same
source with the offset moved, the constant changed, `int` for `unsigned
int`, `double` for `float` or a 64-bit integer for the pointer fails.
What the leaves do not show is the level of their file.

The nine wrappers of the first wave
came from one recipe: the compiler of the right family, the optimisation
level of the file, the link rule and `-falign-functions=4`.  The second
wave added **twenty-three** more, and measured the two rules the first
wave had only guessed at:

* the size of the frame is the number of the callee's arguments - `0x70`
  for up to eight, `0x80` for nine, whose last argument is floating
  point;
* the order of the epilogue is the level of the file - the stack pointer
  first at `-O2`, the link register first at `-O1`.

The prototypes are inferences, and they say so: the number of arguments
is read from the frame of the caller, and the types from the body of the
routine that is called - the registers it reads are the arguments it
uses.

When a file lands here it holds:

* one function, and nothing else;
* the behaviour of the retail function, including its bugs;
* the types and the names the evidence supports, with the alias marked as
  an alias;
* no assembly, no inline assembly, no fixed-register bindings, no raw
  instruction words.

The layout follows the executable's own structure: the area a function
belongs to becomes a directory, and the file is named after the function.
