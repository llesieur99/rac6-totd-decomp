# The gates

Three gates stand between a claim and a match. Each one is stricter than
the one before it, and each one answers a different question.

## 1. The body gate

**Question:** does the compiled body reproduce the retail bytes of this
function, at this address?

* the candidate is compiled with the qualified toolchain and the qualified
  options;
* the object is linked at the measured address;
* the **link step** is applied: the SDK's TOC-adjusting call rule puts
  `ld r2, 0x28(r1)` in the delay slot of the calls that go through a
  TOC-adjusting stub, where the compiler left a `nop` (see
  [ABI.md](ABI.md));
* every byte of the function's range is compared with the retail bytes;
* the comparison covers the whole function, not a prefix.

A body that passes the body gate is a **candidate**. It is not yet counted.

### Running it again

Every accepted source states its claim in its header - the address on
the disc, the extent, the flags, the package's address when the package
is claimed, and the address of each callee in each build - and
[`tools/verify_bodies.py`](../tools/verify_bodies.py) runs the gate on
all of them, as written:

```sh
python tools/verify_bodies.py --cell <the compiler's root> [--docker <image>] \
    [--disc work/disc/EBOOT.elf] [--package work/eboot/EBOOT.elf] \
    [--keep work/gate] [--jobs 4] [file.c|file.cpp ...]
```

* the file is compiled once, with the flags of its header, and linked
  once per build it claims, with each callee at its address in that
  build;
