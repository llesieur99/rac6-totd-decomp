# The target

**Date:** 2026-12-08

The target of the project is the USA retail **disc**, `BCUS98127` version
02.00 (Greatest Hits).  The USA digital **package**, `NPUA80965` version
01.00, was the project's first target; it is kept as the **second build**.
Nothing measured on it is withdrawn: its numbers stay the package's, and
every accepted body is now verified in both builds.

The pinned identities of the two builds are in
[`config/target.json`](../config/target.json): the target at the top level,
the package under `package`.

## The two builds

| | the disc (the target) | the package (the second build) |
|---|---|---|
| title id | `BCUS98127`, v02.00 | `NPUA80965`, v01.00 |
| the executable | 10,925,832 bytes, disc SELF, key revision `0x0001` | 11,161,440 bytes, NPDRM SELF, key revision `0x001C` |
| the rebuilt ELF | 10,923,400 bytes | 11,158,696 bytes |
| the entry point | `0x859418` | `0x874050` |
| the text segment | 8,570,696 bytes | 8,746,720 bytes |
| the module descriptor | 23,908 functions, 1,758 link units | 24,069 functions, 1,748 link units |
| the TOC bases | `0x88FF38`, `0x89FF20`, `0x8AFE5C` | `0x8AB078`, `0x8BB068`, `0x8CB064` |
| the official procedure descriptor | 8,182 procedures | 8,153 procedures |
| the TOC-adjusting stubs | 1,039, from `0x10200` to `0x14350` | 1,037, from `0x10200` to `0x14330` |
| the globals at the first TOC base | 120 slots, 15,870 sites, 9,034 functions | 121 slots, 17,789 sites, 8,732 functions |
| the compiler stamps | 24 x `$Rev: 1826 $`, 8 x `$Rev: 1830 $` | the same |
| the published catalogue | 22,134 addresses | 22,212 addresses |

The two builds come from the same compilers - the stamps are the same - and
from mostly the same sources.  How much of the code they share is measured
below.

## The catalogue of the disc

[`config/functions.tsv`](../config/functions.tsv) is the disc's catalogue.
The package's is kept, unchanged, as
[`config/functions-npua80965.tsv`](../config/functions-npua80965.tsv).

The disc's catalogue is built with the recipe the package's was built
with, and the recipe is checked first: run again on the package, it gives
the published package catalogue **byte for byte**.

```sh
python tools/ppu_bounds.py opd       work/disc/EBOOT.elf --out work/disc/opd.tsv
python tools/ppu_bounds.py catalogue work/disc/EBOOT.elf --extra work/disc/opd.tsv \
    --out work/disc/merged.tsv
```

The published table is the merged catalogue restricted to the addresses
the module descriptor confirms, with the evidence column described in
[CATALOGUE.md](CATALOGUE.md).

| Set | the disc | the package |
|---|---|---|
| module descriptor (the truth) | 23,908 | 24,069 |
| official procedure descriptor | 8,182 | 8,153 |
| flow bounds | 21,594 | 21,728 |
| the merged catalogue | 27,924 | 28,640 |
| **the published catalogue** | **22,134** | **22,212** |
| of which more than one method | 13,163 | 13,522 |

The methods measured against the disc's descriptor
(`python tools/ppu_bounds.py evaluate work/disc/EBOOT.elf --truth <file>`):

| method | found | correct | false | missed | precision | recall |
|---|---|---|---|---|---|---|
| prologue scan | 13,748 | 10,450 | 3,298 | 13,458 | 76.0 % | 43.7 % |
| call scan | 11,035 | 8,581 | 2,454 | 15,327 | 77.8 % | 35.9 % |
| prologue + call | 4,448 | 4,446 | 2 | 19,462 | **100.0 %** | 18.6 % |
| prologue \| call | 20,335 | 14,585 | 5,750 | 9,323 | 71.7 % | 61.0 % |
| **flow bounds** | 21,594 | 19,219 | 2,375 | 4,689 | 89.0 % | **80.4 %** |

The methods behave on the disc as they do on the package.

### The functions only the descriptor names

