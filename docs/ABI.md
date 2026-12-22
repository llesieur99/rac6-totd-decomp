# The Cell OS Lv-2 ABI, as the code shows it

What the retail executable teaches about how the SDK's compiler lays code
out.  Every statement here was measured: either by reading the compiler's
own sources (the SDK's `gcc/config/rs6000/`) or by comparing the bytes of
a candidate with the retail ones.

## The two options that are not in the upstream GCC

The SDK adds two target options to the rs6000 backend
(`gcc/config/rs6000/lv2.opt`):

| Option | Effect |
|---|---|
| `-mno-nop-after-bl` | does not generate a `nop` after a `bl` |
| `-mno-save-restore-tocbase` | does not save or restore the TOC base (r2) |

A third one, `-mcellos-kernel`, turns both of them on and adds
`-falign-functions=1 -falign-jumps=1 -falign-labels=1 -falign-loops=1`.

The retail code keeps the `nop` after most calls **and** restores the TOC
base in some functions, so the game was built with neither option *by
default*.  Which options each *file* was built with is part of what has
to be recovered.

## The `nop` after a call depends on the callee

This is the most surprising result of the sibling project, and it holds
here too:

* a call to a function the compiler **knows** (same translation unit) is
  followed by no `nop`;
* a call to a function the compiler does **not** know is followed by a
  `nop`.

The rule is the one the PowerPC ELF ABI imposes: the caller's stack must
be 16-byte aligned when the callee starts, so a `nop` is inserted when the
callee's prologue needs it - and the compiler can only know that when the
callee is in the same translation unit.

**Consequence for the project:** the grouping of the functions into
translation units is part of what has to be recovered.  A candidate that
calls a function the compiler cannot see will not match, however good its
source is.

The executable keeps the grouping itself.  Its entry point is not code
but the **module descriptor**: a table of `(function address, TOC base)`
pairs that lists what every linked module exports, in link order.
`tools/ppu_modules.py` reads it and checks the rule against the code:

```sh
python tools/ppu_modules.py work/eboot/EBOOT.elf --check
```

```
module descriptor at 0x874050: 24069 functions
  1748 link units, the largest ones holding 1009, 933, 582, 482, 479, 475, 446, 435 functions
  3 distinct TOC bases
  call to a function of the same unit : no nop ..., nop ...
  call to a function of another unit  : no nop ..., nop ...
```

On the sibling target, 98.7 % of the calls that cross a link unit carry
the `nop`, and the calls inside a unit are the ones that do not.  The
grouping is real, and it is the grouping the compiler reacted to.

## The `nop` after a call is a patch point

This is the result that is specific to this compiler, and it is the one
that the first byte-exact body needed.

The SDK's own header says what the `nop` is for:

```c
/* _init and _fini functions are built from bits spread over many
   object files, each potentially with a different TOC pointer.  For
   that reason, place a nop after the call so that the linker can
   restore the TOC pointer if a TOC adjusting call stub is needed.  */
```

So the `nop` in the delay slot of a call is **not** alignment and **not**
a decision of the compiler: it is the slot the *linker* fills in when the
call goes through a **TOC-adjusting stub**.

A TOC-adjusting stub is four instructions:

```
std   r2, 0x28(r1)      ; save the caller's TOC base in its save slot
addis r2, r2, <high>    ; compute the other module's base
addi  r2, r2, <low>
b     <the routine>     ; tail jump
```

This target carries **1,037** of them, from `0x10200` to `0x14330`
(16,704 bytes of table).  `tools/ppu_stubs.py` finds them by their shape.

The rule is exact, and it is measured over the whole code segment
(2,186,552 words, of which 51,397 are calls):

| The delay slot of a call | the target is a stub | the target is not |
|---|---|---|
| `ld r2, 0x28(r1)` | **22,707** | 28,690 |
| `nop` | **0** | 32,044 |
| anything else | 0 | ~2,000 |

**Every** call to a stub carries the TOC restore, and **no** call that
avoids one does.  The restore reads back the value the stub saved in the
caller's TOC save slot at `0x28(r1)`.

Two consequences:

* the **compiler** is not enough.  A candidate compiled for this target is
  24 bytes short of the retail's first function until the link step is
  applied - and the link step is a *separate* pass over the linked
  program, not an edit of the compiler's output;
* the option the sibling project uses (`-mno-save-restore-tocbase`) does
  **not exist** in this compiler.  It was introduced with a later SDK.
  Here the restore is the linker's business, and the flags to qualify are
  the optimisation level alone.

## The TOC base

`r2` holds the TOC (the table of contents) in the Cell OS Lv-2 ABI.  A
function that uses globals gets its TOC pointer from the chain in the
caller's frame (`ld r2, 0x28(r1)`), and a function that calls another one
restores it afterwards, because the callee may have changed it.

That is why some retail functions end with a `ld r2, 0x28(r1)` and others
do not: it depends on whether the calls they make can change `r2`.

The compiler's own source says exactly when the restore is emitted.  The
function `uses_TOC()` walks the function's RTL looking for a
`use (unspec ... UNSPEC_TOC)`, and that use is only generated where the
function *loads the TOC base* - that is, where it references a global:

```c
/* This returns nonzero if the current function uses the TOC.  This is
   determined by the presence of (use (unspec ... UNSPEC_TOC)), which
   is generated by the ABI_V4 load_toc_* patterns.  */
```

So the restore is not a property of the calls a function makes: it is a
property of the *function*, and a function that never names a global does
not restore the TOC, whatever it calls.

**This target is the best case for that rule.**  The engine's
initialisation function at `0x10210` restores the TOC base in the delay
slot of its second call: the function is 44 bytes long, its frame is 0x70
bytes, its second call goes to the stub at `0x10200`, and the delay slot
of that call holds the TOC restore.

while the same function in the next game has a `nop` there.  The older
engine's initialisation named a global; the newer one's does not.

The option `-mno-save-restore-tocbase` removes that restore as well as the
prologue's save.  The retail executable has functions with the restore and
functions without, so **the flags are not the same everywhere**: the file
that holds one function was built with the option, and the file that holds
another was not.  Qualifying the build means qualifying it *file by file*.

### What a TOC entry holds

An entry the code reads with `lwz` holds an address; on the disc it is
one of four things:

| The address | What it is | In C |
|---|---|---|
| in the writable data: the segment at `0x10060000`, and the data section of the TOC's own segment, `0x840B00` to `0x856B18` | a global | the global, declared `extern` |
| in the descriptors, `0x859408` to `0x887F38`: the code's address, then a TOC base | a function | the function's name |
| in the read-only data at `0x10000000`, on eight bytes, printable up to a NUL and NULs after it up to the next eight | a string literal | the literal |
| in the read-only data, in several entries of the TOC | a constant object several files name | the object, declared `extern` |
| elsewhere in the read-only data | a constant object of one file | a table when the code indexes it with a variable; otherwise nothing yet |

Two more cases are literals.  A constant on four bytes can follow a
string of four characters or more: the NULs then go up to it.  And
eight NULs right before a string literal are the empty string `""`,
when the code hands their address on and reads nothing there: 78
entries of the TOC hold the address `0x1002CE68`.

The compiler writes one entry of the TOC for a name in a file, so an
address in several entries is an object several files name.  The two
tables at `0x10027BC0` and `0x10027BE0` are in 258 entries each: a mask
and a shift, read together to take a handle out of a doubleword.  The
code loads the two values at run time.  The compiler folds the element
of a constant whose value it sees, so the files that read them hold a
declaration alone.  A constant that one file names and reads whole can
be the value the source gives a structure; it has no name then, and a
body that names it is not claimed.

The TOC's segment, from `0x840000`, holds other tables the linker and the
loader read - the constructors and the destructors, the tables of the
imports, the files' own TOCs, the descriptors, the TOC itself -; only its
data section, aligned on 32 bytes, holds the program's globals.  An entry read with
`lfs` is a float constant itself.  2,856 functions of the disc not
yet claimed read a string through the TOC, 725 the address of a
function, 902 a constant object of the read-only data.

### A file's own TOC

78 files of the disc keep a TOC of their own.  Their code reads one entry
of the TOC, `lwz r30, d(r2)`, and through `r30` the entries of its file,
at displacements from `-0x8000` on: `lwz` for the address of a global,
`lfs` for a float constant.  The entries of the 78 files follow one
another in one section of the TOC's segment, `0x856CF0` to `0x859404`,
aligned on one byte, and each of those TOC entries is the address
`0x8000` past the start of its file's entries.

That is the layout of `-mminimal-toc`.  Measured on the compiler, with a
function that reads two globals and one that returns a float constant:

| | `-O2` | `-O2 -mminimal-toc` |
|---|---|---|
| a global | `lwz r9, .LC0@toc(r2)` | `lwz r30, .LCTOC0@toc(r2)`, then `lwz r9, .LC0-.LCTOC1(r30)` |
| the entries | in the TOC, `.tc32` | in the file's section `.toc1`, without alignment; in the TOC, one entry for the file, `.LCTOC1`, `0x8000` past the start of `.toc1` |
| a float constant | in the TOC, on four bytes | in `.toc1`, on eight bytes: its bits, then four bytes of zeros |

The entries of `.toc1` are in the order of their first use in the file;
the function keeps the pointer in `r30`, which it saves and restores.  889
functions of the disc not yet claimed read their file's TOC; on the disc
too a float there is on eight bytes, its bits then a zero word.  A
function's displacements count from the start of its file's entries, so
a function alone in a file gives the disc's bytes only when its entries
are the first of its file's, in the order it first uses them: 253 of the
889 read their file's first entry.

## The link register's register

The SDK's prologue moves the link register into a general register before
it stores it (`mflr rX` / `std rX, offset(r1)`), and the epilogue reads it
back before `mtlr`.  Which register the prologue uses is the register
allocator's choice, and it is worth measuring, because it is where a
rebuilt compiler and a retail build most often disagree.

Measured over the functions of the catalogue where **both** the prologue
and the epilogue are identified (`python tools/ppu_lr.py <eboot.elf>`
does the measure, and the population is the same for the two games):

| | Tools of Destruction | A Crack in Time |
|---|---|---|
| functions with a prologue and an epilogue | 9,205 | 15,535 |
| `r0` in the prologue | **44.4 %** | 28.9 % |
| `r4` in the prologue | 28.1 % | 26.2 % |
| `r5` in the prologue | 9.2 % | 26.3 % |
| `r6` in the prologue | 4.9 % | 6.1 % |
| `r3` in the prologue | 3.2 % | 3.5 % |
| `r0` in the epilogue | 43.9 % | 57.6 % |

And the four combinations:

| Prologue | Epilogue | Tools of Destruction | A Crack in Time |
|---|---|---|---|
| `r0` | `r0` | 1,985 (21.6 %) | 2,503 (16.1 %) |
| `r0` | another | 2,102 (22.8 %) | 1,981 (12.8 %) |
| another | `r0` | 2,052 (22.3 %) | 6,446 (41.5 %) |
| another | another | 3,066 (33.3 %) | 4,605 (29.6 %) |

**One function in five is written the way the rebuilt compiler writes it**
- prologue in `r0`, epilogue in `r0` - and that is the population the body
gate can be run on first.

### What the two games say about the compiler

The sibling project found, in the code the two games share, that the same
source is compiled by two compilers and the two builds do not choose the
same register:

| Shared block | A Crack in Time (SDK270) | Tools of Destruction (CELL 4.1.2.7) |
|---|---|---|
| the third-party library | `r5` 48 %, `r0` 37 %, `r6` 5 % | **`r0` 100 %** |
| the engine module | `r0` 51 %, `r5` 15 %, `r4` 13 % | **`r0` 99 %** |

The compiler built from the published sources always chooses `r0` - in C
and in C++, at every optimisation level, with and without
`-mno-save-restore-tocbase`, and with the TOC options turned on and off.

**So on this target the rebuilt compiler and the retail build agree on the
choice, at least in the code the two games share.**  That is the reason
this game is the first target of the series: the register allocation is
the first thing that differs when a candidate is compared with the retail
bytes, and here it does not differ.

Over the whole executable the two are not identical - 44.4 % in `r0` is
not 100 % - but the parts that remain are the parts the *game's own* code
is made of, and the parts the two games share are the parts that were
carried over from an earlier engine.

### The compiler's own source

The epilogue says where the choice is made.  In the compiler's own source,
the link register is read back into `r0` and nowhere else:

```c
/* Get the old lr if we saved it.  */
if (info->lr_save_p && (info->lr_save_inline_p || sibcall))
  {
    ...
    emit_move_insn (gen_rtx_REG (Pmode, 0), mem);
  }
```

Every branch of the published toolchain repository carries that same line,
and the compilers built from them (2.7.0, 2.8.0, 3.6.0 and 4.2.0) all
keep the link register in `r0`.

## The frame

| Layout | Value |
|---|---|
| frame | a multiple of 0x10, reserved by the function itself |
| link register | saved in the **caller's** frame, at `0x10(r1)` of the caller's stack pointer - in the function's own frame that is `0x80(r1)` for a 0x70-byte frame |
| locals | from `0x70(r1)` up, above the link area and the parameter area of the calls the function makes, and below the registers it saves |
| parameter save area | reserved when the function or one of its callees needs it |
| an argument whose address is taken | stored in its home in the **caller's** parameter area, `0x30 + 8 * i` above the stack pointer the function finds, in the first word of the doubleword for a 32-bit value |
| an argument past the eighth integer one | a doubleword of the parameter area of the call, `0x70 + 8 * (i - 8)` above the caller's stack pointer, stored before the call |

The retail code saves the link register with `mflr` into a register and
then stores it; which register it uses is the register allocator's choice,
and it differs from function to function.

The bodies prove the two last rows: `int v; f(a, b, &v); return v;`
gives a 0x80-byte frame with `v` at `0x70(r1)`, and `f(&a)` stores `a`
at `0xA0(r1)` of a 0x70-byte frame, its home, and hands over that
address.  The compiler places the locals by their sizes, the largest
first.

## A call through a pointer

A function pointer is the address of the callee's descriptor, the pair
of words the module descriptor lists for each function: the address of
its code, then its TOC base.  The compiler calls through it with this
sequence, and the disc has it at every `bctrl`:

```
lwz   r0, 0(r9)         ; the code's address, from the descriptor
std   r2, 0x28(r1)      ; save the caller's TOC base in its save slot
mtctr r0
lwz   r2, 4(r9)         ; the callee's TOC base
bctrl
ld    r2, 0x28(r1)      ; the caller's TOC base back
```

Nothing of it is the linker's: the call is not relocated, and the TOC
restore is the compiler's, not a patch of a `nop`.  A virtual call of
the C++ code is the same sequence, with the descriptor's address read
from the object's table of virtual functions.  Written in C as a call
through a function pointer, cast from the value the code reads, it
gives the same bytes.

## Floats among the arguments

Each argument takes a doubleword of the parameter area, in the order of
the prototype; an integer or a pointer goes in the register of its
doubleword, `r3` for the first.  A `float` or a `double` goes in the next
floating point register, from `f1`, and **its doubleword's integer
register stays unused**.  Measured on the compiler:

| Call | Registers |
|---|---|
| `h(x, y, 5)`, `y` a float | `r3`, `f1`, `r5` - `r4` is skipped |
| `h(y * 2.0f, 7)` | `f1`, `r4` |
| `h(x, 1, 2.5f)` | `r3`, `r4`, `f1` |

A float returned is in `f1`.  So a register `r3 + i` the code does not
write before a call can be a float's place: the lifter puts the floats
the code writes, or passes on unchanged, in the slots the integers leave
free - the first ones, or the last ones - or after them, and the gate
decides.  An integer register that only holds a value a float argument
is computed from is no argument.

A float register the code wrote for its own use - the value it converts
to an integer through the stack, say - still holds that value at the
next call, and reads as one of its arguments.  A callee has one
prototype: where two calls of it pass on different numbers of floats,
the lifter also lets the call with more pass on fewer, down to the
number the other passes on, so that the two agree.

The callee's own code settles most of this.  The floating point
registers it reads before it writes them are counted as the integer ones
are (the next section, `ppu_arity.float_arities`), and an argument
register it never reads, below one it does, is a position a float can
take: the lifter tries those positions first.

## A routine's arity

At a call, the registers `r3` to `r10` hold what the caller last wrote
there, and its own temporaries are among them: a value it stored just
before the call, a copy it keeps.  The callee's code says how many of
them are arguments: the argument registers it reads before writing them,
on some path from its entry, and those it hands unchanged to a routine
it calls that reads them.  [`tools/ppu_arity.py`](../tools/ppu_arity.py)
measures that over the listing, to a fixed point over the calls and
through the TOC-adjusting stubs; a call through a pointer is not
followed.  The table of a `switch` lies after its `bctr` and holds the
offset of each case from the table's start, so the code after the jump is
read too.  A variadic routine saves the registers past its named
arguments, up to `r10`, in their places in its caller's parameter area:
a routine that calls it with registers of its own caller hands it the
named ones only.  Over 23,908 stretches of the disc's code, each from a
start the catalogue, the module descriptor or a call gives up to the next
one, 2 not measured:

| Arguments | 0 | 1 | 2 | 3 | 4 | 5 | 6 | 7 | all eight |
|---|---|---|---|---|---|---|---|---|---|
| Routines | 2,805 | 13,314 | 4,166 | 1,540 | 785 | 427 | 222 | 90 | 557 |

The callees of a function are measured whether a file claims them or
not.  The lifter's chain used to decode the open functions only, and a
call of a claimed routine then counted every register the caller wrote.

The lifter tries the measured arity first and the registers the caller
wrote after it - an argument the callee never reads is not measured -,
and the gate decides.  A call hands no argument past a register that
holds no value - one a call before it left undefined -: a register the
caller wrote after it is a temporary.  So is, first, a register that
only holds the value another argument register is widened from: the
compiler computes an address in a free register and extends it into `r3`
(`addi r7,r31,320`, then `clrldi r3,r7,32`); the lifter tries the count
with that register after the others.  A register the caller wrote that
no instruction reads before the call is an argument, whether the callee
reads it or not: the compiler keeps no value that nothing uses, and a
parameter a routine never reads is still in its prototype.  Read in
the order of the instructions, without following the branches, the
listing has 2,378 calls that hand such a register past the arity of
their callee, in 1,654 of the functions the project has still to match.

A call through a pointer names no callee, and the code before it is all
there is to count by.  Its arguments are the registers written since the
last call that nothing read, up to the last one; those above it led to
the pointer or to a value stored before the call.  In 399 such calls of
bodies already accepted, that count is the source's in 380, and one more
in 17, where a parameter is handed on in its own register.

A callee of more than eight integer arguments takes the ninth and the
next ones on the stack: the caller sets all eight registers and stores
the others, a doubleword each, from `0x70(r1)` up, which is why its
frame is larger (see "The frame").  The lifter reads a call that sets
`r10` as such a call when the code stored a doubleword at `0x70(r1)`
since the call before it, and takes the doublewords stored after it,
one by one, as the next arguments.  A slot the code reads, or whose
address it takes, is a local, not an argument.

## A conversion between a float and an integer

The PPU moves no value between the two register files: a conversion goes
through a doubleword of the stack, in the frame, or below the stack
pointer in a function without one.

| Source | The code |
|---|---|
| `(int)f` | `fctiwz`, `stfiwx` to the slot, `lwz` |
| `(int)f` stored | `fctiwz`, `stfiwx` to the object |
| `(unsigned int)f`, `(long long)f` | `fctidz`, `stfd` to the slot, `ld` |
| `(float)u`, `u` unsigned | `std` to the slot, `lfd`, `fcfid`, `frsp` |
| `(float)i`, `i` an `int` or a `long long` | the rounding below, then as `(float)u` |

The slot is no local of the source: the lifter reads each pair of store
and load as the conversion, and a store of a constant read back with
`lfs` as the float of its bits.  An unsigned word is zero-extended
first, and shifted with it in one `rldicl` when the source shifts it
right: `(float)(u >> 8)` is `rldicl r0,r3,56,40`.

The compiler converts a signed integer to a float as a doubleword, an
`int` sign-extended first.  A doubleword can have more bits than a
double keeps, and rounding it twice, to the double and then to the
float, can round it wrongly: the code rounds it once to 53 bits when it
does not fit (`sradi`, `clrldi`, `addi`, `cmpldi`, `or`, `rldicr`) and
branches around the rounding, over a `mr` that keeps the value or, laid
out of line, to a `mr` after the function's return that branches back.
The lifter reads the whole sequence as the conversion
(`ppu_lift.long_conversions`): 300 of the functions the project has
still to match hold it, and the lifter knows the sequence in 256 of
them.

## A struct of four words, by value

A struct of four floats or words aligned on 16 bytes
(`struct { float x, y, z, w; } __attribute__((aligned(16)))`) that the
code builds and stores whole is built in two registers: its words are
put two by two in their halves, from zero, with `rldimi`, and the two
doublewords are stored.  A float goes through the stack (`stfs`, then
`lwz`), a constant comes from the TOC.  The lifter writes the store as a
call of an inline function that makes the struct from its fields, and a
struct read whole and taken apart (`ld`, `rldicl` for the high word,
`stw` and `lfs` through the stack) as a copy of the struct, read by its
fields.  A store at an offset from a pointer the code loaded keeps the
offset in the access only when the source stores to a field of a
struct: through a cast of the pointer plus the offset, the compiler
computes the address apart (`addi`, `clrldi`).  1,465 of the functions
the project has still to match put two words in one register this way;
the lifter writes 489 of them with such a struct.

The fields' types show in their zeros.  The compiler sets the integer
fields of a structure to 0 from one register, and gives a float field a
copy of it: `li r6,0; mr r11,r6; mr r9,r6` before the four `rldimi` at
`0x64ACC0`, whose source is four `0.0f`.  Written with four integers, the
copies are missing.  A float moved to two words is stored twice in the
frame and read back once; the second store does nothing, and is the
compiler's.

Read from memory, the second half of a struct whose last float the code
does not read is loaded as a word (`lwz`), moved to a float register
through the stack as well.  A function that returns such a struct
receives the address of the slot that receives it as a hidden first
argument (`r3`): the caller hands it 16 bytes of its own stack, aligned
on 16, and reads the struct back from there as it reads a copy - or
stores a doubleword whole and reads its two words with `lfs`; a struct
of three floats aligned on 16 has its second half read as a word.  The
lifter writes such a call as one that returns the struct
(`ppu_lift.returned_records`), `struct {fn}_vec4 r0 = f(...)` read as
`r0.x`, `r0.y`, when the code reads the slot only so, after the call,
and uses its address for nothing else.  A struct the code keeps in a
local whose address it hands on is copied from the slot to the local
with two doublewords; the lifter writes the local as the struct, the
call's result assigned to it and its words read as its fields.  Both
forms reproduce the compiler's code: the slot, the copy and the frame.

Such a struct passed by value takes two registers, the first at an even
position: `0x143388` hands over a pointer in `r3` and a struct in `r5`
and `r6`, and leaves `r4` alone.  The caller loads the two doublewords
into them (`ld`), and a routine that takes one moves its words to float
registers through the stack: `rldicl` for the high word, `stw`, `lfs`.
67 routines of the disc read their arguments so
(`ppu_arity.struct_words`).  The lifter writes the parameter as the
struct, its words as `p2.x` to `p2.w`, and the argument as the struct
read whole.  `0x24D9C0` matches with such a parameter.  At `0x3758E8` two
64-bit integers give the same bytes as the struct: the caller alone does
not tell them apart, and the callee does.

## The epilogue's two shapes

The retail code ends its functions in two ways, and the difference is the
order of two instructions:

| shape | the order |
|---|---|
| one | the link register is put back **before** the stack is restored |
| two | the stack is restored **before** the link register is put back |

Both occur in the same executable, so the order is a property of the
function, not of the build flags.  A candidate that always produces one of
them will match half the functions and no more.

## The stub table

This target carries a structure the next game does not have: a table of
**1,036 four-instruction stubs** between `0x10280` and `0x14330`, each of
this shape:

```
std   r2, 0x28(r1)
addis r2, r2, <high>
addi  r2, r2, <low>
b     <the real routine>
```

The stub saves the TOC base, computes a TOC-relative address and jumps in
the tail; the caller restores `r2` in the delay slot of the call.  This
is where the *TOC base* of the executable comes from: the stub's
`addis`/`addi` pair is a TOC-relative address computation, and the routine
it jumps to is the registration function (`__cxa_atexit`).

The stubs are 16,576 bytes of table, and they are the first thing a
candidate has to reproduce: they are the *calling convention* of this
build, written down.

### The stub groups and the import stubs

The table is not the only place the stubs are.  The linker also put
them **between the functions**, in groups, and the system libraries'
functions are called through **import stubs** of another shape, eight
instructions that load the function's descriptor and jump through it
with the library's TOC:

```
li    r12, 0
oris  r12, r12, <high>
lwz   r12, <low>(r12)
std   r2, 0x28(r1)
lwz   r0, 0(r12)
lwz   r2, 4(r12)
mtctr r0
bctr
```

| | the disc | the package |
|---|---|---|
| the table, before the first function | 1,039 | 1,037 |
| the groups between the functions | 1,295, in 5 groups | 1,351, in 5 groups |
| the largest group | 1,109 at `0x24EC08` | 1,182 at `0x2670A0` |
| the import stubs, 32 bytes apart | 118, from `0x83964C` | 121, from `0x864624` |
| the calls to a stub, all with the TOC restore | 51,557 | 51,397 |
| the other calls, none with it | 40,179 | 40,125 |

The rule holds for every stub, wherever it is: a call to one restores the
TOC in its delay slot, and no other call does.  The gate used the table
alone until 8 December 2026, so a function that called a stub of a group
or a library looked like a call into the middle of a function: 646
functions of the disc's catalogue were set aside for it.  The gate now
takes every stub of the text segment, and one of the 646 is left - its
call goes to a function the catalogue does not hold, at `0x839628`.

## What this means for the matching

1. Recover the *grouping* of the functions, not only the functions: the
   translation unit changes the bytes.
2. Recover the *flags* of each group.  They are not necessarily the same
   everywhere: the prologue of one function may say the TOC base is not
   saved while another's says it is.
3. Reproduce the stub table: it is part of the program, and the calls
   that go through it are the calls the compiler could not see.
4. Compare the bytes, not the intent.  The register allocator's choices are
   part of what has to be reproduced, and they are the project's evidence.
