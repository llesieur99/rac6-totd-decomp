# Lua on the PPU

The disc identifies its scripting engine as Lua 5.0.2. The sources in
[`src/text`](../src/text) use address aliases. Their type and function
names describe the evidence in the executable, including any differences
from the public Lua release.

## Sources and scope

The [Qwark's Awakening error-handling notes](https://github.com/undecuple/qwarks-awakening/blob/7c2ad813e493e1dca8b9886ee325df969e186550/port/rc/tods/tods_lua_ljmp.inc)
identify the protected call, the throw and the string loader. The
[override list](https://github.com/undecuple/qwarks-awakening/blob/7c2ad813e493e1dca8b9886ee325df969e186550/port/rc/tods/ppu_overrides.txt)
gives the host entry points. These addresses are leads for the US disc.
The matching sources implement PPU behaviour without the PC hooks.

The Lua API, library and execution routines adapt the algorithms in
[Lua 5.0.2](https://www.lua.org/ftp/lua-5.0.2.tar.gz), notably
`src/lapi.c`, `src/ldo.c`, `src/lib/lauxlib.c` and `src/lib/lbaselib.c`.
See the [Lua copyright and licence](LUA-LICENSE.txt).
The archive SHA-256 is
`a6c85d85f912e1c321723084389d63dee7660b81b8292452b190ea7190dd73bc`.
The shared [PPU declarations](../src/text/lua_vm.h) model only the
observed fields. The layout is specific to this executable. A value
has a four-byte tag and a four-byte payload, including a single-precision
number. The state holds the stack cursor at offset 8, the current error
handler at 80 and the error-function offset at 84.

## Protected execution

The [execution unit](../src/text/unit_671CA8.c) links four functions.
The parser and protected call invoke `0x671CA8` directly in their own
file. A declaration for an external call would leave a linker patch
point there. The nonlocal control transfers do cross TOC boundaries.

| Disc entry | Evidence |
|---|---|
| `0x671CA8` | Saves the previous link and calls `0x826A10` through `0x59E630`. Only the zero return invokes the callback. Both paths restore the link. |
| `0x671D38` | Writes the error at handler offset 548 and calls `0x826B34` through `0x59DE10`. The other path calls the panic hook and exits. |
| `0x671DA8` | Saves the stack position, invokes the parser through the descriptor at `0x87E038` and frees its buffer before handling the status. |
| `0x671F10` | Saves the frame offset and hook state, closes pending values on error and restores the stack and frame limits. |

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

## Lifting and verification

Use a fresh work directory with `RAC6_DISC_ELF` and `RAC6_CELL` set as
in [GATES.md](GATES.md). The list from `tools/todo.py` normally omits
accepted bodies. For a replay, supply a private tab-separated list with
columns `address`, `size` and `class` containing `0x671CA8`, `144` and
`ready`. The address argument selects that entry explicitly.

```sh
python tools/lift_bodies.py lift --branches --returns-twice 826A10 \
    --address 671CA8 --work work/protected --todo work/replay.tsv
python tools/verify_bodies.py --disc-only unit_671CA8.c sub_6670C8.cpp
python tools/verify_bodies.py sub_668750.c sub_6687A0.c
```

Only supply a known returns-twice target. The recogniser checks the
linked handler, the parameter saves, the callback arguments, the branch
sense and both returns. A recognised stub retains its direct destination
in the link. The generated candidate still needs the body gate.

For stack operations the lifter distinguishes two loads of the same
field by their instruction addresses. A store through the cursor can
alias the state. Saving the old cursor for the final increment loses a
reload. The number and light-userdata pushes at `0x668750` and
`0x6687A0` also match at `0x691254` and `0x691528` in the package.
Each complete body is unique there and has a procedure descriptor.
Replacing the reload with the saved cursor fails in both editions.

Negative controls change individual arguments, tag values, conditions,
callees, descriptors and TOC entries. String placements move by eight
bytes to respect linker alignment. Changing the literal itself checks
the stored bytes independently. Each file also fails without register
renaming. The files using `-fno-strict-aliasing` fail without that option.

[Setting the stack top](../nonmatching/text/sub_668698.c) is still
uncredited. The disc body matches, but the paired package body has a
different length and instruction sequence.