1,774 of the descriptor's addresses are found by no method, so the
published catalogue does not hold them.  They are functions all the
same, and 1,663 of them fall inside the extent the catalogue gives the
function before them - 643 extents that run over one function or more:
an accessor and the empty function after it, a run of empty functions
each followed by its alignment `nop`.  A body of such an extent cannot
match, because no source writes two functions as one.
[`tools/todo.py`](../tools/todo.py) therefore sizes every function up to
the next start of the catalogue **or of the descriptor** - or the first
TOC-adjusting stub the linker put after it, which six extents ran over
(docs/ABI.md, the stub groups) - and lists the descriptor's other
functions with the rest: the extent of a claim is still the one its
gate compares, byte for byte.

## How the package's work carries over

### The functions of the two builds, paired

A function of one build is paired with its counterpart in the other in
five passes, each recorded with the pair:

1. its instructions, with the displacement of the `b` / `bl` branches
   masked, occur exactly once in each build;
2. a body repeated several times in each build, as many times in both, is
   paired in address order;
3. between two consecutive pairs of the first passes, the functions that
   remain are paired in order when both gaps hold as many and their sizes
   agree;
4. the immediates of the instructions are masked as well (data addresses,
   TOC displacements, constants), and a shape unique in each build, in
   order with the pairs around it, is paired;
5. the calls of a paired function, at the same instruction in the two
   bodies, pair their targets.

Of the package's 21,728 functions (flow bounds), **5,243** are paired, and
**2,598** of them carry the same instructions apart from the call
displacements.  The pairing is very uneven:

| the part of the text segment | functions | paired | the same instructions |
|---|---|---|---|
| below `0x700000` | 18,131 | 1,836 | 1,008 |
| from `0x700000` | 3,597 | 3,407 | 1,590 |

The upper part, where 33 of the 34 bodies accepted at the change of
target live, carries over
almost entirely.  The lower part differs between the two releases beyond
addresses and constants, and most of it has no identified counterpart yet.
The pairing is a private analysis; what it gives the repository is the
table below.

### The accepted bodies, in both builds

Every file of [`src/text/`](../src/text/) was run through the body gate
**at its address in each build**, with the claim of its header taken as
written - the same source, the same flags - and the callees at their
addresses in the build under test.  The disc address of a callee is read
from the disc's own body, at the instruction where the package's body
calls it.

| | the package | the disc |
|---|---|---|
| byte-exact | **34 of 34** | **34 of 34** |

The gate tells the cases apart: the same source at the disc's address
**fails** with the callee left at its package address, and **fails** at
the wrong optimisation level; with the claim as written, it matches.

The headers of the 34 files now give the disc's address as the
`Address`, the package's as `Package`, and each callee in both builds.

### The table of addresses

[`config/package-to-disc.tsv`](../config/package-to-disc.tsv) gives the
disc address of each listed function or global:

| column | meaning |
|---|---|
| `package` | the address in the package's build |
| `disc` | the address in the disc's build, or `-` when no counterpart is identified |
| `alias` | the alias the sources use, or `-` |
| `role` | `accepted`, `callee`, `parked`, `parked-member`, `parked-callee`, `global` |
| `evidence` | see below |

| evidence | meaning | rows |
|---|---|---|
| `body-gate` | the accepted source matches at both addresses | 772 |
| `toc-entry` | a global addressed through the verified TOC entries of a paired function | 5 |
| `call-site` | the callee of a body that matches in both builds, read at the same instruction | 101 (82 callees of the bodies written from source forms or by the lifter, 19 of the other bodies) |
| `masked-identical` | the same instructions apart from the call displacements, paired uniquely or in order | 22 |
| `shape` | the same instructions apart from the immediates, unique in each build | 1 |
| `order` | paired by position between two pairs; the bodies differ | 14 |
| `none` | no counterpart identified | 50 |

For a body with one global loaded through the TOC, the two descriptor
entries give the TOC bases. The displacement identifies the slot and the
slot contains the global address. The search can ignore the displacement
while identifying a unique body. The subsequent link checks that displacement,
every other instruction and the bytes of the TOC entry. For example:

```sh
python tools/try_body.py src/text/sub_6F2BE0.c --find-package
```