* the link step uses the build's own stubs: every stub of the text
  segment that holds the first function of the build's catalogue
  ([`config/functions.tsv`](../config/functions.tsv) for the disc,
  [`config/functions-npua80965.tsv`](../config/functions-npua80965.tsv)
  for the package) - the table before that function, the groups between
  the functions and the import stubs of the system libraries
  ([ABI.md](ABI.md#the-stub-groups-and-the-import-stubs)); until 8
  December 2026 it used the table alone;
* a function that reads the TOC is linked with its TOC entries at the
  slot its code reads (the header's `Slot` line), the file's entries in
  the order the compiler writes them from that slot - the lowest of them
  when the code reads them in another order - and with the TOC base
  (`TOC`) the SDK's linker would give it, the start of the output `.got`
  plus `0x8000`.  The base must be the one the module descriptor gives
  the function, and the slot within its reach; the linked entries are
  compared with the retail ones, and a global the entry holds is placed
  like a callee (`Global`);
* the TOC entries a function reads need not follow each other: the
  compiler writes a file's entries in the order of their first use, and
  other functions of the game's file read the ones between them first.
  The header's `Slots` line then gives the slot of each entry the code
  reads (the disc only); it serves too for entries that follow each
  other in another order than the one in which the code first reads
  them.  The gate compiles the file to the compiler's assembly and gives
  each entry (`.tc32`) a section of its own, and each piece of the
  file's read-only data - what a label of `.rodata` opens, a string
  literal - one too; a first link lays them one after another, to read
  what each entry holds.  An entry is then placed at the slot of
  the `Slots` line that holds the same value on the disc - for an entry
  that holds the address of a string, the slot whose value is the
  address of the same bytes on the disc, and the string goes there -,
  one slot each, every slot taken; the file is linked again so, and the
  entries and the strings are compared with the disc's, byte for byte.
  It serves as well for entries that follow each other when the strings
  they hold the addresses of do not: other functions of the game's file
  read first the strings between them.
  A `Strings` or a `File TOC` line does not go with a `Slots` line;
* a function whose address the code takes is the address of its
  descriptor: the header's `Function` line gives the function's code
  and the descriptor the disc has for it, the link places the function's
  name there - and its dot-alias, which a call names, at its code -, and
  the gate checks that the descriptor's first word is that code and its
  second a TOC base of the module descriptor (the disc only);
* a file's string literals are its read-only data: the compiler writes
  them in the order of their first use, each on eight bytes, the room
  after it filled with NULs, as the disc has them.  The header's
  `Strings` line gives the address of the first; the link places the
  file's read-only data there, so the TOC entries hold the strings'
  addresses, and the gate compares the linked strings, byte for byte,
  with the disc's;
* a file built with `-mminimal-toc` keeps its entries in a TOC of its
  own (docs/ABI.md), and its one TOC entry is the pointer to them,
  `0x8000` past their start.  The header's `File TOC` line gives the
  start; the link places the file's `.toc1` there, so the TOC entry at
  the slot holds the disc's pointer, and the gate compares the linked
  entries, byte for byte, with the disc's: the globals' addresses and
  the float constants;
* the entries a function reads of that TOC are the first of it only when
  it is the first function of its file to read some.  The header's
  `File slots` line gives the address of each entry the code reads there
  (the disc only), and serves too when the strings do not follow each
  other.  The displacements are counted by the assembler, from the start
  of `.toc1`: the gate takes the entries out of the compiler's assembly,
  every instruction left as the compiler wrote it, and lays them one
  after another for a first link that reads what each holds.  Each entry
  then goes to the slot of the line that holds its value on the disc -
  for the address of a string, the slot whose value is the address of the
  same bytes, and the string goes there -, one slot each, every slot
  taken, zeros between them.  The file is assembled and linked again so,
  and the code, the pointer, the entries and the strings are compared
  with the disc's, byte for byte.  The bytes between the entries are
  those of other functions and are not claimed.  An `own` control moves
  the slots of the line by four bytes: the gate must refuse it;
* every byte of the extent is compared, and a body of another size
  fails;
* a C++ file (`.cpp`) claims its functions **by symbol**, since one
  definition can compile to several functions (a destructor gives the
  complete object's, the base object's and the deleting one).  Each
  claimed function has a `Symbol` line - its mangled symbol - followed
  by its `Address`, `Extent` and, when the package is claimed, its
  `Package`; the other fields are the file's, given once.  The file is
  compiled with `-ffunction-sections`, which the header's flags must
  carry, and linked once per build with each claimed function's section
  at its address and the file's other code after the last of them;
  each function is compared on its own.  A C file may claim by symbol
  too; without a `Symbol` line it claims one function, the whole of its
  `.text`.  The classes several files share are declared once, in
  [`src/text/classes.h`](../src/text/classes.h), which the files include
  from their own directory;
* the claims are checked against
  [`config/package-to-disc.tsv`](../config/package-to-disc.tsv): a body
  claimed in both builds has its `body-gate` row with the same two
  addresses, each callee is placed where the header says, and a body
  claimed on the disc only is not one the table places in the package.

The executables and the compiler are not in the repository, and no path
to them is written in it: they are given on the command line, or by the
environment (`RAC6_CELL`, `RAC6_DOCKER_IMAGE`, `RAC6_DISC_ELF`,
`RAC6_PACKAGE_ELF`).  `--cell` is the directory that holds
`host-linux/ppu/bin/ppu-lv2-gcc`; the compiler is a Linux program, and
`--docker` names an image that runs it, with that directory mounted at
`/usr/local/cell`.  With `--keep`, the linked candidates are kept under
the names the proof commands of the headers compare
(`<file>.disc.elf`, and `<file>.elf` for the package).

Before a source is written as a claim, it is a draft:
[`tools/try_body.py`](../tools/try_body.py) runs the same compile and
link on one file and shows every word that differs, classed by what
changed, and [`tools/todo.py`](../tools/todo.py) sorts the functions no
source claims yet - each up to the next start the catalogue or the
module descriptor gives (docs/TARGET.md) - by the first thing that
stands between them and the gate (the twin of an accepted body, ready
now, a TOC access, a jump table, a call to an unknown address, a parked
attempt).  Neither of them is a gate.

Drafts in number come from [`tools/lift_bodies.py`](../tools/lift_bodies.py),
the lifter's chain:

```sh
python tools/todo.py --tsv work/todo-disc.tsv
python tools/lift_bodies.py lift --cell <root> --docker <image> --class toc --class ready
python tools/lift_bodies.py drafts
python tools/verify_bodies.py --disc-only --src work/lift/drafts --tsv work/lift/gate.tsv
python tools/lift_bodies.py controls
python tools/verify_bodies.py --disc-only --src work/lift/controls/<slot|own|entries|other|test|strings|level|record|index|compiler>
python tools/lift_bodies.py write
```

`lift` decodes the functions with the toolchain's objdump
([`ppu_disasm.py`](../tools/ppu_disasm.py)), lifts the straight-line ones
to C in variants ([`ppu_lift.py`](../tools/ppu_lift.py)) and compiles the
variants in batches, eight compiles at once, against the retail bytes
([`ppu_screen.py`](../tools/ppu_screen.py)), a screen that compares calls
by their target and TOC accesses without their displacement; the
variants of a function none of them matches are compiled again with the
strict aliasing rule off ([COMPILER.md](COMPILER.md#aliasing)).  With
`lift --branches --work work/branch`, the chain takes the functions with
conditional branches instead, and lifts them with
[`ppu_branch.py`](../tools/ppu_branch.py): it cuts the function into
basic blocks, lifts each path from the entry to a return (up to 128, and
128 through the body of a loop: `ppu_branch.MAX_PATHS`), keeps the
function only when every block does the same on every path through it,
and writes the paths back as `if` and `else`, with `&&` and `||` for the
tests that lead to one side, an early `return`, and a variable for a
value the paths return after they meet - also when they run statements
together before the return, the variable then taking the value before
them, as an early `return` would read memory after them.  The variable
holds what one register holds where the paths meet, found by lifting
each path again up to the rows they all run; what the code does with it
after - a shift, an add, the low bit kept, the low word of a pointer -
is the return's (`Function.meeting`).  The compiler copies the return
the paths meet at - the epilogue, a conversion of the value - to the end
of each path; after the variants of the code as it is come those of the
copies made one block again (`shared_tails`), where the paths meet.
Where one side of an `if` returns through a copy of the epilogue of its
own, the code after the `if` is written on each side; after those come
the variants of the structure in which it is written once, where the
paths that do not return meet (`Function.meet`).  An `if` whose only
statement is another `if` - after the call whose result only that test
reads, it may be - gives a variant with the two conditions in one
`_Bool` (`ppu_branch.booled`), which the compiler lays out as C++ does
`if (a && f(a))` ([COMPILER.md](COMPILER.md#a-test-and-a-call-as-one-truth-value)).
An `if` one side of which is a block that each next `if` of the other
side repeats, down to the code that passes them all, gives a variant
with the failures in one `_Bool` and the block once, at the end, after
a `goto` (`ppu_branch.failed`): generated bindings check their
arguments so ([COMPILER.md](COMPILER.md#checks-that-fail-into-one-block)).
A word the code loads and keeps in a register a call preserves, then
copies with `mr` to an argument register, is written as a structure of
one word passed by value (`ppu_branch.worded`): the compiler extends an
integer again ([COMPILER.md](COMPILER.md#a-word-handed-on-whole)).
An `if` whose condition joins tests with `&&` or `||` gives, after the
other variants, one with the condition held first in a `_Bool`
(`ppu_branch.termed`): the compiler lays out the code the tests reach
otherwise ([COMPILER.md](COMPILER.md#a-condition-held-in-a-variable)).
Where every path converts the value in `r3` before the return - sign
or zero extension, its low bits kept -, or sets a constant there after
its last call, the variants that return it come first in what
`MAX_VARIANTS` leaves, before those that return nothing.  After those
variants come the ones where a test that sets the register a value is
returned in - `li r3,-1` before a branch to the return - is written as
an `if` of its own, which keeps each value on its side: the source may
write either.  The side of a test
joined with `||` takes only the paths on which one of its terms holds,
and the other side the paths on which none does: what follows
`a > b || x < a` is what those paths do.  Where the paths that meet at a
block disagree on a value it reads - a stored value or its address, a
side of a test, an argument of a call, the address of a load -, the
block reads a variable, which each path sets at the end of the last
block before where no path with another value keeps going without
setting it again: set before an `if` and again on one side when one path
comes straight from the test, set on each side otherwise, set where an
earlier `if` parts the paths when they meet again before the block, and
after the loop on a path that comes from one.  Statements both sides of
an `if` end with are also tried once, after the `if`: the compiler
copies a small block that runs to a return to the end of each path that
reaches it, so the copies in the code can stand for one statement in the
source.  A block the code jumps back to is a loop only when the jumps
make a cycle: the compiler also puts a
rare branch after the return and jumps back from it to where the paths
meet.  A loop is lifted apart.  The rest of the function sees it as one
block; the paths of its body, from the block a round starts with, show
the registers a round hands to the next - the loop's variables -, the
value each starts from and the value a round leaves in it.  A variable
the paths to the loop start from different values is set on each of
them before the loop, and one a round sets before it reads it needs no
value to start from.  The loop is
written as `do` ... `while` when its test ends the round (copied, it
may end each branch of the round), as `while` when the test starts the
round - a test of a call's result, `while (f(p) != 0)`, makes the call
again before each round - or when the test before the loop is the
loop's own test on the values the variables start from, and as `for` when it counts down the
count register; a `break` or a `return` leaves it.  The lifter keeps
the frame: an address the code takes in it starts a local, written as a
variable, or as a structure when the code reaches more than one field of
it or the room up to the next is larger (both are tried, in every order
of up to three locals), and an argument the code stores in its home and
hands over by address is written `&p0` - the compiler may take the
address before it stores the argument.  An argument of eight bytes the
code stores in its home and reads a word at a time is a struct the
caller passed by value, in one register.  A function with no frame
keeps its locals below the stack pointer, in the 288 bytes the ABI
leaves it there.  Sixteen bytes `lvx` loads and `stvx` stores, which
the code only copies, are written as a `vector unsigned int`: the code
does not show the type of their elements.  A call through a pointer -
the descriptor's first word moved to the count register, its second
into `r2` - is written as a call through a function pointer cast to the
type the code shows (docs/ABI.md).  A float a call takes is in the next
floating point register and leaves its slot's integer register unused,
and a float a call returns is in `f1`; a conversion between a float and
an integer goes through a slot of the stack, which the lifter reads as
the conversion (docs/ABI.md).  A function with a `fsel` in line is tried
with `-ffast-math`, and only with it, one with a square root without it
first (docs/COMPILER.md, fast math), and a function that reads its file's own
TOC with `-mminimal-toc` (docs/COMPILER.md, the minimal TOC).  A loop inside another, a jump through
the count register, a jump table, or another value of the stack
outside the frame's locals and the arguments' homes makes the lifter
give up.  What the code does not decide - a call's arity, the type of
its result, which side of a test the source writes first, a local as a
variable or a structure - gives the variants, the plans with the fewest
choices off their first value first, up to 400 for a function.  The
variants at `-O1` but the first plan's come after all the others, in
what the 400 leave of them: the functions of several paths the chains
match at `-O1` have few plans, or match the first, and past the cap the
other plans matched more functions than `-O1` did.  The
calls of one callee take one arity and one prototype, since C gives a
callee one: a call that drops the result agrees with one that uses it,
and the constant 0 with a pointer.  A value one call hands over where
another call of the callee hands a pointer is a pointer too, and so is
a result one call tests or stores where another's is read through
(`ppu_lift.agree_on_pointers`): the word the code loads, the argument it
receives or the result it is given is typed as one.  A function with branches whose first
2,000 plans give no source gives up (`ppu_branch.MAX_BARREN`).  The
compiler writes a product by a constant as shifts and sums of the value
when they are cheaper than a multiplication, in an order of its own:
the lifter writes a sum or a difference of two multiples of one value as
the product (`ppu_lift.product`), `x * 384` for `(x << 9) - (x << 7)`.
A value the code computes once and uses many times is written as often
as it is used: past 4,000 operations in one expression
(`ppu_lift.MAX_TREE`), no source writes it so, and the lifter gives up.
The compiler clears bits of a word with a mask in a register, or, where
the register costs more, with a rotation that brings them to the top,
a mask, and the rotation back: the lifter reads the pair as the mask
(`x & 0xfffffff7`).  A struct built or read whole, and a signed integer
converted to a float, are in [ABI.md](ABI.md).  Written
`*(T *)(p + d) = ... *(T *)(p + d) ...`, a field read and written back
through one pointer has its address computed once, as a 32-bit pointer
extended to the register (`addi`, `clrldi`), and a global's field read
as `*(T *)(g + d)` takes a TOC entry of its own, the address plus the
offset: the code that keeps the offset in the access names the field of
a struct.  A pointer the code computes from a base and an offset, and
extends, is a base too: the fields reached through it are named on the
structure it points to, and the pointer is declared as a pointer to it.
For a function with one path it tries the orders of each run of stores
between calls, as the straight-line lifter does, the code's own first.
With `lift --orders`, `tools/lift_bodies.py` screens the functions with
more than one path for those orders alone: one run of a block in
another order at a time, of the variants the lifter tries with them.
The lifter of code with branches names the fields; with
`lift --fields`, `tools/lift_bodies.py` gives it the functions without
a branch too, for that variant only.
The screen compiles each
function in a section of its own, as alone in its file: at `-O2` the
compiler aligns on eight bytes a label only a branch reaches and the
head of a loop, the section takes that alignment, and its size is
rounded to eight with a `nop` the disc has too.  The screen measures
that `nop` in the object it compiles, and the extent of the function
takes it in (`ppu_branch.section_padding` foresees it for a match the
screen did not measure).  `drafts` sets aside, with the reason, what
the chain does not claim, and writes the others as drafts.  The gate
decides: `controls` writes the negative controls it must refuse on every
file - for a function with branches, the relation of its first test,
or of its loop's test, reversed too; for a function with strings, one
character of a string changed, which leaves the code and the TOC entries
as they are, so that only the comparison of the strings refuses it;
for a function that copies a record of 16 bytes whole, or receives
one a callee returns, the record without its alignment on 16
([COMPILER.md](COMPILER.md), a record copied whole, a record
returned); for an element of an array member, the element reached
through a pointer, the base as a byte pointer plus the array's offset
cast to a pointer to the element and indexed
([COMPILER.md](COMPILER.md), an element of an array member) - and
`write` turns only the drafts
it matched into files of src/text, with their header and explanations
([`body_text.py`](../tools/body_text.py)), and the rows of the table of
[src/README.md](../src/README.md).  The decoded instructions and the
drafts are derived from the executable: they stay in `work/lift/`, which
git ignores.

The destructors of C++ classes have a chain of their own:

```sh
python tools/class_bodies.py drafts
python tools/verify_bodies.py --disc-only --src work/classes/drafts/<form> --tsv work/classes/drafts/<form>.tsv
python tools/class_bodies.py pick
python tools/verify_bodies.py --disc-only --src work/classes/chosen --tsv work/classes/chosen.tsv
python tools/verify_bodies.py --disc-only --src work/classes/controls/<folder> --tsv work/classes/controls/<folder>.tsv
python tools/class_bodies.py write
```

[`class_bodies.py`](../tools/class_bodies.py) finds the classes through
the vtables of the disc: the first two slots of a vtable hold the
descriptors of the destructor of the complete object and of the deleting
one, and the vtable pointers a destructor stores say where the class
sits - below a root whose destructor is inline, below a middle class, or
alone.  Each class is drafted in every form of hierarchy its code can
come from, with the classes the drafts share in `classes.h`, and the
gate decides between the forms.  Below a middle class, the classes whose
stores are dropped are declared with inline destructors only, or with a
key function too: the compiler writes a file's TOC entries in the order
its functions first name them, and a destructor of such a class emitted
in the file names the root's vtable before the middle class's.  `pick` keeps the matched form and
writes the controls the gate must refuse - the slot moved by one entry,
the vtable an entry holds moved by four bytes, the callee moved by four
bytes - and one it measures, the flags without `-frename-registers`;
`write` writes only the files the gate matched, with the classes they
need added to `classes.h`.

A class whose destructor is inline has its destructors in the file of its
key function, and that file has a chain of its own:

```sh
python tools/class_files.py drafts
python tools/verify_bodies.py --disc-only --src work/class_files/drafts/<k> --tsv work/class_files/drafts/<k>.tsv
python tools/class_files.py pick
python tools/verify_bodies.py --disc-only --src work/class_files/chosen --tsv work/class_files/chosen.tsv
python tools/verify_bodies.py --disc-only --src work/class_files/controls/<folder> --tsv work/class_files/controls/<folder>.tsv
python tools/class_files.py write
```

[`class_files.py`](../tools/class_files.py) reads what every destructor
does - the vtable pointers it stores and the destructors it calls, each
at an offset of the object - and takes from it the class's parent and
its members ([COMPILER.md](COMPILER.md), the classes above a class).  A
C file of src/text that claims one of the class's own methods alone
becomes the class's file: the method, and the two destructors with it.
`pick` declares each class once in `classes.h`, and gates again the files
of src/text below a class whose declaration changes; the controls are
those of `class_bodies.py`, with one more it measures, the flags without
`-fno-strict-aliasing`.  `write` lists the C files the new ones replace,
which are to be removed with their rows.

A negative control counts only when the gate compared it.  A file that
was not built has no code to refuse, so both chains stop on one instead
of taking it for a failure, and `class_files.py write` also stops when a
folder no longer holds the text the gate judged, or holds one written
after the results.  `pick` leaves the files that have not changed as they
are; it must not run while the gate reads its folders.

The functions of one source file have a chain of their own too:

```sh
python tools/unit_bodies.py drafts --from work/lift --from work/branch
python tools/verify_bodies.py --disc-only --src work/units/f<k> --tsv work/units/f<k>.tsv
python tools/verify_bodies.py --disc-only --src work/units/u<k> --tsv work/units/u<k>.tsv
python tools/unit_bodies.py pick
python tools/verify_bodies.py --disc-only --src work/units/chosen --tsv work/units/chosen.tsv
python tools/verify_bodies.py --disc-only --src work/units/controls/<folder> --tsv work/units/controls/<folder>.tsv
python tools/unit_bodies.py write --from work/lift --from work/branch
```

A call the compiler knew to bind locally - to a function defined in the
same file - has no `nop` after it, and a call that ends the function is
a jump.  The lifter reproduces such a call by declaring the callee
hidden, and its chain sets the caller aside: the declaration stands
for the routine's definition in the file.
[`unit_bodies.py`](../tools/unit_bodies.py) joins the functions the
lifter's chains match through their calls to a routine of their own
file, and through the file's own TOC they read (`-mminimal-toc`): its
entries are in the order of their first use, function after function,
so a function after the first that reads it is matched only with the
ones before it, which the group takes from the first on, as far as each
is available.  It writes each group in one C file that claims every
function by symbol, in the order of their addresses; the gate compiles it with
`-ffunction-sections` and links each function at its address.  A
function src/text claims alone joins the group with its code, and its
file is replaced.  A parameter a function hands unchanged to a routine
of the file takes the type of the routine's parameter: the function's
own chain did not see it, and a pointer handed on as an integer would be
extended at the call.  Handed only to routines that take pointers of
different types, it takes the first one's, and the others see it through
a cast, which costs no instruction.  A register a routine of the file reads and the
function does not set before the call holds the function's own
parameter, unchanged: the call names it, and the function takes it
when its own chain had not seen it.  A routine a caller hands more
arguments than its code reads takes them all, each parameter it reads
keeping its register.  A pointer parameter of a routine takes the type
its callers all give it when the routine reads it only through a cast,
as bytes - the routine then converts it, `(char *)p0` - or as the one
field of a structure, which is then the object it points at: the
address of a local converted to another pointer type at the call is
extended again, `clrldi` or `rlwinm`, and the disc's calls are not.  A
routine whose result is a 32-bit integer and that every caller of the
file takes as a pointer returns `void *`: the integer converted to a
pointer in the caller is tested as the integer, and the compiler lays
out the branch on it otherwise.  A structure a prototype of the file
names is declared before the prototypes, so that a parameter passed by
value may be of it.  A structure two functions hand to one routine,
with the same members, is declared once, by the first of them, and an
external routine they declare with different types takes one prototype
that both calls agree with; where one of them ends with `...`, it does.
A string the code hands over is a literal of the
file, as in the lifter's chain: the gate places the file's read-only
data at the first string and compares it, or, with the TOC entries
placed each at its slot, each string at the address its entry holds.
The functions of a file share its flags: the
group is drafted with each set of flags its functions were matched
with, in `f<k>/`, and with each of them plus `-fno-unit-at-a-time`, in
`u<k>/` ([COMPILER.md](COMPILER.md#the-functions-of-a-file-one-after-the-other));
`pick` keeps the first under which the gate matches every function,
the sets of `f<k>/` first.  The controls are those of the lifter's
chain - the first test's relation reversed, the slot moved by one
entry, the entries changed, a callee moved by four bytes, the file at
`-O2` when it is at `-O1` - and the same file without
`-frename-registers`, `-fno-strict-aliasing`, `-ffast-math`,
`-mminimal-toc` or `-fno-unit-at-a-time` when it has them; `write`
writes only the files the gate matched whose controls it refused, and
lists in `replaced.json` the files their functions leave.

A C++ file that defines objects with a constructor has two functions
GCC writes for it: a routine that constructs them when its arguments are
1 and `0xFFFF`, and a function that runs it at start-up, which hands it
those values and jumps to it.  When the routine is a lone return, the
pair written in C does not give the bytes - the compiler finds the
routine without effect and drops the call - and an array of objects
whose constructor is empty does:

```sh
python tools/static_objects.py drafts
python tools/verify_bodies.py --disc-only --src work/static/drafts --tsv work/static/drafts.tsv
python tools/verify_bodies.py --disc-only --src work/static/controls/single --tsv work/static/controls/single.tsv
python tools/static_objects.py write
```

[`static_objects.py`](../tools/static_objects.py) finds the pairs on the
disc and writes each as a C++ file that claims both functions by their
GCC symbols; its control is the same file with a single object, whose
call the compiler drops.  A routine src/text claims alone joins its file,
which `replaced.json` lists.

### A whole file and its data

A file the studio compiled whole can be claimed so: its functions by
symbol, and its data with them.  The header then gives

* `TOC`, the base, and `Slot`, the first of the file's TOC entries, which
  the compiler writes in one run; no `Slot` for a file without entries;
* one `Data` line for each section of data the compiler writes - `.opd`,
  the descriptors of the file's functions in their order; `.rodata`, its
  constants; `.data.rel.ro.local`, its tables of addresses - with its
  address;
* a `Placed` line for each function of the file that no block claims, with
  the address the file's own calls and tables give it.

The strings have no line.  The disc's linker kept one copy of a string
that several files write, so those of one file do not follow each other,
and one that is the end of another has no room of its own.  The gate gives
each string a section, links once to read which words of the file's data
hold it, and takes its address from the same words of the disc; the words
must agree, and every string must have one.  A string that then lies in
another one becomes its end, when the disc holds its bytes there.

After the second link each claimed function is compared, and with it every
byte of the TOC entries, of each `Data` section and of each string.  A
section the compiler writes and the header does not place is refused, and
so are a `Slots`, a `Strings`, a `File TOC` or a `BSS` line.  A function
of the file claimed in the package too is linked there alone, without the
data, and may not read a TOC entry.

The 25 files of Lua are claimed so ([LUA.md](LUA.md)).

### The second compiler

The compiler's line of a header, `SCEI PPC GCC 4.1.1` or `4.0.2`, says
which of the retail build's two compilers writes the file
([COMPILER.md](COMPILER.md#the-second-compiler)).  The gate compiles it,
and assembles and links it, with the tools under that compiler's root:
`--cell` (`RAC6_CELL`) for the first, `--cell-402` (`RAC6_CELL_402`) for
the second.  A file that names a compiler whose root is not given is an
error, not a file left out, and one that names another compiler is a
problem with its claim.

A file of the second compiler has one control more, `compiler`: the same
text with the first compiler's name.  Where the gate accepts it, the two
write the function alike, and the file is claimed for GCC 4.1.1.

The project holds two builds of the game - the disc, which is the target,
and the package, the first target (see [TARGET.md](TARGET.md)). A body
with a package placement must pass the body gate **in both**, at its
address in each, with the same source and the same flags. Disc-only
results carry no package credit.

### Static registration of an SPU job

[`ppu_jobs.py`](../tools/ppu_jobs.py) lifts a static routine together
with the two thunks that pass mode 0 or 1 and priority `0xffff`. Use
a fresh work directory. Set `RAC6_DISC_ELF` to the disc ELF and
`RAC6_CELL` to the root of the qualified compiler.

```sh
python tools/ppu_jobs.py --work work/jobs \
    --address 48D748 --address 4BE000 --address 557A20 --address 595308 \
    --address 5BC838 --address 5BDAE0 --address 5C1E80 --address 5C98F0 \
    --address 5CB898 --address 5CDC70 --address 5CFC58 --address 5EF558 \
    --address 5FB1E8 --address 6076B8 --address 608AB8
python tools/verify_bodies.py --disc-only --src work/jobs/drafts --tsv work/jobs/drafts.tsv
```

The registration sites and job header fields can be cross-checked against
[Qwark's Awakening](https://github.com/undecuple/qwarks-awakening/blob/7c2ad813e493e1dca8b9886ee325df969e186550/data/titles/tods_spu_jobs.json).
The lift reads the supplied ELF independently. It follows both thunks,
checks the mode and priority on every path and recovers storage calls
in their observed order. A call can take an additional zero or a name
and a flag. Release must use the same handle as registration. A call
through a TOC-adjusting stub keeps that direct target at link time.

The stored size is passed as an absolute linker symbol. The lift checks
the file-backed range, job header and entry point. If the count is large
enough to look like a mapped PPU address, this form also requires a
footprint 32 bytes larger than the count and the job marker in the next
128-byte-aligned header. This is a condition on this layout only.
A high base and signed low displacement are combined in bytes.

At [`0x5CB898`](../src/text/unit_5CB898.cpp), the handle occupies two
words immediately before the queue. Both addresses are also used by
`0x5CBAA0`. A one-element member array with an empty constructor gives
the observed scheduling of the capacity load. Its scalar control first
differs at `0x5CB8F0`. The source form remains a hypothesis. At
`0x5EF558` and `0x5FB1E8`, the constructor actually traverses 251 and
256 entries respectively. Each round clears a halfword and a word
in an eight-byte entry.

A `BSS` line places one defined object in the disc's writable zero-fill
range. Both the probe link and the final link place its section. The
gate checks the symbol name, object type, address, size, section and
a TOC reference to it. No BSS bytes count as code or replace file data.
The code claim covers the routine, including an alignment word only
where present, and two 16-byte callers.

For each directory under `work/jobs/controls`, repeat the verifier
command with that directory as `--src` and a separate TSV. The main
routine must fail each applicable control. Vary the image, count in
bytes, state, TOC slot, registration target and register renaming.
For the corresponding layouts, also test the first storage capacity,
the BSS extent, a scalar handle, the number of array entries with its
following field, and the initial value of a field. A parse error or a
failed build provides no comparison.

The [double registration](../src/text/unit_51F6F0.cpp) is written
separately. It sets four fields before registering two different
images and releases the handles in reverse order. Check it with
`python tools/verify_bodies.py --disc-only unit_51F6F0.cpp`.

### Raw SPU images and the follow camera

The [raw SPU loader notes](https://github.com/undecuple/qwarks-awakening/blob/7c2ad813e493e1dca8b9886ee325df969e186550/tools/spu/tods_raw_spu.json)
identify the setup and parameter routines. The bound in `0x5AB198`
and both index calculations give 16 instances of stride `0x280`.
[`raw_spu.h`](../src/text/raw_spu.h) records the shared fields.
The word lifter keeps the image-relative offset as an integer.
For `0x5AAEA0` the image address is widened before adding the offset
and header length, and the output receives the low word. Setup
increments a word in the same global after a call. Its source requires
`-fno-strict-aliasing`. Removing it first differs at `0x5AB1A9`.

The [camera observations](https://github.com/undecuple/qwarks-awakening/blob/7c2ad813e493e1dca8b9886ee325df969e186550/port/rc/tods/tods_mouse_look.inc)
identify the two calls at `0x70E84` and `0x70E9C`. The branch lifter
can recover a common scale and select the sign before multiplying when
two returns differ only by that sign. The shared camera fields are in
[`follow_camera.h`](../src/text/follow_camera.h). The pitch routine
was written separately from the measured branches and TOC constants.

```sh
python tools/verify_bodies.py --disc-only sub_5AAEA0.cpp sub_5AB198.cpp sub_6D4D8.cpp sub_6D548.cpp
```

These are disc placements. None of these results establishes a package
placement or a complete source rebuild.

### Indexed constant tables

For a leaf that returns an element of a read-only array, the width of the
indexed load must agree with the scale of the input index. The lifter
checks the global's alignment and confirms that a complete element lies
in an allocated, non-executable, read-only section. The C declares the
array as external. Its address and the compiled access are verified.
The array's contents remain in the retail image.  The same holds for a
constant object that several entries of the TOC hold, and for a table
to whose address the code adds a variable (docs/ABI.md, what a TOC entry
holds): the header's `Global` line gives the address.

## 2. The placement gate

**Question:** does the body hold at every place the game puts it?

A function can be instantiated more than once: in a table, in a loop, in a
different module. Every placement that the review covers must own its
retail bytes, and no two placements may own the same range.

The placement table lives in `config/` and is generated by the tooling, not
by hand.

## 3. The complete-program gate

**Question:** does the whole program still match?

The complete build is compared with the retail program, byte for byte, and
its hash with the pinned retail hash. Only this gate promotes a body into
the project's count.

Until a PPU compiler and its options are qualified, this gate is **closed**.
That is a fact about the project, not a failure of a particular attempt, and
it is why no percentage is published as a match of the program: the
share of the catalogue ByteMatch shows is not one ([EVIDENCE.md](EVIDENCE.md)).

### The first step: the composition

[`tools/rebuild_program.py`](../tools/rebuild_program.py) composes the
executable from the accepted bodies.  It starts from a copy of the retail
executable, writes into it every byte the sources claim - the code of each
body, from the linked candidate the body gate kept, and the TOC entries of
the bodies that read the TOC - and compares the result with the retail
executable, as a whole and by its SHA-256:

```sh
python tools/verify_bodies.py ... --keep work/gate
python tools/rebuild_program.py --gate work/gate [--disc ...] [--package ...]
```

It refuses two owners for one byte: two extents that overlap, or two TOC
entries at one address that do not hold the same bytes; and it compares
the retail executable it was given with the hash
[`config/target.json`](../config/target.json) pins for it.

Its first run (8 December 2026), on the candidates of the 588 bodies:

| Build | From the candidates | From the retail executable | Result |
|---|---|---|---|
| the disc | 588 bodies, 5,876 bytes, and 34 TOC entries, 136 bytes | 10,917,388 bytes of 10,923,400 | **the retail executable**, SHA-256 `4e479829...3732c0`, the pinned one |
| the package | 291 bodies, 3,436 bytes | 11,155,260 bytes of 11,158,696 | **the retail executable**, SHA-256 `f9575301...9df65f`, the pinned one |

With 696 bodies on the disc, 9,764 bytes from the candidates, the
result is the same: the pinned retail executable.  With 1,570 bodies on
the disc, 40,376 bytes, and 693 in the package, 14,196 bytes, both
results are still the pinned retail executables; with 2,010 on the disc,
42,188 bytes, and 740 in the package, 14,416 bytes, again.  With 2,349
bodies on the disc, 54,992 bytes, and 263 TOC entries, 1,056 bytes, and
the package's 740 unchanged, both results are the pinned retail
executables.

No extent overlaps another, and no TOC entry has two values.  The control
fails as it should: the same run with one byte of one body's code and
one byte of another's TOC entry changed gives an executable two bytes
away from the retail one, and exits with an error.

What that shows is that the claims hold **together**: each byte has one
owner, every body lands at its own extent, and the composition of all of
them is still the retail program.  What it does not show is that the
program can be built.  Every byte no source claims still comes from the
retail executable, so this is the assembly-fallback baseline of rule 2 of
[AGENTS.md](../AGENTS.md), and it earns no C credit; the gate needs the
remaining functions, the data, the SDK's libraries and the link of the
whole program, and it stays **closed**.

### The counts

[`tools/progress.py`](../tools/progress.py) counts what the gates accept,
in the format of [objdiff](https://github.com/encounter/objdiff)'s
progress report (`build/progress/report.json`, not committed): the bodies
and their bytes, per build and per kind.  The report is the disc's and
covers its whole catalogue - each accepted body a unit of its own, the
functions no source claims grouped by 64 KB of the text segment, each
sized up to the next start - with objdiff's sixteen measures in full.
The checks of every push upload it as the artifact `BCUS98127_report`,
which [ByteMatch](https://bytematch.dev/llesieur99/rac6-totd-decomp)
reads from the pushes to `master`; the share it shows is a share of the
catalogue, not a match of the program ([EVIDENCE.md](EVIDENCE.md)).
With `--check` the tool fails when a document states other counts than
the tree's, or when a file of `src/text` has no row in
[src/README.md](../src/README.md); the checks of every push and every
pull request run it.

## What a closed gate means for the work

The gates are not a reason to stop. They are the order of the work:

* the body gate teaches what the compiler does with a given source, which is
  what every later step needs;
* the placement gate teaches what the game does with the function, which is
  what the naming needs;
* the complete-program gate is the only thing that can be called a match.

A claim that does not pass a gate is written down as what it is: an
attempt, a measurement, a hypothesis.
