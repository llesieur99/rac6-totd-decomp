# The compiler

A matching decompilation is only possible with the compiler that produced
the retail bytes. This document records which one that is, how the answer
was obtained, and what can be done with it.

## The answer

The retail executable identifies its compiler itself, once per linked
object, in the `.comment` section:

| Stamps | Compiler |
|---|---|
| 24 | `GCC: (GNU) 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1826 $)` |
| 8 | `GCC: (GNU) 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1830 $)` |

So the game was built with **Sony's PPC GCC 4.1.1**, from the **SDK 1.9.0
generation** of the PlayStation 3 SDK, with RTTI on. One range of the
code, about a megabyte, says otherwise: it was compiled with the older
**GCC 4.0.2** - see [the second compiler](#the-second-compiler). The retail build
mixes **two revisions of that compiler**: 24 objects were compiled with
revision `1826` and 8 with revision `1830` - the studio's build server was
updated in the middle of the project, and the two sets of objects were
linked together.

The stamp is read with the published tool, so the answer is reproducible:

```sh
python tools/compiler_stamp.py work/eboot/EBOOT.elf --libraries
```

### Where the stamp comes from

The stamp is not the game's doing: the *compiler* writes it. Sony's
toolchain sources carry it in `gcc/gcc/version.c`:

```c
#define VERSUFFIX " (CELL 4.1.2.7, RTTI, $Rev: 1835 $)"
```

and the older generation carries it in the version string itself:

```c
const char version_string[] = "4.0.2 (CELL 4.1.28, $Rev: 1757 $)";
```

So every object a toolchain compiles carries its own stamp, and the stamps
found in an executable are a list of the toolchains that produced it. The
wording of the suffix changed with the SDK: the first generations say
`CELL <gcc version>`, the later ones say `SDK<version>`.

### The published sources, and which revision they carry

The toolchain sources of every SDK generation are published in the
[`sagemono/ps3gcc`](https://github.com/sagemono/ps3gcc) repository, one
branch per generation. Reading the `VERSUFFIX` of each branch's
`gcc/gcc/version.c` gives the whole family in one table:

| Branch | The suffix it carries | GCC |
|---|---|---|
| `toolchain-src-1.8.0` | `4.0.2 (CELL 4.1.28, $Rev: 1757 $)` | 4.0.2 |
| `toolchain-src-1.9.0-GCC402` | `4.0.2 (CELL 4.1.28, $Rev: 1849 $)` | 4.0.2 |
| **`toolchain-src-1.9.0-GCC411`** | **`(CELL 4.1.2.7, RTTI, $Rev: 1835 $)`** | **4.1.1** |
| `toolchain-src-2.2.0-GCC411` | `(SDK220, $Rev: 2372 $)` | 4.1.1 |
| `toolchain-src-2.4.0-GCC411` | `(SDK240, $Rev: 2499 $)` | 4.1.1 |
| `toolchain-src-2.5.0-GCC411` | `(SDK250, $Rev: 2824 $)` | 4.1.1 |
| `toolchain-src-2.7.0-GCC411` | `(SDK270, $Rev: 3019 $)` | 4.1.1 |
| `toolchain-src-2.8.0-GCC411` | `(SDK280, $Rev: 3316 $)` | 4.1.1 |
| `toolchain-src-2.8.0-GCC411-Jul29` | `(SDK280, $Rev: 3322 $)` | 4.1.1 |
| `toolchain-src-3.0.0-GCC411` | `(SDK300, $Rev: 3333 $)` | 4.1.1 |
| `toolchain-src-3.1.0-GCC411` | `(SDK310, $Rev: 3364 $)` | 4.1.1 |
| `toolchain-src-3.3.0-GCC411` | `(SDK330, $Rev: 3381 $)` | 4.1.1 |
| `toolchain-src-3.4.0-GCC411` | `(SDK340, $Rev: 3394 $)` | 4.1.1 |
| `toolchain-src-3.5.0-GCC411` | `(SDK350, $Rev: 3420 $)` | 4.1.1 |
| `toolchain-src-3.6.0-GCC411` | `(SDK360, $Rev: 3455 $)` | 4.1.1 |
| `toolchain-src-3.7.0-GCC411` | `(SDK370, $Rev: 3509 $)` | 4.1.1 |
| `toolchain-src-4.2.0-GCC411` | `(SDK420, $Rev: 3547 $)` | 4.1.1 |

**The target's suffix is the one of the 1.9.0-GCC411 branch** - the only
branch of the family that says `CELL 4.1.2.7, RTTI`. The branch carries
revision `1835`; the retail build used `1826` and `1830`, which are
**earlier revisions of the same line**.

That is the whole distance between the game and a compiler that can be
built from published sources: **five revisions**, in one family whose
later members changed the wording and then the SDK numbering.

### The two revisions of the retail build

The two stamps are not two different compilers: they are two revisions of
the same one, and the *objects* are counted, not the games. 24 objects
carry `1826` and 8 carry `1830`. A project like this one links dozens of
object files - the studio's own translation units, the SDK's libraries,
the third-party libraries - and the studio rebuilt some of them after a
patch was applied to its toolchain.

The practical consequence: **the game is not one build**. A function that
belongs to one of the 8 objects at `1830` may not be reproducible with a
compiler at `1826`, and the other way round. The linker's grouping tells
which is which - see [ABI.md](ABI.md) and `tools/ppu_modules.py`.

## What else the executable says

The same strings name the libraries the game was linked against:

| Library | Identification |
|---|---|
| the C++ library | Dinkumware (the SDK's `libstdc++`, "Copyright (c) 1992-2003 by P.J. Plauger") |
| the script engine | `Lua 5.0.2` |
| compression | `zlib 1.2.3` |

The Lua version is worth recording: the sibling project, on *A Crack in
Time*, finds `Lua 5.1.2 (Insomniac)` - the studio's own fork, one minor
version later. The script engine was upgraded between the two games, which
is one more reason the two executables are not the same program.

## The route to the bytes

### The byte-exact route

Byte-exact matching needs Sony's PPC GCC 4.1.1 of the 1.9.0 generation,
plus the SDK's libraries, its linker script and its C++ headers.

* The toolchain sources of that generation are **published**
  (`sagemono/ps3gcc`, branch `toolchain-src-1.9.0-GCC411`), and they are
  the sources of a *tool*, not of the game: the toolchain is a build
  tool, like Sony's SN ProDG in the sibling PlayStation 2 projects. The
  contributor brings the sources, builds them locally, and publishes only
  the written result.
* The SDK's own C++ library is a *separate prebuilt archive* that is not
  part of the toolchain sources, so C++ compiles to an object file but
  does not link yet. That does not affect the matching, which compares
  object code.
* The build needs a host compiler old enough to build GCC 4.1.1, and a
  container is the easy way to get one. The contributor's workspace uses
  Debian jessie.
* Whatever the toolchain, the *evidence* stays the same: the bytes are
  compared, and the gate is the complete-program hash.

The first experiment with this route is the `body gate` on one of the
functions read so far: compile the source with the SDK's compiler, link
it at the measured address, and compare every byte
([tools/compare_body.py](../tools/compare_body.py) does the comparison).

### The open route

The PPU is an open target, and there are open toolchains for it:

| Project | What it gives |
|---|---|
| [ps3dev/ps3toolchain](https://github.com/ps3dev/ps3toolchain) | GCC 9.5.0 or 13.2.0 with the PPU patches, plus binutils and newlib; it builds from source in Linux (WSL or Docker) |
| [ps3dev/ps3libraries](https://github.com/ps3dev/ps3libraries) | open implementations of the console's runtime libraries |
| [rpcs3/PS3DK](https://github.com/rpcs3/PS3DK) | a modern open SDK: newer GCC, binutils and newlib, C++20 on the PPU |

These are legal, and they build here (the machine has WSL 2 with Ubuntu and
Docker). But they are **not** the compiler that produced the retail bytes:
GCC 9 or 13 lays out the code differently from GCC 4.1.1, so:

* the **body gate** cannot be closed with them - the bytes will differ;
* a **semantic** reconstruction of the game in C++ can be built, which is
  what the native port needs, and which the recompilation projects
  ([ps3recomp](https://github.com/sp00nznet/ps3recomp) and the others listed
  in [REFERENCES.md](REFERENCES.md)) already show is possible;
* the two routes are not exclusive: the sources written for the open route
  are the same sources the byte-exact route would have to match, and the
  project's rules (authored form, no assembly, original behaviour) are the
  same in both.

## What the project does with this

1. The compiler identity is published, with the tool that reads it, so
   that the fact is reproducible and not hearsay.
2. The **revision** is published too, and the distance to the published
   sources is measured: five revisions of one family.
3. The sources are written to be *authentic* - the form the compiler would
   have produced - so that the byte-exact route stays open, and so that the
   open route produces readable code.
4. The gates stay as they are. With the open route, no byte-exact claim is
   made, and the project's counts remain what the gates accept: nothing.

## Building the toolchain here

```sh
python tools/compiler/build.py
python tools/verify_bodies.py --cell work/compiler/cell --docker rac6-ppu-toolchain
```

The recipe is in the repository, in [`tools/compiler/`](../tools/compiler/README.md),
and nothing it builds is committed.  It fetches one commit of the
published sources, `7af61e97` of `sagemono/ps3gcc` on the branch
`toolchain-src-1.9.0-GCC411`, checks the SHA-256 of the six files that
decide the code, and builds in a Debian jessie container whose packages
come from the Debian snapshot archive: binutils, then the compiler with
`all-gcc` (the target's library support needs the SDK's C library
headers, which the toolchain sources do not carry), installed by hand in
the layout the driver expects.  The SDK's own script, `build-ppu-lv2.sh`,
is a `csh` script that wants a period-appropriate host; the recipe is the
one the sibling project uses for the other generations.

The recipe was checked the only way that counts: a compiler built from
it, in a fresh directory, passes the body gate on every body accepted
that day - 457/457 on the disc and 291/291 in the package.

The result is a compiler that reports itself as:

```
ppu-lv2-gcc (GCC) 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $)
```

which is the very family the retail executable carries, **five revisions
later than the objects it was built with**.

### The first result

The rebuilt compiler is not a claim: it reproduces the retail bytes of
**thirty-four functions** of the target.

| Function | Address | Bytes | Flags | Result |
|---|---|---|---|---|
| `module_init` | `0x10210` | 44 | `-O1` | **match** |
| `float_to_short` | `0x6F0250` | 80 | `-O2` | **match** |
| `sub_7049B4` | `0x7049B4` | 36 | `-O2 -falign-functions=4` | **match** |
| `sub_7049D8` | `0x7049D8` | 36 | `-O2 -falign-functions=4` | **match** |
| `sub_7049FC` | `0x7049FC` | 36 | `-O2 -falign-functions=4` | **match** |
| `sub_709AB8` | `0x709AB8` | 36 | `-O2 -falign-functions=4` | **match** |
| `sub_70BAD4` | `0x70BAD4` | 36 | `-O2 -falign-functions=4` | **match** |
| `sub_70BAF8` | `0x70BAF8` | 36 | `-O2 -falign-functions=4` | **match** |
| `sub_70BB1C` | `0x70BB1C` | 36 | `-O2 -falign-functions=4` | **match** |
| `sub_70BF74` | `0x70BF74` | 36 | `-O2 -falign-functions=4` | **match** |
| `sub_735B40` | `0x735B40` | 36 | `-O2 -falign-functions=4` | **match** |
| `sub_735BC0` | `0x735BC0` | 36 | `-O2 -falign-functions=4` | **match** |
| `sub_770698` | `0x770698` | 36 | `-O1 -falign-functions=4` | **match** |
| `sub_7706BC` | `0x7706BC` | 36 | `-O1 -falign-functions=4` | **match** |
| `sub_7706E0` | `0x7706E0` | 36 | `-O1 -falign-functions=4` | **match** |
| `sub_770704` | `0x770704` | 36 | `-O1 -falign-functions=4` | **match** |
| `sub_7734D8` | `0x7734D8` | 36 | `-O1 -falign-functions=4` | **match** |
| `sub_7734FC` | `0x7734FC` | 36 | `-O1 -falign-functions=4` | **match** |
| `sub_773520` | `0x773520` | 36 | `-O1 -falign-functions=4` | **match** |
| `sub_773544` | `0x773544` | 36 | `-O1 -falign-functions=4` | **match** |
| `sub_787570` | `0x787570` | 36 | `-O2 -falign-functions=4` | **match** |
| `sub_787594` | `0x787594` | 36 | `-O2 -falign-functions=4` | **match** |
| `sub_7875B8` | `0x7875B8` | 36 | `-O2 -falign-functions=4` | **match** |
| `sub_7875DC` | `0x7875DC` | 36 | `-O2 -falign-functions=4` | **match** |
| `sub_787600` | `0x787600` | 36 | `-O2 -falign-functions=4` | **match** |
| `sub_787624` | `0x787624` | 36 | `-O2 -falign-functions=4` | **match** |
| `sub_787648` | `0x787648` | 36 | `-O2 -falign-functions=4` | **match** |
| `sub_79F654` | `0x79F654` | 36 | `-O2 -falign-functions=4` | **match** |
| `sub_79F678` | `0x79F678` | 36 | `-O2 -falign-functions=4` | **match** |
| `sub_79F69C` | `0x79F69C` | 36 | `-O2 -falign-functions=4` | **match** |
| `sub_79F6C0` | `0x79F6C0` | 36 | `-O2 -falign-functions=4` | **match** |
| `sub_7C581C` | `0x7C581C` | 36 | `-O2 -falign-functions=4` | **match** |
| `sub_7D1A7C` | `0x7D1A7C` | 36 | `-O1 -falign-functions=4` | **match** |
| `sub_813788` | `0x813788` | 36 | `-O2 -falign-functions=4` | **match** |

The sizes of `sub_7049FC` and `sub_813788` were first written as 44 and
40 bytes, up to the next function of the catalogue; the body of each is
36 bytes, up to its return, and only those were ever compared.  The
words after the return - two branches, a `nop` of padding - are not
produced by the source.  Corrected on 2026-12-08, when
`tools/verify_bodies.py` began comparing the whole extent.

The first of them is two calls and nothing else:

```c
void sub_146AC(void);
void sub_10200(void);

void module_init(void)
{
    sub_146AC();

    sub_10200();
}
```

linked at `0x10210` with the callees at their retail addresses, and
compared byte for byte with the retail bytes.

**Five revisions of the compiler did not change the code of that
function.**  The distance between `$Rev: 1835 $` and the retail's
`$Rev: 1826 $` is measurable, and it did not show up in the bytes.  That
is the strongest evidence the project has that the right toolchain was
rebuilt.

The link step is part of the proof, and it is described in
[ABI.md](ABI.md): the compiler alone is 24 bytes short, because the TOC
restore in the delay slot of the second call is the *linker's* work.

### The second result: the frame's rule

Every small wrapper whose whole body is one call - forty-six of them -
was read for what the shape of the function says about the source.  Two rules came out, and both are measured, not guessed.

**The size of the frame is the number of the callee's arguments.**

| the callee takes | the caller's frame |
|---|---|
| up to eight arguments | `0x70` |
| nine arguments | `0x80` |

The sixteen extra bytes are the outgoing argument area: the compiler
reserves them as soon as the callee takes more than eight arguments.
The ninth argument is floating point, or the compiler would have to copy
it to the stack, and the copy would be visible in the caller.  There is
none, in any of the twenty-one functions that have this shape.

**The order of the epilogue is the level of the file.**  At `-O2` the
compiler restores the stack pointer before the link register; at `-O1` it
does the opposite.  Both orders are in the retail build.

| the wrappers | their frame | their level |
|---|---|---|
| `0x7049B4` and its eight siblings | `0x70` | `-O2` |
| `0x770698` and its eight siblings | `0x80` | `-O1` |
| `0x787570` and its eleven siblings | `0x80` | `-O2` |

The two rules together give **thirty-two** byte-exact wrappers, and the
prototypes of the twenty-one that have a frame of `0x80` say nine
arguments, the last one floating point.  The types of the other
arguments are read from the body of the routine that is called: the
registers it reads are the arguments it uses.

### The link layout: `-falign-functions=4`

The compiler aligns the functions on **eight** bytes by default.  The
retail's are aligned on **four**, and the SDK's link script packs them
that way.  The flag is not a guess: it is what puts the body at the
retail's address.

Without it the body lands four bytes too high and the comparison fails
at the very first instruction.  The first two bodies hid the problem,
because their addresses (`0x10210` and `0x6F0250`) happen to be
sixteen-byte aligned.

### The optimisation level is a property of the file

`module_init` is reproduced at `-O1` and fails at `-O2`; the nine
wrappers are reproduced at `-O2`.  The difference is the order of the
epilogue: the retail's puts the stack restore between the load of the
link register and the `mtlr`, and the compiler's own order depends on
the level.

| | the retail | the compiler at `-O1` | the compiler at `-O2` |
|---|---|---|---|
| `module_init` | the `mtlr` first | **the `mtlr` first** | the stack first |
| the nine wrappers | the stack first | the `mtlr` first | **the stack first** |

The wrappers show **both** orders in the retail build, in the same
shape of function: the wrappers at `0x770698` restore the link register
before the stack pointer, and the wrappers at `0x7049B4` do the
opposite.  So the level is recovered file by file, exactly as the
sibling project found on its own target.

| the wrappers | the retail | the compiler at `-O1` | the compiler at `-O2` |
|---|---|---|---|
| `0x7049B4` and its eight siblings | the stack first | the `mtlr` first | **the stack first** |
| `0x770698` and its eight siblings | the `mtlr` first | **the `mtlr` first** | the stack first |

### The other revisions

The retail build carries two revisions, `1826` and `1830`, and the
published sources carry `1835`.  The project cannot rebuild the other
two, and does not need to for this first result: the code of the function
that was matched is the same in all three.

Which objects belong to which revision is a question the module
descriptor can answer - the 1,748 link units it holds are the objects
that were linked together - and it is the next step on the list.

## The second compiler

**The code from `0x6D8F50` to `0x7DE27C` was compiled with GCC 4.0.2**,
the compiler of the SDK generation before, whose sources are published
too: the branch `toolchain-src-1.8.0`, `4.0.2 (CELL 4.1.28, $Rev: 1757 $)`.

### What differs

A pointer is a 32-bit value in a 64-bit register, and the two compilers
disagree on what they may assume of it.  4.1.1 tests a pointer it has just
loaded as a word and clears the high half before it reads through it;
4.0.2 knows the load cleared it, and tests the doubleword:

| `if (p->next) use(p->next);` | the test | before the use |
|---|---|---|
| GCC 4.1.1 | `cmpwi` | `clrldi` |
| GCC 4.0.2 | `cmpdi` | nothing |

Over every function of the disc whose code tests a pointer it loaded:

| Where | tested as a word | as a doubleword | both |
|---|---|---|---|
| `0x6D8FB0` - `0x7DE27C` | 13 | **224** | 7 |
| everywhere else | **1,780** | 0 | 1 |

One range, and nothing outside it: that is a set of objects linked
together, not a choice of the source.  Other habits separate the two in
the same place: 4.0.2 trusts the type of a call's result and of an
argument it computed, where 4.1.1 extends them again (`extsw`,
`clrldi`), and it orders the epilogue's `addi r1` and `mtlr` otherwise.

The stamps do not show it: the `.comment` section holds 32 of them, all
of 4.1.1, for an executable of 1,748 link units, so an object without a
stamp is the rule and not the exception.

### The proof

| Bodies of the range | GCC 4.0.2 | GCC 4.1.1 |
|---|---|---|
| 241 bodies the lifter wrote, each a file | **237** | 2 |
| 372 bodies accepted before with GCC 4.1.1, `0x6D0000` - `0x7DFFFF` | 354 | **372** |

The first line is the evidence: the same source files, the same flags,
only the compiler changes.  The second is the control on the bodies the
project had: most are short, and both compilers write them alike; 18 are
4.1.1's alone, so a file is claimed for the compiler that writes it, never
for its address.  A body both compilers write stays claimed for 4.1.1.

The other published 4.0.2, revision `1849` of the branch
`toolchain-src-1.9.0-GCC402`, differs from `1757` in the diagnostics, the
libraries and the constraints of inline assembly, none of which an
accepted body uses.

### In the header, the gate and the recipe

A file compiled with it says so on its compiler's line, `SCEI PPC GCC
4.0.2`, and the gate compiles it with the root given by `--cell-402`
([GATES.md](GATES.md#the-second-compiler)).  `tools/compiler/build.py
--compiler 4.0.2` rebuilds it, unpatched, from the pinned commit; two
builds gave the same `cc1` and `cc1plus`, byte for byte.  Every body the
lifter's chain claims for it has the control `compiler`: the same file,
said to be 4.1.1's, which the gate must refuse.

### In the lifter

`lift_bodies.py lift --compiler 4.0.2` screens with it, and adds the
forms the instructions ask for (`tools/ppu_second.py`):

* `unsigned-result`: a callee that returns an `unsigned int`, where the
  code extends the sign of its result;
* `unsigned-argument`: an `unsigned int` argument, where the code passes
  a value it computed without extending its sign;
* `named-address`: the address of a table's element named before the
  offset of the field, where the code adds the two apart - in one
  expression, the compiler folds the offset into the table's address;
* `table-end`: a loop that stops at its table's own end, where the code
  compares the two addresses without their sign;
* `volatile`: a `volatile` structure of the program, where the code reads
  a field again, or copies a parameter it is about to store there.

## The link register

**A flag of the file: `-frename-registers`.**  It is the cause of the
registers below, the unpatched compiler reproduces them with it, and it
is recovered file by file, like the optimisation level.

### What differs

The disc holds **109** functions that are an accepted body but for one
register: the one the prologue copies the link register into.  The
compiler rebuilt from the published sources writes `mflr r0`, `std r0`
in the prologue and `ld r0`, `mtlr r0` in the epilogue.  These 109 save
it through `r3` (15 of them), `r4` (83), `r5` (8), `r7` (2) or `r0` (1),
and all of them restore it through `r0`.  Apart from the `mflr`, the
`std` and the `bl` displacement, each one is the word of an accepted
wrapper: 108 are the shape of `sub_7049B4`, one that of `sub_787570`.

Written in the form of their accepted twin, the compiler gives **0 of
the 109**: the 108 differ at the second word, the `mflr`, and the one
through `r0` at its first word, the size of its frame - a different
case, left out below.

The question is not a small one.  Of the 16,895 functions with a frame
that the module descriptor starts, **9,569** keep the link register in
another register than `r0`.

### The cause

GCC's register-renaming pass, `-frename-registers`, which `-O2` does not
turn on, moves the prologue's copy of the link register out of `r0`, to
the lowest register nothing else holds at that point.  The arguments
hold theirs, so the register says how many arguments the function hands
on:

| Wrapper | Without the flag | With `-frename-registers` |
|---|---|---|
| `void w(void)` | `mflr r0` | `mflr r3` |
| `void w(int a)` | `mflr r0` | `mflr r4` |
| `void w(int a, int b)` | `mflr r0` | `mflr r5` |
| `void w(int a, int b, int c, int d)` | `mflr r0` | `mflr r7` |

The restore stays in `r0`, as in the retail.  So the 108 are written as
what they are - a wrapper that hands its arguments on to the routine it
calls - with the number of arguments the register says, and with the
flag:

| Run, with the unpatched compiler | Result |
|---|---|
| the 108, their arguments handed on, `-frename-registers` | **108/108** |
| the same sources, without the flag | 0/108 |
| one argument more, with the flag | 0/108 |

The other forms were tried on one of them: a pointer for the `int`
gives the same bytes, and so does a floating point argument after the
others, which no integer register carries; handing on the callee's
`int` or pointer result makes the function four bytes longer, since the
compiler extends it, and a 64-bit result gives the same bytes.  The
headers say so.

### A property of the file

A flag is given to a file, not to a function, so the claim has to hold
file by file.  Two things make it measurable.

* The renaming does not always fire: probes with the flag keep `r0` in
  functions that branch - a test, a loop, a switch - and rename it in
  straight-line ones.  So only the
  straight-line functions with a frame say whether their file had the
  flag.
* A call to a function of the same file is followed by no `nop`, a call
  to another file by one ([ABI.md](ABI.md)).  The calls without a `nop`
  join functions into groups that each lie in one file.

152 of those groups hold two straight-line functions with a frame or
more.  **139 are of one kind**: 46 keep `r0` in all of them, 93 rename
in all of them.  The other 13 mix, each with one exception.  The same
functions shuffled across the same groups mix far more: 75 to 111 mixed
groups in 2,000 shuffles, never 13.  So the flag is a property of the
file, as the level is, and it is recovered file by file.  The 13
exceptions are not explained yet.

### The link register patch

The sibling project
([`rac8-act-decomp`](https://github.com/llesieur99/rac8-act-decomp)) met
the same registers on its own target and patched the compiler:
[`tools/compiler/patches/ps3-lr-reg-1.9.0.diff`](../tools/compiler/patches/README.md),
copied unchanged from its commit `8d50063`, adds `-mps3-lr-reg=N` and
`-mps3-lr-restore-reg=N` to the PowerPC back end, the register the
prologue saves the link register through and the one the epilogue
reloads it into.  The recipe applies it to its own copy of the sources -
the four hunks of `rs6000.c` at an offset of 33 lines, `rs6000.opt` as
it is - and installs the result in another directory, with the same
stamp:

```sh
python tools/compiler/build.py --patch tools/compiler/patches/ps3-lr-reg-1.9.0.diff \
    --out work/compiler/cell-lr
```

It was measured before the cause was found:

| Run | Compiler | Option | Result |
|---|---|---|---|
| the 108, in the form of their twin | unpatched | none | 0/108 |
| the 108 | patched | `-mps3-lr-reg=N`, `N` the register of the retail | 108/108 |
| three of them | patched | `-mps3-lr-reg=N`, `N` another register | 0/3 |
| every accepted body | patched | none | 588/588 on the disc, 291/291 in the package |

An option outside the registers (`-mps3-lr-reg=99`) is not refused: the
compiler stops with an internal error.

The patch reproduces the bytes by naming the register function by
function, from the retail: a steer, which rule 3 of
[AGENTS.md](../AGENTS.md) does not accept without a cause.  The flag
reproduces them from the form of the source, with the published
compiler.  The patch is not used, and no accepted body depends on it; it
stays in the repository as the record of that measurement.

## Aliasing

GCC's strict aliasing rule lets the compiler assume that a store of one
type does not change an object of another type, and move loads and
stores across each other on that ground.  `-fno-strict-aliasing` turns
the rule off: a store through a pointer can change anything a pointer
reaches, so the loads and stores keep the order of the source.

### What differs

The first C++ source, [`class_841830.cpp`](../src/text/class_841830.cpp),
showed it.  The override stores a word in its object and returns; the
epilogue reloads the link register from the frame.  With the rule on,
the scheduler moves the reload ahead of the store, the frame and the
object being of different types; on the disc the store comes first,
and the comparison fails 48 bytes in.  With `-fno-strict-aliasing` the
store may change the frame, the reload stays after it, and the three
functions of the file match.

### What it changes elsewhere

| Run | Flags | Result |
|---|---|---|
| every accepted C body (2,404) | its own, plus `-fno-strict-aliasing` | 2,400 match |
| the closest variant of each function the lifter misses (4,038) | its own, plus `-fno-strict-aliasing` | 35 match |

The four C bodies that fail with the rule off are stores and copies
whose order, or a second load of the same word, the rule lets the
compiler change; for one of them a form that reads the word first
matches with the flag and without.  So the flag is not the whole
build's, and like `-frename-registers` it is a property of the file to
be recovered file by file.

### In the lifter

`ppu_lift.SECOND_FLAG_SETS` are the two `-O2` sets with the rule off.
The lifter's chain tries them only for the functions none of whose
variants matches with the other sets, so a function it claims with the
flag fails, with the same source, without it.

## Fast math

Two instructions of the disc come only from `-ffast-math`.  Measured on
the compiler, each source alone in a file:

| Source | `-O2` | `-O2 -fno-math-errno` | `-O2 -ffast-math` |
|---|---|---|---|
| `a >= 0.0f ? b : c` | `fcmpu`, `cror`, a branch | the same | `fsel` |
| `a > b ? a : b` | `fcmpu`, a branch | the same | `fsubs`, `fsel` |
| `__builtin_sqrtf(x)` | `fsqrts`, then a call for the cases it cannot compute | `fsqrts` alone | `fsqrts` alone |

`-funsafe-math-optimizations` alone writes no `fsel` either.  1,624
functions of the disc have a `fsel` or a square root in line, 1,399 a
`fsel`; their files were built with `-ffast-math`.  The square roots are
`fsqrt`, of a double, and 1,323 of them go straight into a division of
floats with no rounding between: the option lets the compiler drop it.

A `fsel` is written in C as the instruction does it: the difference of
two values compared with zero, `a - b >= 0.0f ? c : d`.  Written
`a >= b ? c : d`, the comparison is a minimum or a maximum to the
compiler, which writes its own `fsel`, of the difference the other way
for a minimum.

### In the lifter

`ppu_lift.FAST_FLAG_SETS` are the two `-O2` sets with `-ffast-math`.  A
function with a `fsel` is tried with them, and only with them; the
chain's control is the same source without the flag, which the gate
must refuse.  A square root needs the call for the cases it cannot
compute only when the compiler cannot tell its value is not negative:
the root of a sum of squares is a `fsqrts` alone at `-O2`, and two
functions of the disc, the length of a vector and the distance of two
points, match without the option, which their control showed.  A
function whose only such instruction is a square root is tried with the
plain sets first, then with the option (`ppu_lift.fast_of`).

## The minimal TOC

`-mminimal-toc` makes the compiler write a file's TOC entries in a
section of the file's own, `.toc1`, and only one entry in the TOC, the
pointer to them, which the code loads into `r30` (docs/ABI.md, a file's
own TOC).  Without the option the same source reads its entries from the
TOC itself, through `r2`.  78 files of the disc read their entries
through such a pointer, in the section where the linker gathers the
files' `.toc1`, aligned on one byte as the compiler writes it: their
files were built with the option.

### In the lifter

`ppu_lift.Target` takes the writable sections of the TOC's segment
aligned on one byte for the files' TOCs, and a TOC entry that holds an
address `0x8000` past a point of them for a file's TOC pointer.  A load
through the pointer is the global or the float constant its entry holds.
A function that reads one is tried with the flag sets of
`ppu_lift.flag_sets`, each with `-mminimal-toc`, and only with them; the
chain's control is the same source without the flag, which the gate must
refuse.

### The room it keeps in a frame

The option leaves a mark on the frames of a file even where no function
reads the file's TOC.  `rs6000_stack_info` assumes, under
`TARGET_MINIMAL_TOC`, that the function will have to save `r30`, the
register of the pointer, even if it looks as though it will not: when
the first GPR the function saves is above `r30`, it counts `r30` and
`r31` in the save area all the same.  A function that saves no GPR, or
only `r31`, gets 16 bytes more than its saves need, and the code is
otherwise the same.  A function that only calls another one has a frame
of 128 bytes instead of 112, with the link register at 144 instead of
128; a function that saves `r31` alone keeps its frame of 128 bytes,
the room and the save rounding to the same size.

`ppu_lift.toc_room` reads that room: the function makes a call, keeps
no local on the stack - the size of a local's area would explain the
same frame -, saves no GPR below `r31`, and its frame is the fixed area,
its FPR saves and the 16 bytes, rounded to 16, which is more than it
needs without them.  Such a function is tried with the `-mminimal-toc`
sets only, and the control is again the source without the flag.  No
accepted body compiled without the option has such a frame.

## The alignment of labels

At `-O2` the compiler aligns on **eight** bytes a label that only a
branch reaches - the first instruction after a return or a jump - and
the head of a loop, with `.p2align 3,,7`.  Two things follow, both
measured on the functions with branches the lifter writes
([`tools/ppu_branch.py`](../tools/ppu_branch.py)):

* **inside the function**, the assembler puts a `nop` before such a
  label when it falls on a word that is not a multiple of eight; the
  disc has those `nop`s too, between a return and the next block, or
  before the head of a loop;
* **after the function**, the section takes the alignment of eight, and
  the assembler rounds its size up with a `nop`.  A function alone in
  its file then ends with that word.  The disc has it before the next
  function in every case found: 37 of the 270 functions with forward
  branches the gate matched end so, 255 of the 272 with a block after
  the return the code jumps back from, and ten of the 20 with a loop;
  the rule predicts them exactly, with no function predicted that does
  not.

The `nop` inside comes from where the label falls in the section, so a
function's code depends on where it starts in its section: the screen
compiles each candidate in a section of its own (`-ffunction-sections`),
as the gate compiles each file, and measures the padding in the object
it compiles; the extent of a file takes it in.
`ppu_branch.section_padding` gives the rule, for a match the screen did
not measure.  The functions measured are all at `-O2`; the rule is not
measured at `-O1`, and the tool applies it at `-O2` only.


## Condition field results

The two 24-byte leaves at `0x7580BC` and `0x79B2DC` compare two floats
and two signed words, respectively. Each copies the selected condition
register field with `mfocrf` and extracts the comparison bit as a
zero-or-one result. The lifter follows the selected comparison bit
through a same-field `crnot` and through intervening register operations
that leave its operands' memory untouched. A complement of a floating
comparison keeps its logical negation, including its result for NaNs.

In the published compiler's `config/rs6000/rs6000.md`, the set-condition
expanders for these relations are disabled for `PROCESSOR_CELLPPU`.
The default tuning produces 32 and 28 bytes for the two lifted sources.
Changing only the tuning to `-mtune=power4` gives the 24 retail bytes in
both builds. The screen tries this tuning for unmatched functions that
read a condition field. The measurement establishes a reproducing option.
The options used for the original translation units are unknown.

## The level of Lua's files

The bodies the project has matched one by one are at `-O2`, and a few at
`-O1`.  Lua's files are at `-O3`: the public source, compiled whole with
`-falign-functions=4 -frename-registers -fno-strict-aliasing`, has the
disc's code in 397 functions of 399 at `-O3` and in 219 at `-O2`
([LUA.md](LUA.md#the-flags-of-its-files)).  What separates them is mostly
the inlining of functions that are not declared `inline`.

The game's own C++ is not at `-O3` throughout: of 1,081 bodies matched at
`-O2`, 122 have other bytes at `-O3`.  The 959 others do not say which.

## The language of the game's files

A matching source is written in the language the studio wrote the file in,
where the disc shows it.  The bytes of one function rarely do.  Each
published body of one function that names no shared header and whose
statements [`ppu_cxx`](../tools/ppu_cxx.py) reads, compiled as C and as
C++ with the same flags:

| Compiler | Bodies compiled as both | Same code |
|---|---:|---:|
| GCC 4.1.1 | 5,536 | 5,504 |
| GCC 4.0.2 | 326 | 322 |

What shows it is the rest of the executable:

* **Classes.**  1,192 vtables start with two destructors.  The bodies
  that need C++ - the destructors, and the constructors of file objects -
  lie from `0x14BF0` to `0x692C60`, and two more after `0x830000`.  None
  lies in `0x6D8F50` .. `0x7DE27C`, the libraries of the second compiler.
* **The names of source files** its assertions print.  Those of the game
  and of its interface engine end in `.cpp`, among them
  `lua_gameplay_methods_generated.cpp` and
  `lua_config_methods_generated.cpp`; those of Lua and of tolua++ end in
  `.c`, `lmem.c` and `tolua_map.c`.  Some libraries have `.cpp` names too,
  the MP3 decoder's `libmp3.cpp` among them; which functions are theirs is
  not established.

So a body between those two addresses is in C++, and in C
elsewhere: in Lua, in the libraries, and where nothing shows the language
([`tools/ppu_language.py`](../tools/ppu_language.py)).  Lua's interpreter
starts at `0x667290`, inside the range, and no class is found from there to
`0x690440`: bodies there are in C.  A body that matches only in C stays in
C, and one that matches only in C++ is in C++ wherever it lies.

Of the 11,667 functions of the range, 11,596 are in C++.  71, in 51
files, stay in C: no C++ form that gives the disc's bytes is known for
them or for a function of their file, and each file says so.

Some of the code does show the language.  7,348 of the C++ files were
compiled as C too, the same statements with the same flags:

| | Files | Functions |
|---|---:|---:|
| the same bytes in C | 6,596 | 7,728 |
| other bytes in C, or a file that does not link at its addresses | 752 | 797 |

In all of the 752 but one, an `if` joins a test and a call
(the two sections on conditions, below).  The other files hold a class,
which C does not have, or were not compiled so.

A form that matches in C can need another in C++:

| What the C file has | What gives the same bytes in C++ |
|---|---|
| a condition held in a `_Bool` before its `if` | the condition in the `if`; in 19 files, a `bool` before it |
| an `if` that joins a check and calls a report | an assertion's expression (checks that report) |
| an `if` that joins tests, where C lays them out as the disc does | the tests as `if`s one inside the other |
| the address of an array of bytes handed over | the address of an object (an object's address handed over) |
| a structure filled field by field and returned | its constructor (a structure returned in memory) |

Functions joined in one file can need the types they share.  In 57 files
written again by hand, these changes gave the disc's bytes:

| What the file had | What gives the disc's bytes |
|---|---|
| an object seen through casts, each function with its own | one structure for the object, and its fields |
| two tests joined in an `if` | an `if` inside the other, or one `if` for each, each returning |
| a routine's yes or no as `int` | `bool`, where the caller clears the upper bits before it compares; `int`, where it does not |
| a field read again after a store | the field held in a local before the store |
| a call as an argument of another call | its result in a local first: the arguments are set in another order |
| a value from a search with several ways out, or else from a call | an inline function that writes the value through a reference and returns whether it found one |
| two stores in the order of their addresses | the other order, where the TOC entries they read say so |

The language can stand for a flag: in C, `0x27C108` needs
`-mno-sum-in-toc`; in C++, it has the game's usual flags.

The names, and the classes the functions are methods of, are not known: the
bodies are functions with `extern "C"` names.

## A word as a truth value

A word converted to a truth value takes four instructions and no
branch: `srawi s,x,31`, `xor t,s,x`, `subf u,t,s` and the top bit of
`u` - the sign of minus the absolute value of `x`, set unless `x` is
zero.  244 open functions of the disc have the sequence, outside the
other compiler's range.  Which source gives it depends on where the
value goes, measured on the compiler, each function alone in a file:

| Source | Code |
|---|---|
| `return x != 0;` | a compare and a branch |
| `return (_Bool)x;` | the four instructions |
| `p->b = x != 0;` | the four instructions |
| `p->b = (_Bool)x;` | a compare, two stores and a branch |
| `y + (x != 0)`, `k(x != 0)` | the four instructions, and so with `(_Bool)x` |

The lifter reads the four instructions as `x != 0`, and writes a
returned one as `(_Bool)x`.

## A comparison used as a value

`x == 3` is an `int` in C and a `bool` in C++, and the compiler takes the
two apart where the value is stored or handed on.  Measured with
`-O2 -falign-functions=4 -frename-registers`, each function alone in a
file (`g` returns an `int`, `f` is an `unsigned char`, `h` an `int`):

| Source | In C | In C++ |
|---|---|---|
| `int r = g(0); p->f = r == -1;` | a compare, a branch and two stores | the value made in registers, no branch |
| `x = q->h; p->h = x; p->f = x == 3;` | a compare and a branch | no branch |
| `p->f = x == 3;`, `x` an argument | a compare and a branch | no branch |
| the same, with `(_Bool)(x == 3)` | no branch | no branch |
| `p->f = q->h == 3;`, read for the comparison alone | a compare and a branch | the same |
| `return x == 3;` | no branch | no branch |

The code without a branch is the sign of `|x - 3| - 1`: `xor`, `srawi`,
`xor`, `subf`, `addi` -1 and `rlwinm`.  It needs the word in a register
before the comparison, which is why a field read for the comparison alone
keeps its branch, and a field the function reads twice does not when a
variable holds it.

### In the lifter

A code with a comparison for a value gives a variant to compile as C++
(`|cxx`, [`tools/ppu_cxx.py`](../tools/ppu_cxx.py)): the same statements,
the routines in C linkage, `bool`, and a cast where C converts a pointer
silently and C++ refuses to.  The folder `language` that
[`tools/lift_bodies.py`](../tools/lift_bodies.py) writes has the same
statements in C: the gate says there whether the code shows the language,
and the body's text states it.
[`ppu_near.loaded`](../tools/ppu_near.py) holds a field read more than
once in a variable.

## A choice by the sign of a difference

`a < b ? b : a` gives a compare and a branch.  Some of the game's
functions take the larger or the smaller of two words with no branch: the
difference in the whole register, `sradi` by 63, `and`, and a `subf`.
Measured on the compiler:

| Source | Code |
|---|---|
| `return a < b ? b : a;` | `cmpw`, `bge` |
| `long long d = (long long)a - b; return a - (d & (d >> 63));` | `subf`, `sradi` 63, `and`, `subf`, `extsw` |

The lifter writes the mask so, the difference made in 64 bits
(`ppu_lift.sign_source`), and gives a second variant with the mask
converted to `int` ([`tools/ppu_signs.py`](../tools/ppu_signs.py)), which
the code shows where it clears a word with it.

## A test and a call as one truth value

A function that returns early when a pointer is not null and a call on
it holds, and goes on otherwise, has two layouts.  In 54 open functions
of the disc - `0x100CB0` among them - the side that returns falls
through after the second test, with a copy of the epilogue of its own,
and both tests branch past it to the code after.  Measured on the
compiler, each function alone in a file:

| Source | Layout |
|---|---|
| `if (p != 0 && f(p)) return 0;` in C | each test branches to the return, which shares the epilogue at the end |
| the two tests as nested `if`s, in C or C++ | the same |
| `if (p != 0 ? f(p) : 0)` or `if (!(p == 0 \|\| !f(p)))` in C | the same |
| `if (p != 0 && f(p)) return 0;` in C++ | the disc's |
| `_Bool c = p != 0 && f(p); if (c) return 0;`, or `if ((_Bool)(p != 0 && f(p)))`, in C | the disc's |

The condition of a C++ `if` is a `bool`: the `&&` is a value converted
to `bool`, as the `_Bool` makes it in C, and the compiler lays out the
jumps of that value otherwise than those of C's condition.

### In the lifter

Where one side of an `if` returns through a copy of the epilogue, the
test's immediate postdominator is the exit, and the lifter wrote the
code after the `if` on each side.  After the other variants come those
of the structure in which that code is written once, where the paths
that do not return meet (`Function.meet`).  And an `if` whose only
statement is another `if` - after, it may be, the call whose result only
that test reads - gives a variant with the two conditions in one
`_Bool` ([`ppu_branch.booled`](../tools/ppu_branch.py)).  A body in C++
has them in the `if` (`ppu_cxx.conditions`), unless the bytes ask for
the `bool`.

| Run | Lifter | Result |
|---|---|---|
| the 54 open functions of the layout | the published one | none matches |
| the same | the `_Bool` alone | none matches |
| 45 open functions whose structure the join changes, 7 of the layout among them | the join alone | 1 matches, none of the 7 |
| the 54 | both | 54 match |
| 800 accepted functions of several paths, each with the variant it was promoted with | the published one, and both | the same 626 give that variant again |

## Checks that fail into one block

Many open functions of the disc check their arguments one call at a
time - `0x2A57D0` among them - and each failure reaches the same call,
which reports it and returns.  On the disc that call comes first, after
the first check, and each later check branches back to it; the code
that passes them all follows.  Their strings and their callees are
those of the bindings tolua++ generates for Lua, whose functions check
the arguments in one condition and jump to the report at the end:

```c
if (!tolua_isusertype(L, 1, "T", 0, &err) || !tolua_isnoobj(L, 2, &err))
    goto tolua_lerror;
else {
    ...
}
return 0;
tolua_lerror:
tolua_error(L, "#ferror in function '...'.", &err);
return 0;
```

Measured on the compiler, `0x2A57D0` alone in a file:

| Source | Layout |
|---|---|
| that function in C++ | the disc's |
| the same in C | the report last, the checks branching to it |
| `_Bool c = !a \|\| !b; if (c) goto report;`, or `if ((_Bool)(!a \|\| !b)) goto report;`, in C | the disc's |
| the same `_Bool`, the report in the `if` and no `goto`, in C | other bytes |

As for a test and a call held as one value, the condition of a C++
`if` is a `bool`, which the `_Bool` makes it in C; a body in C++ has the
failures in the `if`.  The error record
the checks fill is 12 bytes on the stack, whose address is passed to
each check; the compiler gives the locals a multiple of 16 bytes, so
the frame is the same for any record of 9 to 16 bytes.

### In the lifter

An `if` one side of which is a block that the other side's next `if`
repeats, down to the code that passes them all, gives a variant with
the failures in one `_Bool` and the block once, at the end, after
`e0:` ([`ppu_branch.failed`](../tools/ppu_branch.py)); a call whose
result only the next test reads is written in the condition.  And a
local that the lifter makes larger than the code reaches, up to the
saved registers, now ends where a multiple of 16 bytes from its start
keeps the frame's size.

| Run | Lifter | Result |
|---|---|---|
| 1,779 open functions where this form applies, or one of the two sections after it, or a constant returned after the last call | the lifter with them | 454 match; of the 302 that no other chain matches and no body claims, 291 are written |
| those 291 | the published one | it writes the code that matched of 6 |
| the same | without the failures in one value | of 7 |
| the same | without the frame of a multiple of 16 bytes | of 106 |
| the same | without the variants that return a constant set after the last call first | of 242 |
| 800 accepted functions of several paths, each with the variant it was promoted with | the published one, and this one | the same 650 give that variant again |

## Checks that report

Many functions of the game check a value, report a failure with a routine
that takes a message, and go on.  `sub_24F9D8` is one such routine, with
messages like `"%s: Invalid moby handle."`.  Where the check joins a test
and a call, C and C++ lay the `if` out otherwise.  Measured on the
compiler, each function alone in a file:

| Source | Layout |
|---|---|
| `if (p == 0 \|\| f(p) == 0) say("no");` in C | the report between the tests and the code after it, which comes once: the disc's |
| the same in C++ | each test branches to the report, at the end, with a copy of the code after it |
| `(p != 0 && f(p) != 0) ? (void)0 : (void)say("no");`, in C or C++ | the disc's |

The last is what an `assert` macro expands to: the condition is that of
an expression, and no `if`'s `bool`.
[`unit_276CE8.cpp`](../src/text/unit_276CE8.cpp) holds 247 functions of
one source file.  With its checks as `if`s, 60 of them differ from the
disc in C++; with the checks written so, none does.  The same file in C
matches with either, so the studio's macro is likely, not proved.

### In the units

`tools/unit_bodies.py drafts --reports ROUTINE` writes the checks that
call the routine so (`ppu_cxx.checks`).

## A truth value handed on

A word converted to a truth value without a branch - `srawi`, `xor`,
`subf`, then the top bit of the result - ends in one of two ways.  In
79 open functions of the disc the top bit is taken from the doubleword,
`rldicl rN,rN,33,63`, and handed to a callee as it is.  Measured on the
compiler, `0x2A6E90` alone in a file:

| Source | Code |
|---|---|
| `f(h, r != 0)`, with `void f(struct word, _Bool)` | the top bit of the doubleword, as the disc |
| the same, with `void f(struct word, int)` | the top bit of the word, `rlwinm`, then `extsw` |

The compiler hands on a `_Bool` zero-extended to 64 bits and computes it
so; an `int` it computes as a word and extends its sign.

### In the lifter

The doubleword's top bit is the truth value `x != 0` of type `_Bool`
(`ppu_lift.nonzero`), as an argument and as a returned value.

| Run | Lifter | Result |
|---|---|---|
| the 79 open functions | without it | none matches |
| the same | with it | 24 match |
| the 291 written in the run on checks that fail into one block | without it | it writes the code that matched of 237 |

## A word handed on whole

`0x2A83A0` loads a word, keeps it in a register a call preserves, and
after the call hands it to a callee with `mr r3,r31`.  Measured on the
compiler, the function alone in a file:

| Source | Code |
|---|---|
| the word an `unsigned int` | `clrldi r3,r31,32`: the compiler extends it again |
| the word converted to a 64-bit integer | the same |
| a structure of one word, passed by value | `mr r3,r31`, as the disc |

GCC extends an integer argument to 64 bits where it reads it; it folds
the extension into the load when the load comes just before, and
extends the register again once a call lies between them.  A structure
passed by value is not extended.

### In the lifter

The lifter records the argument registers a `mr` filled from a register
a call preserves (`copied`); a word loaded so is written as a structure
of one word, `struct {fn}_word`, that the callee takes by value
([`ppu_branch.worded`](../tools/ppu_branch.py)), in place of the
`unsigned int` the other variants pass.

| Run | Lifter | Result |
|---|---|---|
| 5 open functions of that form, `0x2A83A0` among them | without it | 2 match |
| the same | with it | 4 match |
| the 291 written in the run on checks that fail into one block | without it | it writes the code that matched of 237 |

## An ignored result

`0x668370` calls a routine and reads nothing of what it returns.  Before
that call the disc has `li r4,-1` then `mr r3,r31`; before the calls
around it, the `mr` comes first.  Measured on the compiler:

| The routine declared | Code before the call |
|---|---|
| `void` | `mr r3,r31`, `li r4,-1` |
| with any integer or pointer type | `li r4,-1`, `mr r3,r31`, as the disc |

A call that gives a value sets `r3`, and the scheduler counts what waits
for each instruction: the two calls take the same instructions in another
order.  Nothing in the caller says which one it is; the rest of the
program does ([`tools/ppu_returns.py`](../tools/ppu_returns.py)).  A
routine returns a value when

* a caller reads `r3` (`f1` for a floating point value) after the call and
  before it writes it, or hands it on to a routine that reads it;
* its own code writes `r3` (`f1`) and no path reads it before the return:
  the compiler removes a write nothing reads;
* it calls nothing, copies its first argument to another register to work
  on the copy, and never writes `r3`: it returns the argument, as `memset`
  does.

| Shown by | Routines, of 23,908 |
|---|---|
| a caller, `r3` | 3,230 |
| the routine's code, `r3` | 4,923 |
| the first argument kept | 529 |
| a caller, `f1` | 285 |
| the routine's code, `f1` | 157 |

### In the lifter

Each variant that ignores the result of such a routine is written a second
time with its type (`ppu_returns.with_returns`); the first one stays, for
a caller may have seen the routine without it.

| Run | Declared | Result |
|---|---|---|
| 30 open functions found so | with the value | 30 match |
| the same | `void` | none matches |
| 628 bodies that matched with `void` | with the value | 558 still match |

Of the other 70, 61 call one routine, `0x5F54E8`, which returns its first
argument; why its callers do not see it is not known.

## Two words handed on in one register

Script functions of the disc pass handles of two words.  `0x2A96D8`
loads the two with two `lwz`, writes them to its frame with two `stw`,
the last word first, and loads the doubleword it hands to a callee in
one register from there.  Measured on the compiler, the function alone
in a file:

| Source | Code |
|---|---|
| a structure of two words, `struct pair w0 = *p; f(w0);` | the disc's |
| a copy of it, `struct pair w1 = w0; f(w1);` | the disc's |
| a 64-bit integer, copied or not | one `ld` of the two words, no store in the frame |

The first two do not always agree.  38 functions were written with the
copy; 29 of them give the disc's bytes with one variable too, and 9 do
not, `0x2AB188` and `0x2C56F0` among them.  The bytes of the 29 do not
tell which form the authors wrote.

### In the lifter

Two `stw` of the halves of a doubleword that a call hands on are a
structure of two words, written with the copy
([`ppu_branch.paired`](../tools/ppu_branch.py)); the variant is tried
after the others.

## A structure returned in memory

A callee that returns a structure writes it at an address the caller
hands over in `r3`.  `0x2C6570` hands over `0x90(r1)`, past its other
locals.  Measured on the compiler, the function alone in a file:

| Source | The address |
|---|---|
| `struct s l2; l2 = f(x);` | `0x90(r1)`, the disc's |
| `struct s l2; f(&l2, x);` | `0x74(r1)`, among the locals |

The compiler gives the value the call returns a place of its own after
the locals; a variable whose address the source passes is placed among
them.

The callee shows which of the two it is.  `0x23E4E0` writes four floats
through `r3` and gives `r3` back.  Measured the same way:

| Source | The address in the callee |
|---|---|
| `struct s f(x) { struct s out; ...; return out; }` | extended first, `clrldi rN,r3,32`, and copied back last, `mr r3,rN`: the disc's |
| `struct s *f(struct s *out, x) { ...; return out; }` | copied first, `mr rN,r3`, and extended last, `clrldi r3,rN,32` |

In C++ a local whose fields are stored one by one can give other bytes.
Measured on three functions that return a structure of floats, with every
order of the stores:

| Function | A local filled field by field, in C++ | Built from its fields' values |
|---|---|---|
| `0x23E4E0`, four floats | none of 24 orders matches | a routine put in line matches |
| `0x27BB40`, three floats | none of 6 | its constructor matches |
| `0x64BE40`, four floats | 3 of 24, not that of the fields | a routine put in line matches |

So those are written with what builds the structure, whose name and form
are not known.

### In the lifter

A slot past the locals whose address a call takes first, and whose
fields the code reads after it, is the structure the call returns: the
call is written `l2 = f(x)`, and its prototype loses the hidden
argument ([`ppu_branch.returned`](../tools/ppu_branch.py)).

## An object's address handed over

`while (f(g) == 0) k();` hands over the address of a global at each pass.
Measured on the compiler, the function alone in a file:

| Declaration and argument | The argument, on each pass |
|---|---|
| `extern char g[];`, `g`, in C | `clrldi r3,r31,32`: the disc's |
| the same, in C++ | `mr r3,r31` |
| `extern char g;`, `&g`, in C or C++ | `clrldi r3,r31,32` |

In C++ such a global is declared as one object.  Its type is not known: a
structure gives the same bytes.

## A small object returned in memory

34 functions of the disc call a routine that gives back one word - an
effect or a sound it starts - and take it from memory: the caller hands
the address of a slot of its frame in `r3` with no `clrldi`, and the slot
is the first of the frame, before the other locals.  Measured on the 34,
each compiled with the call's result written five ways:

| The result's type | Functions reproduced |
|---|---:|
| a structure of one word, in C | 0 |
| the same, in C++ | 0 |
| a class with a default constructor | 0 |
| a class with a destructor | 34 |
| a class with a copy constructor | 34 |

All five come back in memory.  The plain structure's slot is laid after
the function's locals, and the other class's before them: at `0x35BE98`
the disc has the slot at 116(r1) and a local at 256(r1), the structure in
C the slot at 368(r1) and that local at 240(r1).  Which of the two the
class has, and what they do, the callers do not show: the bodies have an
empty destructor and say so.

### In the lifter

[`ppu_handles.makers`](../tools/ppu_handles.py) finds the routines in the
whole program: they give their first argument back, and callers hand them
slots a word apart.  Their calls are written as calls that return the
class, the result held in a variable (`|handle`) or used where the call is
(`|handle-used`), for the two have their slots in another order; the body
is a C++ file.

## A value passed between routines of a file

The type of a value a function only passes on does not show in its code
alone: alone, `int r = f(x); g(r);` gives the disc's bytes whatever `f`
returns.  In one file with `f`, which returns an `unsigned int`, the
compiler extends the value again at the call, one `extsw` more than the
disc.  Six groups of 55 functions failed on that alone, `0x782B28` and
`0x466258` with their callers among them.

[`unit_bodies.passed_on`](../tools/unit_bodies.py) gives such a value the
type the other end has: a result a function hands on or compares with 0,
a parameter it hands on, and the object it fills and returns, which is the
pointer the routine takes.  `unit_bodies.as_handed` goes the other way: a
caller that computes the value it hands over extends it by the parameter's
sign, and the routine's own code may read either.

## A condition held in a variable

`0x1F4DA8` tests a byte of its argument and the result of a call, both
needed for the call it makes next.  Measured on the compiler, the
function alone in a file:

| Source | Code |
|---|---|
| `_Bool t = a && b; if (t)`, in C | the disc's: a `nop` before the code where the paths meet |
| `bool t = a && b; if (t)`, in C++ | the same |
| `if (a && b)`, in C or in C++ | the same instructions without that `nop` |
| `if (a) if (b)` | other bytes |

The value held first changes where the compiler puts the code the tests
reach; written in the `if`, C's and C++'s `&&` give the same bytes.

### In the lifter

Each `if` whose condition joins tests with `&&` or `||` gives, after the
other variants, one with the condition held first in a `_Bool`
([`ppu_branch.termed`](../tools/ppu_branch.py)).

| Run | Lifter | Result |
|---|---|---|
| 1,322 of the open functions with such an `if`, that no body claims | with it | 11 match; 9 are written, and two call a routine of their own file |
| those 11 | the published one | it writes the code that matched of 2 |
| 800 accepted functions of several paths, each with the variant it was promoted with | the published one, and this one | 645 give that variant, and 646 with this one, the 645 among them |

## An argument changed on the way

A function may change an argument on one path and read it where the paths
meet.  For a pointer, GCC 4.1.1 tells the argument itself from a variable
that starts as a copy of it (`char *p1`, `extern char *g`):

| Source | Code |
|---|---|
| `if (p1 == 0) p1 = g;` | `cmpwi cr7`: a compare of the word |
| `char *x = p1; if (x == 0) x = g;` | `cmpdi`: a compare of the register, which the caller has extended |

An `int` is compared with `cmpwi` in both, and the two differ in the
registers they use.

An unsigned sum with a constant taken off is another case: the compiler
regroups `a + b + -0x2710` and leaves `a + b - 0x2710` as written.  The
operands of an `add` may also come in another order for words read as `int`
than for the same words read as `unsigned int`, though the loads are the
same.  A small argument, a `char` or a `short`, shows in the call: the caller
extends it with `clrldi` from the size the prototype gives, and with `extsw`
from an `int`.

### In the lifter

`ppu_branch.own_argument`, `subtracted`, `summed` and `signed_words` write
these forms, as variants after the others: they take no place from them
([LIFTING.md](LIFTING.md#a-place-where-paths-meet)).

## Global addresses with an offset

The leaf at `0x599AE0` writes fields reached from one global.
With `-mno-sum-in-toc`, the TOC contains its base address and the
compiled instructions apply the field offsets. Removing that option
makes this source fail the body or TOC comparison. The screen tries it
on unmatched sources that add a constant to a global address. This
qualifies the reproducing option for the measured body. The original
flags for the translation unit are unknown.

## A record copied whole

A function that copies 16 bytes as one value, from 16 bytes aligned on
16 to 16 bytes aligned on 16, has the compiler move them in two
registers that follow each other: two `ld`, to `rN` and `rN+1`, then
two `std` of the same registers.  GCC gives a record of 16 bytes the
mode of a 128-bit integer (`TImode`) when it is aligned on 16 and no
field of it is wider than four bytes, and a value of that mode lives in
a pair of registers.  Two doublewords copied apart are two values of 64
bits, which take any two registers (`r0` and another, in the cases
measured), and the scheduler may put a store between the loads.

### What differs

The leaf at `0x4563F8` loads a pointer from its argument and copies 16
bytes from offset `0x60` of the argument to offset `0x30` of the
pointed object: `ld r9`, `ld r10`, `std r9`, `std r10`.  The same copy
written as two `unsigned long long` fields gives `r0` and `r9`, or
`r0` and `r11`, in either order; written as a struct of two
`unsigned long long`, or of four floats without the alignment, or with
an alignment of 8, it gives the same or four `lwz`.  A struct of four
`float`, of four `unsigned int`, of four `int` or of 16 bytes, aligned
on 16 and reached as a field of the structures the code points to,
reproduces the 24 bytes.  Reached through `char *` arithmetic instead,
the compiler first computes and extends each address (`addi`,
`clrldi`), which the disc does not do.

### In the lifter

`ppu_lift.record_copies` finds the two loads and the two stores, in two
registers that follow each other, from and to offsets that are multiples
of 16, each doubleword used by its store alone, and makes them the copy
of one `struct {fn}_ivec4` of four `unsigned int` aligned on 16.  The
types of its fields are not known: any fields of four bytes or fewer
give the same bytes.  The loads may read the stack: a callee that fills
a local whose address it is handed leaves the record there, and the
code copies it out as one value.  The function at `0x17118` hands
`r1+112` to a callee and copies the 16 bytes there to offset `0x30` of
its argument; a local `struct {fn}_ivec4` the call fills, then
assigned, reproduces it.

Other statements may stand between the two halves, or another reading
of the code may give two doublewords:
[`tools/ppu_records.py`](../tools/ppu_records.py) joins the two
statements of the C into the copy of the record.  72 functions of the
disc match with their copies written so.  Through a variable
(`struct s h = q->r; p->r = h;`) or not, 71 of them have the same bytes;
the bodies have the copy alone.  `0x461230` copies one record to two
places and needs `p->b = p->a = q->r;`.

### A record returned

A function that returns such a record receives, as a hidden first
argument in `r3`, the address the caller receives it at; it stores the
record there and returns the address.  The leaf at `0x16560` extends
`r3` into `r11`, loads 16 bytes from offset `0x30` of its argument in
`r4` into a pair of registers, copies `r11` back into `r3`, and stores
the pair through `r11`.  `struct v f(struct s *p) { return p->f_30; }`
reproduces the 28 bytes; the same copy through a pointer the function
takes and returns (`struct v *f(struct v *r, struct s *p)`) extends and
copies the address in the other order, and without the return it does
not copy it at all.  `ppu_lift.record_return` gives, for the code that
fills a record at its first argument last and returns that argument, the
function that returns the record.

The caller hands such a function 16 bytes of its own frame, aligned on
16, as that first argument, and reads the record back from there after
the call.  The function at `0x139548` calls `sub_13310` with `r1+112`
in `r3`, then loads the two doublewords at `r1+112` and `r1+120`, takes
the high word of each with `rldicl`, and moves each word it uses to a
float register through the stack (`stw`, `lfs`).  A record of four
floats aligned on 16, `struct v r = f(p);` read as `r.x`, `r.y`, `r.z`,
reproduces the 180 bytes; a record of three floats aligned on 16 has
its second half read as one word (`lwz`).  Kept in a local whose address
the code then hands on, the record is copied from the slot to the local
with two `ld` and two `std`: `l = f(p); g(&l);`.
`ppu_lift.returned_records` reads a call so when the code reads the slot
only after the call, as such a record, and uses its address for nothing
else: the call returns the record, and the slot is no local of the
source.

## An entry looked up by its handle

The game names many of its objects by a handle of 32 bits: the low half
is an index in a table, and the entry there holds the whole handle, so
that a handle whose entry was given to another object finds nothing.
The disc has no routine that does so: 1,043 functions hold the code, 1,375
times, each copy with other registers and in another order.  Measured
on the compiler with `0x345120`, the work written as

| Source | Code |
|---|---|
| a `static inline` function that returns 0 for an index past the last, and masks the entry with `~(((e->h - h) \| (h - e->h)) >> 31)` | the disc's |
| the same, the two differences the other way round | other bytes |
| the same function, the handles compared with `==` | the compiler joins that test with the caller's own test of the result: other bytes |
| the same work in the function itself | the arithmetic lands where the result is used: other bytes |

How the index is tested, and where the `~` and the shift are written,
does not matter.

### In the lifter

[`ppu_inline.py`](../tools/ppu_inline.py) finds the rows of such a copy,
wherever the scheduler moved them, and puts one row in their place; the
lifter writes it as the call of an inline function.  A copy whose values
the code reads elsewhere too, or that reaches its table otherwise, is
left as it is.

## A structure of two halfwords

A structure smaller than a doubleword, whose alignment is below a
word's, is kept in memory and handed over as a word:

| Source | Code |
|---|---|
| copied from an object the compiler knows to be aligned on 4 | `lwz`, a store in the frame nothing reads, `rldimi` in the argument's register after `li ...,0` |
| copied from another object, or built from its halves | two `sth` in the frame, `lwz`, `rldimi` |
| a parameter of the type | `stw` in its home, two `lhz` |

An argument the code splits with `rlwinm rX,rN,16,16,31` before it
stores both halves is an `unsigned int`: the caller extends a narrower
one, and its upper half says nothing.

### In the lifter

The word handed over is written as a local of the structure, which the
code copies or fills ([`ppu_lift.with_halves`](../tools/ppu_lift.py)).

## An element of an array member

A function that adds a sign-extended 32-bit index to a base - `extsw`
of the scaled index, then `add` or an indexed load or store - and keeps
a displacement in the access reads or writes the element of an array
that is a member of a structure, or of a global object.  GCC computes
the address of such an element in 64 bits: the base, the index extended
to 64 bits, and the displacement.  For a pointer plus an integer it
computes the sum on 32 bits, the width of a pointer, and extends it
again (`clrldi`), which the disc does not do.

### What differs

The leaf at `0x495010` stores `0x2ffff` at `p0 + (long)(p1 * 4)`:
`rlwinm`, `lis`, `extsw`, `ori`, `stwx`.  `p0[p1] = 0x2ffff` with
`p0` an `unsigned int *` gives `add` and `clrldi`, then `stw`; the same
store to `p0->a[p1]`, `a` an array member of the structure `p0` points
to, reproduces the 24 bytes at `-O2 -frename-registers`.

GCC splits the offset of a member in two: the part that is a multiple of
16 goes with the index, inside the extension, and the rest stays in the
displacement.  The array at offset `0xc`, indexed by `p1 + 12`, gives
`base + (long)(p1 * 4 + 48) + 12` (`0x5BB2B8`); an array at `0x230` of
the structure a loaded pointer points to, indexed by `p1`, gives
`base + (long)(p1 * 4 + 560)` with no displacement (`0x4664E8`).  A
displacement of 16 or more takes two members: `0x662C50` reads
`base + (long)(p1 * 4 + 16) + 20`, which the array at 8 of a structure
at 12, indexed by `p1 + 4`, reproduces, and one member at 20 does not.
For a global, the array is a member of the global object, declared as
the structure: GCC then adds the index first and the base second, as
`0x35EB18` does; through a pointer cast to the structure it adds them in
the other order.  `0x7B418` keeps `0xd80` as the displacement beside
`(long)(p0 * 4)`, which no member gives; it is not reproduced.

### In the lifter

`ppu_lift.index_access` writes an access at a sign-extended index as
the element of an array member, `((struct {fn}_a0 *)base)->a[i + k]`,
and `ppu_lift.index_layout` chooses the offsets that give the disc's
split.  The chain's control reaches the same element through a pointer:
the base as a byte pointer plus the array's offset, cast to a pointer to
the element and indexed, `((T *)((char *)base + 0xc))[i]`.  The gate
refuses it on each of the 55 functions the lifter writes so.  The
array's address plus the index, `(0 + s->a)[i]`, is no such control: it
gives the disc's bytes for 15 of them, the array decayed to its first
element keeping the element's form.

An index the code only extends, with neither scale nor constant, is an
unsigned value converted to `int`: GCC knows that an `int` argument is
extended already and does not extend it again.  The leaf at `0x2F9AF8`
extends its argument and reads the byte at 8 of a global plus it; an
`unsigned int` argument converted to `int` as the index reproduces it,
and an `int` one does not extend.

## The functions of a file one after the other

At `-O2` the compiler reads a C file whole before it compiles any of its
functions (`-funit-at-a-time`), and learns from a routine's code what it
does: that it only reads memory, for one.  It then treats a call to the
routine as a read: a load after the call may move before it, and a call
whose value is not used is dropped.  `-fno-unit-at-a-time` compiles the
functions one after the other, in the order the file defines them, and
a call is only what the routine's declaration says.  The C++ front end
of the compiler always reads a file whole (`cp/lex.c` sets the mode), so
the option changes only the C files.

### What differs

`0x1026E0` calls `0x102600`, a routine of its own file that returns a
pointer it reads from its argument's object, then reads the word at
`0x10` of its own argument.  Its chain, which declares the routine
hidden, matches the 116 bytes: the load comes after the `bl`.  The two
functions in one file at `-O2 -frename-registers` move the load before
the call, and the comparison fails at the first instruction; with
`-fno-unit-at-a-time` added the file matches.  `0x15D3F0` calls the
routine `0x15D138`, which returns a word of its argument's object, and
does not use the value: in one file the call is dropped and the function
is 52 bytes long, and with the option it keeps the call and its 96
bytes.

| Run | Flags | Result |
|---|---|---|
| every accepted C file of several functions (548 files, 1,132 functions) | its own, plus `-fno-unit-at-a-time` | 1,132 match |
| the files of several functions the composer drafted (22) | the sets of their chains | 2 match every function |
| the same files | the same sets, plus `-fno-unit-at-a-time` | 11 match every function |

The option loses none of the accepted files and none of the drafted
ones, and nine files match only with it.  Whether the build gave it to
each C file is not known; a file of one function does not show it.

### In the units

[`unit_bodies.py`](../tools/unit_bodies.py) drafts each group with the
sets of its chains, then with each of them plus `-fno-unit-at-a-time`
(`ppu_lift.NO_UNIT`), and keeps the option only for a file that matches
with it and not without: its control is the same file without the
option, which the gate refuses.

## The routine of a C++ file's objects

A C++ file that defines objects with a constructor has a routine that
constructs them when its two arguments are 1 and 0xFFFF - initialise, at
the default priority - and a function that runs it at start-up with
those values.  When the objects have a destructor too, a second function
runs the routine with 0 and 0xFFFF, and the routine destroys them then:
the disc's routines of that kind test their first argument against 1,
then against 0.

### What differs

`0x334F88` constructs the object at `0x101EFA60` with two calls and
destroys it with a third.  Written as its branches show it - one `if` on
`p0 == 1` whose other side tests `p0 == 0` - the routine gives another
layout of its blocks and other condition fields.  Written as two tests
one after the other, `p0 == 1 && p1 == 0xFFFF` and then
`p0 == 0 && p1 == 0xFFFF`, it gives the disc's 168 bytes: the compiler
knows that the second test fails when the first one held, and jumps past
it.

The calls hand over the object's address and a member's address as
doublewords: the disc extends none of them, and declared as pointers
they are each zero-extended with `clrldi` before the call.  The first
call leaves `r4` and `r5` as they were - the routine's second argument,
and the 0 the code builds 0xFFFF from - and its callee takes one
argument, not the three the registers would suggest.

### In the lifter

[`ppu_branch.sequential`](../tools/ppu_branch.py) writes an `if` whose
side for a parameter equal to a constant is followed only by a test of
the same parameter against another constant as the two tests one after
the other, and the variant comes before the one that writes the `if`.
The wide mode `every` ([`ppu_lift.offset_modes`](../tools/ppu_lift.py))
hands every global a call receives as a doubleword, where the first wide
mode hands only the sums of a global and a constant; it is tried when a
call receives both.  And the sets of arities with fewer arguments are
tried beside the first sets, not after every plan of the first: the
variants of a function stop at 400, and the plans of the first sets
alone often reach that limit.

| Run | Lifter | Result |
|---|---|---|
| 800 accepted functions of several paths, each with the variant it was promoted with | the published one | 649 give that variant again |
| the same functions | with the three changes | 647 give it again |
| the 128 routines of that kind no file claims | the published one | 6 match |
| the same routines | with the three changes | 13 match |

Of the 13, 8 name an address outside the writable data segment, and the
chain sets them aside: 7 hand over a small value a TOC entry holds, such
as 0x3420, and one reads the read-only data segment.

### Arguments on the stack

31 of the other routines construct their object with one call of more
than eight arguments, up to 31: the routine sets the eight registers and
stores the others in the parameter area of the call, a doubleword each
from `0x70(r1)` up ([ABI.md](ABI.md), a routine's arity).  The lifter
read those stores as locals the call did not use; it now reads them as
the call's arguments, and the 31 routines match.  Of the accepted
functions, the change can touch only a call that sets `r10` after a
store at `0x70(r1)`: 12 have one, and the published lifter and the
changed one give the promoted variant of the same 4 of them.

## The classes above a class

The inline destructors of the classes above a class are part of its own
destructor, and each stores the vtable pointer of its class before it
goes on with the next one up.  The compiler drops most of these stores,
and the ones it leaves say where the class sits.  Measured with a chain
of five classes, each with an inline destructor and a method defined in
the file:

| Classes above | Stores left at the start of the object |
|---|---|
| one: the root | the root's |
| two | the root's |
| three | the parent's, then the root's through `clrldi` |
| four | the parent's, then the root's through `clrldi` |

So of two pointers, the one that is not the root's belongs to the class
directly above, and to no other: the class itself and those between its
parent and the root leave nothing.  On the disc, 1,192 vtables start
with two destructors; the code of 1,122 is read, and 521 of them store
two pointers of other classes.  In all 521, the destructors of the class
the rule gives as the parent store the same root's pointer.

`classes.h` declared 25 classes with two classes of their own above
them, one of which stood for a class of the disc.  Declared below that
class, they leave the accepted files below them byte-exact.

### The key function's file

A class whose destructor is inline has its vtable and its destructors
emitted by the file that defines its key function, its first virtual
method that is not inline.  A C file that holds that method alone gives
its bytes and not the destructors'; the same body as a method of the
class gives all three functions.  The parameter that points to the
object becomes `this`; C++ asks for a cast where C converts a pointer to
another type or to an integer, and the casts change no instruction.

### Members

A member whose class has a destructor is destroyed by the destructor of
the class that holds it, the last member first, before the base's part:

* one whose destructor is inline leaves a store of its class's vtable
  pointer at the member's offset;
* one whose destructor is not leaves a call with the member's address,
  and the class's own store at the start of the object is then kept: the
  routine called may read it.

The pointer stored for a member is the root's of its class, as above:
the registers tell how many classes lie below it, and whether they have
a key function in another file.  Where members of one class follow each
other at a stride and one comes sooner, the member before it holds it:
the two are written in that order only when they are declared so.

## Code the compiler does not write

Three forms recur in the disc's open functions that the compiler never
writes, whatever the source, and that no accepted body has.

| Form | What the compiler writes | Open functions |
|---|---|---|
| a `cmpdi` or `cmpldi` on a word just loaded with `lwz`, or on `r3` after a call | `cmpwi`, and `rldicl` where the value is used on 64 bits | 1,266 |
| a float operation in double on single values - `fsub` of two values loaded with `lfs`, and the result stored with `stfs` and no `frsp` | `fsubs` for a float, and `frsp` before a double is stored as a float | 1,124 |
| a pointer parameter the code reads through and hands to a call unchanged, in its own register or copied with `mr`, and no `clrldi` of it | `clrldi` at the call, or where it keeps the parameter | 555 |

The first was measured with pointer, integer, `unsigned long long` and
`register` sources, in C and C++, with each of the lifter's twenty flag
sets, and with the compiler built from the published sources of the SDK
2.8.0 generation: always `cmpwi`.  A `cmpdi` on a parameter is the
compiler's: it compares the parameter it has promoted, as for
`char *p; if (p != 0)`.  The second was measured on the clamp at
`0x293A98` - two `fsel` on `fsub` between `lfs` values, stored with
`stfs` - written with `?:`, with inline functions of doubles, with
templates and with casts to `double`, in C and C++, with both compilers:
always `fsubs`, or a double result and `frsp`.  The third was measured
with the parameter read through before the call, after it, or both, and
written to: the compiler extends it again unless it only passes it on.
289 functions have the first and the third forms, and 10 the first two.

They are not confined to one range of addresses: 543 of the third form
lie in `0x4C0CF8` .. `0x7DE27C`, but 864 of the second lie below it.
And a file with them holds functions the
compiler matches: `0x293A98` is reached by a jump from `0x293AB8` - the
call of a routine of the same file - and the compiler matches
`0x293AB8`.  A function of such a file matches when both compilers
write it alike.

### In the lifter

The range `0x4C0CF8` .. `0x7DE27C` holds 1,030 functions of the first
form.  Lifted apart from them, its 1,587 functions with no branch and
no `cmpdi` give 331 matches, and the 1,638 with branches that the
branch lifter reads give 38.