The 166 leaves claimed on the disc only have no
package address, and no row: their headers say why the pairing does not
place them.

The `order` pairs of the parked routines are confirmed by their callers:
every wrapper whose body carries over calls, on the disc, the routine the
table pairs with its package callee (35 calls, none contradicting).

### The aliases

The aliases keep the package address they were coined on: `sub_7049B4`
is at `0x6D9344` on the disc, and stays `sub_7049B4`.  A reference symbol
that changes with the target is not a reference (rule 4 of
[AGENTS.md](../AGENTS.md)).

A **new** alias takes the disc address.  Before coining one, look the
address up in the `disc` column of
[`config/package-to-disc.tsv`](../config/package-to-disc.tsv): a function
that already has an alias keeps it, so that no function carries two names.

## What the change of target found

* **The disc's executable was taken too long.**  The first extraction read
  the package executable's size (11,161,440 bytes) at the disc's LBA; the
  file is **10,925,832 bytes**, by the image's own directory record and by
  the SELF header.  The pinned size and hash are corrected; the rebuilt ELF
  is not affected.  See [DISC.md](DISC.md).
* **`src/text/module_init.c` did not compile as published.**  Its header
  quoted the SDK's comment with its own `/*` and `*/`, which closed the
  header early.  The quotation is now plain text; the code is unchanged, and
  the file matches in both builds.
* **The family of thirty-nine is not on the disc in that form.**  No
  function of the disc opens with the shape of
  [`nonmatching/text/sub_65638.c`](../nonmatching/text/sub_65638.c), and
  the comparisons with the family's values appear together in **one**
  function, at `0x448FF8`.  The family was parked on the package as waiting
  for the compiler revision the retail used; on the disc the source itself
  looks different, and it has to be read again there.  This is an
  observation, not yet a reading.

## What the public gate found

`tools/verify_bodies.py` (2026-12-08) runs the body gate of every
accepted source from the repository, and compares the **whole** extent
each header claims; the private gate it replaces compared as many bytes
as the compiler produced.  On its first run it found:

* **two extents claimed past the body.**  `sub_7049FC` was written as 44
  bytes and `sub_813788` as 40, up to the next function of the catalogue;
  the body of each is 36 bytes, up to its return, and only those were
  compared.  The words after the return - two branches, a `nop` of
  padding - are not produced by the source.  The headers now claim the
  36 bytes; the count of bodies does not change.
* **one header with an inclusive end.**  `float_to_short_6f0250.c` gave
  its extent as `0x6CB290 .. 0x6CB2DF`; every other header ends the
  extent at the first byte after it.  It now reads `0x6CB290 .. 0x6CB2E0`.
* **two more stubs on the disc.**  The disc's stub table runs to
  `0x14350` - 1,039 stubs, two more than the package's, called 45 times
  with the TOC restore - and the count above was read with the package's
  bounds.  The gate takes each build's table up to the first function of
  its own catalogue, and since 8 December 2026 the stubs after it too
  ([ABI.md](ABI.md#the-stub-groups-and-the-import-stubs)).

## What is still the package's

The documents written before this date describe the package's build:
[STATE.md](STATE.md) up to its 2026-11-24 reconciliation, and the
measurements of [CATALOGUE.md](CATALOGUE.md), [GLOBALS.md](GLOBALS.md),
[ABI.md](ABI.md), [COMPILER.md](COMPILER.md), [NAMING.md](NAMING.md) and
[CROSS-GAME.md](CROSS-GAME.md).  Their numbers are true of the package and
stay as they are; the disc's are in this document.

## What is left on the disc

* the parked attempts: run them again at their disc addresses (the first
  difference of `sub_6efd98` is expected at `0x6CAE0C`; the wrappers of
  `sub_75F800` and `sub_769954` carry the package's instructions);
* the family of thirty-nine: read the function at `0x448FF8` and its
  neighbours;
* the link step on a second function, and the 1,758 link units of the
  disc's descriptor (the next steps of [STATE.md](STATE.md), now on the
  disc);
* the lower part of the text segment: a better pairing, or a reading of
  its own;
* the link-register measure and the comparison with *A Crack in Time*, on
  the disc's build.
