# Recovering local callers, loops and vector operations

The tools below take a private listing produced by
[`ppu_disasm.py`](../tools/ppu_disasm.py) through
[`lift_bodies.py`](../tools/lift_bodies.py). Each key is a hexadecimal
start address and each value is an ordered list of word and text pairs.
The words must agree with the supplied ELF. Keep the listing and the
generated reports outside the repository. Set `RAC6_DISC_ELF` and
`RAC6_CELL` as in [GATES.md](GATES.md).

## Extending a unit

```sh
python tools/extend_unit.py unit_276CE8.cpp --listing work/lift/disasm.json \
    --work work/extend --max-bytes 200 --forms 52
python tools/verify_bodies.py --disc-only --src work/extend/drafts --tsv work/extend/gate.tsv
```

Use a fresh directory. Already claimed functions are excluded. A C++
unit is read as the C of the same statements, and its draft is written
in C++ again. To
replay the measurement on the 24-member input, supply `--src` with the
`src/text` directory of the [input revision](https://github.com/llesieur99/rac6-totd-decomp/tree/a2a756db80b3a76560b49b49ace8a16bf569f67f/src/text)
and use the same private listing. The limits in this example select
short callers and at most 52 distinct initial C forms per caller.
The unit's existing flags are retained. The compiler sees the actual
definitions, even when retrying a smaller translation unit after a
compile failure. A declaration with hidden visibility can establish
local binding yet still leave an extra conversion in the caller.

The measurement identified 110 short call sites in distinct unclaimed
functions reaching `0x276D48`. Six functions also needed a different
local routine. Of the other 104, 83 supplied a compilable form in this
search. The initial comparison found 13 candidates. Two more matched
after forwarding a pointer. The draft combined 13 with the original
24, and all 37 sections matched. The other two had competing integer
and pointer declarations for the first argument to `sub_24F208`.
The reviewed unit used a common pointer view and matched all 39
sections, 3,820 bytes on disc, each of the original sections at its
address and extent. Its functions are now part of
[`unit_276CE8.cpp`](../src/text/unit_276CE8.cpp).

| Private output | Interpretation |
|---|---|
| `candidates.json` | Object comparisons, including any successful retry. |
| `drafts/` | Combined C source when at least one caller can be joined safely. |
| `review.json` | Callers needing a prototype, ownership or data-placement decision. |
| `rejected.json` | Inputs unavailable to this screen, with their reason. |
| `evidence.json`, `views.h` | Observations and proposed C prefixes from distinct callers. |
| `deltas.json` | Initial differences and the result of a targeted retry, if any. |

A draft cannot add a package placement or change ownership of a range.
Unresolved local calls, new TOC data and conflicting declarations require
separate review. Run the full gate after reconciling types and before
replacing any accepted file. Even the original definitions can change
code when compiled with another function.

### How the retry works

[`ppu_callers.py`](../tools/ppu_callers.py) follows direct call results
through zero extension, constant offsets and field accesses. It groups
observations by distinct caller, suppresses overlapping, misaligned or
incompatible views and requires two independent dereferences before
suggesting a pointer field. A proposed layout covers only the observed
prefix. The indexed lookup's result is accessed at offset `0x40` by
86 callers. Three callers load a doubleword at `0x48`. The float store
at `0x60` is visible directly in `0x277130`.

[`ppu_refine.py`](../tools/ppu_refine.py) ranks candidates using the
length difference and the differing words under the screen's relocation
rules. For `0x277DA0` and `0x277E28`, the only difference was sign
extension in place of a register copy. The lookup returns a pointer.
Both callers pass that result unchanged as argument three of
`sub_250E88`. The retry carries the pointer through the local variable
and the receiving prototype. Neither the compiler output nor the
comparison rules are edited. The integer control first differs at byte
62 in each wrapper. Moving the callee also fails both. Moving the
shared field changes 13 sections. Removing register renaming changes
all 39, and restoring strict aliasing changes three.

## Nested searches and library forms

```sh
python tools/lift_idioms.py --listing work/lift/disasm.json --work work/forms
python tools/verify_bodies.py --disc-only unit_276CE8.cpp sub_6928D0.cpp unit_CC460.cpp
python tools/verify_bodies.py sub_81E8D8.c sub_81F0A0.c sub_828840.c \
    sub_828498.c sub_82E4B0.c sub_830650.c
```

[`lift_idioms.py`](../tools/lift_idioms.py) normally selects unclaimed
functions. Repeat `--address HEX` to replay specific entries. Structural
families propose C independently of a function's address. The compiler
screen writes `candidates.json` and `retries.json`. These are hypotheses
for review. Verify linked sections, layout, and negative controls as
described in [GATES.md](GATES.md).

The nested character scans distinguish a hit that advances the outer
cursor from a hit that exits both loops. Returning a length or a pointer
distinguishes the latter two behaviours. The labels below describe C
semantics. They do not establish a library vendor or an original name.
The bounded searches at `0x6928D0` and `0xCC460` have a peeled first
comparison, a counted back edge, a shared success exit and a separate
failure result. They read words and doublewords respectively.

| Behaviour | Disc | Package | Linked bytes per placement |
|---|---|---|---:|
| `strcspn` | `0x81E8D8` | `0x84A000` | 128 |
| `strpbrk` | `0x81F0A0` | `0x84A7C8` | 120 |
| `strspn` | `0x828840` | `0x853D40` | 128 |
| Sixteen hexadecimal digits | `0x828498` | `0x853998` | 72 |
| Quotient and remainder | `0x82E4B0` | `0x8599B0` | 32 |
| Quotient and remainder | `0x830650` | `0x85BB50` | 32 |

The first four complete sections occur once in the package. Each
division body occurs twice. For the first pair the window from 400 bytes
before the entry to 80 bytes after it is identical and unique in both
executables. For the second pair the window starts 656 bytes before the
entry and ends 32 bytes after it. Each descriptor and the succeeding
boundary agree. Only the two 32-byte sections count. In each function,
the division matches with the C remainder operator but the multiply
differs. The screen tries subtracting the product of the saved quotient
and divisor only when the measured instructions support this alternative.
The operator form fails the linked comparison in both editions.

## AltiVec

```sh
python tools/verify_bodies.py --disc-only sub_48E598.cpp sub_48E878.cpp sub_4A8038.cpp
```

The straight-line lifter tracks vector words through bitwise operations,
selection, modular word addition, word splats, floating-point addition,
subtraction, minimum, maximum, multiply-add and negative multiply-subtract.
A self-XOR yields zero without a prior definition. Equal-size vector
casts preserve the bits. The qualified compiler emitted each requested
operation on synthetic inputs.

The separate loop recogniser handles a strided fill from a vector
argument or an aligned TOC source. The vector argument occupies two
integer parameter slots. The clear recogniser requires a contiguous
aligned run and a disjoint flag, both in writable storage. Controls
change the stride, flag, slots and referenced addresses as applicable.

### Vector comparisons and scans

[`ppu_lift.py`](../tools/ppu_lift.py) keeps the full lane mask and the
scalar CR6 test as separate values. The record form writes CR6 and
leaves CR0 available. LT indicates all lanes matched and EQ indicates
none matched. Inverting a branch changes the sense of that test. It
must not exchange the floating operands or substitute the opposite
relation, since unordered lanes matter. The same distinction applies
to extraction of a single condition bit.

The supported comparisons are floating equality, greater-than and
greater-or-equal, and unsigned word equality and greater-than. Synthetic
mask, all-lanes and no-lanes probes reproduce the corresponding
operations and selected condition bits with the qualified compiler.

[`ppu_predicates.py`](../tools/ppu_predicates.py) checks the data flow
of each affine expression before proposing a typed form. The three
products must use lanes zero through two of the same point and the
four coefficient vectors must be consecutive. The threshold is zero
or the negative of lane three. A second output is accepted only if the
failure path writes zero and the success path tests the positive lane.
The two-point scan takes the maximum across the points for each block
before taking the minimum across the blocks.

At [`0x4AE528`](../src/text/sub_4AE528.c) and
[`0x59CFD8`](../src/text/sub_59CFD8.c) the PPU keeps just the low bit
of the result. An explicit comparison with zero returned as an unsigned
byte reproduces both bodies. An unsigned halfword works as well, so the
original return type remains uncertain. No direct caller was identified.
A C `_Bool` instead sign-extends the low word at offsets 128 and 136,
respectively. Returning the raw intrinsic result changes both lengths.

The table scans use two views of one block. Bit zero of its final word
at record offset 124 stops a failed search. Test the current record
before advancing by 256 bytes. The key scans instead compare four
unsigned words for equality and set a flag in the corresponding object.
The input may arrive in a vector register, as two doublewords or as
four words. Each key scan requires the measured non-strict aliasing
profile. The typed prefixes are in [vector_blocks.h](../src/text/vector_blocks.h)
and [vector_keys.h](../src/text/vector_keys.h).

To replay accepted forms, supply the private listing, compiler and
disc ELF as above, in a fresh work directory.

```sh
python tools/lift_idioms.py --listing work/lift/disasm.json --work work/predicates \
    --address 4AE528 --address 59CFD8 --address 59D4D0 --address 59D568 \
    --address 59A7F0 --address 59AB48 --address 59A628 --address 59A978 \
    --address 6178D8 --address 599F98 --address 5B4F68 --address 5B59B8 --address 5B5A40
python tools/verify_bodies.py --disc-only sub_4AE528.c sub_59CFD8.c sub_59D4D0.c \
    sub_59D568.cpp sub_59A7F0.c sub_59AB48.c sub_59A628.cpp sub_59A978.cpp \
    sub_6178D8.cpp sub_599F98.cpp sub_5B4F68.cpp sub_5B59B8.cpp sub_5B5A40.cpp sub_443990.cpp
```

Negative controls change the comparison selector, a splat lane, the
sentinel offset, the second output or the object flag as applicable.
Each routine also fails without register renaming. Moving a TOC slot
or changing the address it holds fails each table reference. Only the
disc placements are claimed.

### Loop tests on the old value

When the bottom test of a single-latch loop uses a value that is about
to change, [`ppu_branch.py`](../tools/ppu_branch.py) can save its truth
value before the updates and use that local for the back edge. Such a
test must not be folded into a loop entry guard. Preserve the identity
of loads when substituting loop variables. If an intervening write
makes a repeated memory read unsafe, require a saved local or reject
the form.

[`0x443990`](../src/text/sub_443990.cpp) compares the current byte offset
with 16 before advancing by four. The two calls in its loop therefore
run five times each. Reversing the test and increment fails the byte
comparison. [`0x192648`](../nonmatching/text/sub_192648.c) still requires
its own local callee to be recovered.

### The closest variant, a step at a time

Some things of the source leave their mark on the schedule alone: the
order of assignments that do not depend on each other, the signedness of
a number the code only hands on, a sum written as an element of an
array.  All their combinations are too many to screen.
[`ppu_near.py`](../tools/ppu_near.py) takes the variant whose code is the
closest to the disc's, writes each code one change away from it, and goes
on from the closest of those while a change brings it closer.  The
changes say the same thing in another way: an assignment moves only past
those it does not depend on, a type changes for one of the same size.

`lift_bodies.py lift --near` runs it for the functions none of whose
variants matches.  An exact code is then screened with each set of flags,
in the usual order, so that its controls say as much as another's.  Of
the 614 bodies added on 22 December 2026, 254 come from this search; 168
of them move an assignment, and 48 change a type.

```sh
python tools/lift_bodies.py lift --work work/lift --todo work/todo.tsv \
    --disc work/disc/EBOOT.elf --cell "$RAC6_CELL" --near --address 0x1F600
```

### The tests of a loop, made before it

GCC copies every test a round starts with to the way into the loop, and
its last passes copy more of the round.  Read as they are, the copies are
an `if` around a loop that is entered in the middle of a round.

* [`ppu_copies.py`](../tools/ppu_copies.py) finds a copy whose
  instructions are the loop's, one after the other, in other registers,
  and sends what reaches it into the loop.
* [`ppu_entries.py`](../tools/ppu_entries.py) finds the copies the
  scheduler mixed with other code - the start of a count, an address.
  It compares what the two tests compute, not their instructions, with
  the values the first round starts from in place of the loop's
  registers.

A loop read this way is `while (p && p->key != k) p = p->next;` again.
The compiler also keeps an address that goes on at each round where the
source has an index; `ppu_near.indexed` writes the index back, and
`ppu_near.counted` writes a loop that counts up from zero as a `for`.

### What the instructions tell of the types

* **Two zeros at once.**  GCC holds one register for each constant and
  type.  Where two registers hold 0 together, one is a float's: the
  fields it is stored to are floats, though the code reads none of them
  ([`ppu_zeros.py`](../tools/ppu_zeros.py)).
* **A signed byte.**  The PowerPC has no load that extends a byte's sign.
  A byte the code only uses through `extsb` is a `signed char`, and a
  test of it is a test of the extended value
  ([`ppu_signed.py`](../tools/ppu_signed.py)).
* **An element of an array.**  A sum of an index, a size and a constant
  is computed in the order it is written in, and in the compiler's order
  when it is written as an element
  ([`ppu_elements.py`](../tools/ppu_elements.py)).  The constant may be
  the array's place, the member's, or a number of elements: each reading
  is a variant.
* **A routine that only reads.**  With `-funit-at-a-time`, which `-O2`
  turns on, GCC finds that a routine without a loop, that stores nothing
  and calls only such routines of its file, is *pure* or *constant*.  Its
  callers test its result as a whole register (`cmpdi`), keep across the
  call what they loaded before it, and drop a call whose result they do
  not use.  [`ppu_pure.py`](../tools/ppu_pure.py) reads the same from the
  disc's code; the lifter declares the callee so while the caller is
  lifted alone, and the published file holds the routine itself.

### The types the functions of a file agree on

Each function is lifted alone, and a register it only hands on shows no
type.  Put in one file, two functions that see one parameter as an
integer and as a pointer give a conversion the disc does not have.
[`unit_bodies.py`](../tools/unit_bodies.py) settles them before it
writes a file:

* a parameter a function only hands on takes the type of the routine's,
  through as many functions as it goes (`kin`), and a result returned as
  it came takes the routine's result (`results_passed`);
* two names of one structure become one (`one_structure`, `one_result`);
* a parameter that receives the addresses of locals of several types is
  a `void *`, which costs no conversion (`untyped`).

The gate decides: the whole file is compiled, linked and compared, each
function at its address.

### A structure copied whole

GCC 4.1.1 copies a structure of 12 to 64 bytes in place: four loads, their
four stores, and again, by words, or by doublewords when the structure is
aligned on 8 bytes.  Read one member at a time, the same words are
scheduled in another way.  `tools/ppu_blocks.py` finds the runs of three
words or more that go from one object to another in order, and writes each
as one assignment; the members it covers become one member of a structure
type.  A script's setter reads `r0->f_b9c = r3->f_0;`, with 56 bytes behind
it, where the lifter wrote fourteen assignments.

### A switch

A `switch` of a few cases is a tree of comparisons, all made before the
first way out.  The lifter reads it as nested `if`s, whose tests each wait
for the jump of the one before.  `tools/ppu_switch.py` collects the tests
of one value that follow each other, with any comparison, and works out
which constants reach each part of the code: those are the cases, and what
all the other values reach is the default.  Tests of a single constant
stay an `if`.

### A jump table

A `switch` of many close values is a table.  The code checks the value
against the last one, loads the table's address from the TOC, adds the entry
to it and jumps; the table follows the jump, one word a value, each the
distance from the table to the code of its case.  `tools/ppu_tables.py`
writes the function again without it: one test and one branch for each piece
of code the table reaches, then a branch to the default.  The lifter reads
that as any other function, the tests become a `switch` again, and each case
is given all the values the table sends to it.  The tests of a table have one
way to be written only, where another `if` has two.  The header's `Slot` line
gives the TOC entry of the table's address, which the gate checks as the
others.  A table whose address is in the TOC of the file itself is not read.

### A result nothing reads

A call whose result the code ignores does not say whether the routine
returns one, but the compiler schedules the two calls differently.
`tools/ppu_returns.py` asks the rest of the program: another caller reads
the result, or the routine's own code writes it last, or the routine keeps
its first argument in `r3` to the end.  The variants are written with
`void` first, then with the type the program shows
([COMPILER.md](COMPILER.md#an-ignored-result)).

### A place where paths meet

Two paths reach one block with different values in a register, and the
block reads it: an argument changed on one of them, a pointer read again
after a call.  Where the lifter found no other way to write such a function,
`ppu_branch.Function(joining=True)` gives the register a variable: each path
sets it, and what follows is lifted once, from the variables, not from the
values of each path.  A word both paths read last before they meet, from the
same place, is read again after they meet instead.

The code reads a joined variable as a pointer, an integer or a truth value,
and the lifter declares it as what it does with it.  Several forms of one
code follow, each a variant of its own
([COMPILER.md](COMPILER.md#an-argument-changed-on-the-way)): the argument
itself instead of a copy of it, a constant subtracted, a sum held in a
variable, words read as `int`.

### Loops

A loop may be left from several places, hold another loop, and read its
bounds or its elements through an index, `p0->a[i]`.  A loop with an exit
before its last test has its first tests copied before it, and
`tools/ppu_copies.py` and `tools/ppu_entries.py` put them back.
