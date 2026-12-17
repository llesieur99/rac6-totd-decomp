# Recovering local callers, loops and vector operations

The tools below take a private listing produced by
[`ppu_disasm.py`](../tools/ppu_disasm.py) through
[`lift_bodies.py`](../tools/lift_bodies.py). Each key is a hexadecimal
start address and each value is an ordered list of word and text pairs.
The words must agree with the supplied ELF. Keep the listing and the
generated reports outside the repository. Set `RAC6_DISC_ELF` and
`RAC6_CELL` as in [GATES.md](GATES.md).

## Extending a C unit

```sh
python tools/extend_unit.py unit_276D48.c --listing work/lift/disasm.json \
    --work work/extend --max-bytes 200 --forms 52
python tools/verify_bodies.py --disc-only --src work/extend/drafts --tsv work/extend/gate.tsv
```

Use a fresh directory. Already claimed functions are excluded. To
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
The [reviewed unit](../src/text/unit_276D48.c) uses a common pointer
view and matches all 39 sections, 3,820 bytes on disc. Each of the
original sections retains its address and extent.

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
python tools/verify_bodies.py --disc-only unit_276D48.c sub_6928D0.c sub_CC460.c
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
python tools/verify_bodies.py --disc-only sub_48E598.c sub_48E878.c sub_4A8038.c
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
Two vector comparisons remain [uncredited](../nonmatching/README.md)
because the final boolean conversion differs. Arbitrary nested loops
and vector predicates still require review.
