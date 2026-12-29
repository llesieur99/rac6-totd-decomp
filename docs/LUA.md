# Lua on the PPU

The disc identifies its scripting engine as Lua 5.0.2.  The public
release, compiled whole with the compiler of the game and the flags of
the table below, gives the disc's code: 25 of its files are in
[`src/text`](../src/text) under their own names, from
[`lapi.c`](../src/text/lapi.c) to [`lzio.c`](../src/text/lzio.c), with
Lua's headers in [`src/text/lua`](../src/text/lua).

## Sources and scope

The sources are those of
[Lua 5.0.2](https://www.lua.org/ftp/lua-5.0.2.tar.gz), archive SHA-256
`a6c85d85f912e1c321723084389d63dee7660b81b8292452b190ea7190dd73bc`,
under its [copyright and licence](LUA-LICENSE.txt), which `lua.h` states
too.  The names of the functions, the types and the fields are Lua's.

The files hold 400 functions.  All but two give the disc's bytes, and
395 are claimed, 180,460 bytes, with the data of their files: the
descriptors, the TOC entries, the tables, the constants and the strings
([GATES.md](GATES.md#a-whole-file-and-its-data)).

| Not claimed | Why |
|---|---|
| `match` in `lstrlib.c`, `0x680450` | two additions have their operands in the other order |
| `luaG_symbexec` in `ldebug.c`, `0x670198` | some comparisons and additions have their operands in the other order |
| `lua_settop`, `luaL_addlstring`, `luaD_call` | the bytes are the disc's; [`config/package-to-disc.tsv`](../config/package-to-disc.tsv) pairs them with functions of the package, where these sources are not verified |

## What the game's copy changes

The differences are the ones the disc shows; nothing else is changed but
the lines that include the C library's headers.

| File | On the disc |
|---|---|
| `lua.h` | a number is a `float`, read with `%f` |
| `lmem.c` | a block comes from the studio's allocator, which is given the file, the line and the function of the call: lines 88 and 80 of the studio's `lmem.c`, whose path is in the executable |
| `lbaselib.c` | the search path is not read from the environment |
| `liolib.c` | the system library has no `clock`, `execute`, `getenv`, `remove`, `rename` and `tmpname` |
| `lmathlib.c` | the functions are the single-precision ones and pi is a `float`; `math.random` still rounds with the double `floor` |

The C library is the console's, whose headers are not in the repository.
[`src/text/lua/libc`](../src/text/lua/libc) declares what Lua uses of it,
from the C standard and from the disc's code: the character classes are
flags in a table of halfwords, the error number is reached through a
call, a time is 64 bits wide, a saved context 544 bytes, and one routine
serves the sine and the cosine, another the two logarithms.  The gate
compiles with `-fno-builtin`; these headers give back to the compiler the
names it knows, as the disc's inlined copies and comparisons ask.

The number of declarations the headers hold moves the order of the
operands of a few comparisons and additions, in functions the headers say
nothing else about.  That is what keeps the two functions above apart: a
longer list of the standard's functions gives `luaG_symbexec` its bytes
and takes them from others.

## The flags of its files

Of the 399 functions with an address of their own in the comparison, the
number that have the disc's code with each set of flags, all with
`-falign-functions=4 -fno-strict-aliasing`:

| Flags | Same code |
|---|---:|
| `-O3 -frename-registers` | 397 |
| `-O2 -finline-functions -frename-registers` | 392 |
| `-O2 -frename-registers` | 219 |
| `-O3` | 19 |
| `-O3 -frename-registers`, with strict aliasing | 238 |

So Lua is at `-O3`, where the functions the project has matched elsewhere
are at `-O2` ([COMPILER.md](COMPILER.md#the-level-of-luas-files)).
`lparser.c` takes one parameter more, `--param large-function-insns`:
with the default, 2,700, the compiler leaves `forstat` out of
`statement`, and at 3,300 `whilestat`, where the disc has both inlined.
Every value measured from 3,400 to 20,000 gives the disc's code; the
header has 4,000.  No other function of the file depends on it.

The files also lie on the disc as the linker took them from one archive.
The descriptors of `lapi.c` start at `0x87DB10`, and those of the files
from `lauxlib.c` to `lzio.c` follow, in alphabetical order, each file's
run whole; `lcode.c` and `llex.c`, at `0x87FAE8`, and `ldblib.c` and
`liolib.c`, at `0x886F40`, were taken later.  The TOC entries follow the
same order.

## Protected execution

[`ldo.c`](../src/text/ldo.c) holds the protected call and the throw.
The parser and the protected call invoke `luaD_rawrunprotected` directly
in their own file. A declaration for an external call would leave a linker patch
point there. The nonlocal control transfers do cross TOC boundaries.

| Disc entry | Evidence |
|---|---|
| `luaD_rawrunprotected`, `0x671CA8` | Saves the previous link and calls `0x826A10` through `0x59E630`. Only the zero return invokes the callback. Both paths restore the link. |
| `luaD_throw`, `0x671D38` | Writes the error at handler offset 548 and calls `0x826B34` through `0x59DE10`. The other path calls the panic hook and exits. |
| `luaD_protectedparser`, `0x671DA8` | Saves the stack position, invokes the parser through the descriptor at `0x87E038` and frees its buffer before handling the status. |
| `luaD_pcall`, `0x671F10` | Saves the frame offset and hook state, closes pending values on error and restores the stack and frame limits. |

The handler's saved context starts four bytes after the link and
occupies 544 bytes. Its status is volatile across the nonlocal return.
Removing `returns_twice` from the context-saving declaration changes
the isolated routine from 144 to 160 bytes. Removing `noreturn` from
the context-restoring declaration changes the isolated throw from 108
to 124 bytes. Use isolated sections for these controls because placing
the longer bodies together would overlap the following function.

The [string runner](../src/text/sub_6670C8.cpp) reads the status method
before loading the chunk named `execute`. It checks the load result and
only then attempts the protected call. The reader returns the text once.
The loader, reader and protected-call preparation are checked separately.
The comparisons establish code and data placement. They do not establish
how a host recompiler unwinds its own stack.

## Leads and verification

The [Qwark's Awakening error-handling notes](https://github.com/undecuple/qwarks-awakening/blob/7c2ad813e493e1dca8b9886ee325df969e186550/port/rc/tods/tods_lua_ljmp.inc)
identify the protected call, the throw and the string loader. The
[override list](https://github.com/undecuple/qwarks-awakening/blob/7c2ad813e493e1dca8b9886ee325df969e186550/port/rc/tods/ppu_overrides.txt)
gives the host entry points. These addresses are leads for the US disc.
The matching sources implement PPU behaviour without the PC hooks.

```sh
python tools/verify_bodies.py --disc-only lapi.c ldo.c lvm.c sub_6670C8.cpp
python tools/verify_bodies.py lapi.c lcode.c ldebug.c lstrlib.c
```

Ten functions, in the four files of the second command, match in the
package too: the gate links them there alone, without their file's data.

The gate refuses the changed copies: `-O2` in the header of 22 of the 25
files, whose functions then differ - `lfunc.c`, `lmathlib.c` and `ltm.c`
give the same bytes at both levels -, two entries of a table exchanged or
one that names another function, a letter of a string, a digit of pi, a
constant of a table, the line and the file given to the allocator, the
version string, the mask of a character class, the address of a section
of data, of a TOC run, of a callee or of a function left unclaimed, and a
section of data the header does not place.

Two bodies near Lua's, the [string runner](../src/text/sub_6670C8.cpp) and
[`0x667290`](../src/text/sub_667290.c), keep the
[declarations](../src/text/lua_vm.h) that model only the fields they use.
