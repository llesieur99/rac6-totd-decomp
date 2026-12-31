# Where the project stands

> **The target changed on 8 December 2026**: it is now the retail disc,
> `BCUS98127` v02.00, and the package below is the second build.  The 34
> bodies match in both builds.  See [TARGET.md](TARGET.md).
>
> **The leaves** (8 December 2026): the first bodies measured on the disc
> are leaf functions: **100 byte-exact bodies**, each matched in both
> builds.
>
> **The other leaves** (8 December 2026): 357 more leaves are promoted:
> 457 bodies on the disc then, 291 of them matched in the package too.
>
> **The gate is public** (8 December 2026): `tools/verify_bodies.py` runs
> every claim again from the repository - 457/457 on the disc, 291/291 in
> the package, that day.  Its first run corrected two extents claimed past
> the body and the disc's stub count.  See [GATES.md](GATES.md) and
> [TARGET.md](TARGET.md).
>
> **The first TOC reads, and the sibling's bodies** (8 December 2026):
> the first functions that read the TOC (34) and the bodies of the
> sibling project that this target's compiler turns into this target's
> bytes (97) are promoted: 588 bodies on the disc then, 291 of them
> matched in the package too.  The gate ran them all
> again: 588/588 on the disc, 291/291 in the package.  See
> [src/README.md](../src/README.md).
>
> **`-frename-registers`** (8 December 2026): the link register's other
> registers come from a flag of the file, `-frename-registers`, with the
> unpatched compiler; 108 wrappers are promoted with it: 696 bodies on
> the disc then, 291 of them matched in the package too.  9,569 of the
> disc's functions with a frame keep the link register out of `r0`: the
> flag is what they need.  See [COMPILER.md](COMPILER.md#the-link-register).
>
> **The lifter** (8 December 2026): 874 of the ready functions are
> promoted: 291 from 21 source forms, 583 from a lifter that writes
> straight-line code - leaves, and functions with calls - as C, in
> variants a batch compile screens against the disc before the gate:
> 1,570 bodies on the disc then, 693 of them matched in the package too.  See
> [src/README.md](../src/README.md).
>
> **The twins** (8 December 2026): the 440 twins - functions whose bytes
> are those of an accepted body, with no call - are promoted, each with
> the code of its twin, renamed: 433 empty functions and seven short
> leaves:
> 2,010 bodies on the disc then, 740 of them matched in the package too.
> See [src/README.md](../src/README.md).
>
> **On ByteMatch** (8 December 2026): the checks of every push upload the
> disc's report in objdiff's format, and
> [bytematch.dev](https://bytematch.dev/llesieur99/rac6-totd-decomp)
> shows from it the share of the catalogue the accepted bodies cover - a
> share of the catalogue, not a match of the program
> ([EVIDENCE.md](EVIDENCE.md)).
>
> **The stubs** (8 December 2026): the linker put TOC-adjusting stubs
> between the functions too, in five groups, and the system libraries
> are called through import stubs of another shape; the tools took only
> the table before the first function, so 646 functions of the disc's
> catalogue seemed to call into the middle of a function.  The gate,
> `tools/todo.py` and `tools/try_body.py` now take every stub of the text
> segment - 2,452 on the disc - and 645 of the 646 are ready.  The rule
> is exact: 51,557 calls go to a stub, all with the TOC restore, and none
> of the 40,179 others has it.  See
> [ABI.md](ABI.md#the-stub-groups-and-the-import-stubs).
>
> **The lifter reads the TOC** (8 December 2026): 339 functions are
> promoted on the disc only: 229 that read the TOC - 203 the address of a
> global of the writable data segment, 26 a float constant - from the
> lifter, which now reads the TOC, and 110 of the functions the stubs
> made ready, which call through them: 2,349 bodies on the disc then,
> 740 of them matched in the package too.  See
> [src/README.md](../src/README.md).
>
> **The tools** (8 December 2026): the compiler's recipe is in the
> repository and rebuilds a compiler that passes the gate
> ([COMPILER.md](COMPILER.md)); `tools/try_body.py` tries one source
> against one address, `tools/todo.py` sorts what is left, and
> `tools/progress.py` writes the counts - and the report ByteMatch reads -
> and checks that the documents state them.  `tools/rebuild_program.py`
> composes the executable from the accepted bodies: a first step toward
> the complete-program gate, which stays closed ([GATES.md](GATES.md)).
> `tools/lift_bodies.py` is the lifter's chain: it lifts straight-line
> functions to C, screens the variants against the retail bytes, writes
> the drafts and their negative controls, and, after the gate, the files
> of src/text.  Run again on the list the 339 bodies above came from, it
> writes their 339 files again, byte for byte.  The decoded instructions
> and the drafts stay in `work/lift/`.
>
> **What the lifter misses** (8 December 2026): the closest variant of
> each lifted function that does not match is compiled and compared with
> the disc word by word (`ppu_screen.screen` with `detail`, and
> `ppu_screen.differences`).  A register written before a call can be a
> temporary rather than an argument, so the lifter now tries one and two
> arguments less too, after its other variants, and **55 functions are
> promoted** with it, on the disc only.  The project had 2,404 bodies
> on the disc then.  A call to a
> routine of the function's own file is reproduced when the callee is
> declared hidden, and those functions wait for the routine (see *What
> is left, and why*).  **Most of the rest is C++.**  Of the 4,135 lifted
> functions whose variants compile, 1,988 store an address read from the
> TOC at offset 0 of their first argument - the pointer to a virtual
> table - and differ in the register that carries it, or in a second
> store through the zero-extended pointer: they are constructors and
> destructors.  Compiled as C++, `struct A { virtual ~A() {} };` and
> `struct B : A { virtual ~B(); };` give `B::~B() {}` the disc's code at
> 0x15828 exactly, with both flag sets of the family, and the sixteen
> shapes the constructors and destructors of a small family of class
> hierarchies compile to are the code of 1,476 of the functions left on
> the disc, TOC displacements and call targets aside; the deleting
> destructors among them call one of a few routines, 463 of them the one
> at 0x13D20.  The gate compiles C, and one function per file: C++
> sources, with the function chosen by its symbol, are the next step.
>
> **C++ in the gate** (8 December 2026): a `.cpp` file claims its
> functions by symbol - a `Symbol` line, then the function's `Address`,
> `Extent` and `Package` - and the gate compiles it with
> `-ffunction-sections` and links each claimed function's section at its
> address ([GATES.md](GATES.md)).  The first is a class: the override at
> 0x157D8 and the two destructors at 0x15828 and 0x15838, 140 bytes,
> byte-exact on the disc with their TOC entry; the project had 2,407
> bodies on the disc then.  The
> override needs `-fno-strict-aliasing`: without it the reload of the
> link register moves ahead of the store to the object.  With that flag
> added, 2,400 of the 2,404 C bodies still match; the four others are
> stores and copies whose order, or a second load, the strict rule lets
> the compiler change, and for one of them a form that reads the word
> first matches with the flag and without.  Of the 4,038 closest
> variants of the functions the lifter misses, 35 match with the flag
> added.  The flag is a file's, like `-frename-registers`.
>
> **The strict aliasing rule off in the lifter** (8 December 2026): the
> lifter's chain tries the two `-O2` flag sets again with
> `-fno-strict-aliasing`, for the functions none of whose variants
> matches without it ([COMPILER.md](COMPILER.md), aliasing).  92 more
> functions match on the screen; 65 of them are written as drafts, the
> gate matches all 65, and **they are promoted**, on the disc only, each
> failing without the flag.  The project had 2,472 bodies on the disc
> then.  The other
> 27 are set aside for the reasons the chain gives: seven call a routine
> of their own file, one has TOC entries that do not follow each other,
> and 19 name an address outside the writable data or are functions the
> package table places.
>
> **The destructors of 699 classes** (8 December 2026): a chain of its
> own, [`tools/class_bodies.py`](../tools/class_bodies.py), finds the
> classes through the vtables of the disc - their first two slots hold
> the descriptors of the destructor of the complete object and of the
> deleting one - and drafts each class in every form of hierarchy its
> stores allow: the root's store is the one the compiler keeps, and how
> deep the inline destructors go shows in the registers.  The gate
> matches exactly one form for each of 699 classes, and **1,355
> functions are promoted**, on the disc only, 50,240 bytes, one C++ file
> per class; the 185 classes the files share are declared once, in
> `src/text/classes.h`, the bases whose vtables come from other files
> with a key function.  The slot moved by one entry and the vtable an
> entry holds moved by four bytes fail on all 1,355, `operator delete`
> moved by four bytes on all 671 deleting destructors, and so does the
> same source without `-frename-registers`.  Not written: 118 bases
> (their destructors need the file of their key function), 23 classes
> whose TOC entries do not follow each other, 30 of other forms or
> another routine than `operator delete`, and 59 the gate matches in no
> form ([src/README.md](../src/README.md)).  The project had 3,827
> bodies on the disc then.
>
> **Branches** (9 December 2026): the lifter writes functions with
> conditional branches too ([`tools/ppu_branch.py`](../tools/ppu_branch.py)).
> It cuts a function into basic blocks, lifts each path from the entry
> to a return, keeps the function only when every block does the same
> on every path through it, and writes the paths back as `if` and
> `else`: `&&` and `||` for the tests that lead to one side, a `return`
> inside a side, a variable for a value the paths return after they
> meet, and a structure for an object whose fields the code reaches
> through one pointer.  Of the 13,382 functions of the ready and toc
> classes with a conditional branch, 1,505 are lifted and the screen
> matches 364; 271 are written as drafts, the others set aside for the
> chain's reasons (58 call a routine of their own file), and the gate
> matches 270: **they are promoted**, on the disc only, 17,324 bytes.
> Their controls fail on every file: the first test's relation reversed
> (0 of 270), the slot moved by one entry and every entry's content
> changed for the 60 that read the TOC, a callee or a field offset moved
> by four bytes for 206 of the others, and the same source without
> `-frename-registers` (0 of 189) or without `-fno-strict-aliasing` (0
> of 15).  At `-O2` the compiler aligns on eight bytes a label only a
> branch reaches, and the section of such a function ends with a `nop`
> the assembler adds; the disc has it, and the extent of 37 of the 270
> takes it in ([COMPILER.md](COMPILER.md), the alignment of labels).
> The screen now compiles each candidate in a section of its own, as
> the gate does: where a function fell in a unit moved its labels.  What
> the lifter gives up on, of the 13,382: a loop (6,771, and 953 more
> that count down the count register), a call through the count
> register - a virtual call - or a jump table (2,056), a value kept on
> the stack or a TOC use it does not read (803), and instructions it
> does not read yet.  The project had 4,097 bodies on the disc then.
>
> **A block after the return, and loops** (9 December 2026): the
> lifter takes two more shapes of branches.  The compiler puts the rare
> side of a test after the return and jumps from it back to where the
> paths meet: a jump back is a loop only when the jumps make a cycle,
> and such a side is an `if` like any other.  Of the 9,323 functions of
> the ready and toc classes with a branch that goes back, or leaves the
> function before its end, the lifter takes 704 and the screen matches
> 338; 272 are written as drafts, the others set aside for the chain's
> reasons, and the gate matches all 272: **they are promoted**, on the
> disc only, 24,624 bytes.  240 of them test their two arguments
> against 1 and `0xFFFF` and construct one global, the shape of the
> function GCC writes for the static objects of a file.  A loop is
> lifted apart: the rest of the function sees it as one block, the
> paths of its body give the values a round hands to the next - the
> loop's variables -, and the loop is written as `for` when it counts
> down the count register, `while` when its test comes first and
> `do` ... `while` when it comes last.  Of the 2,643 functions whose
> blocks make a loop, the lifter takes 211 and the screen matches 24;
> 22 are written as drafts, the gate matches 21, and 20 **are
> promoted**, 1,408 bytes (one is set aside: a line of its code does
> not fold within 79 columns).  The controls fail on every file: the
> relation of the first test or of the loop's test reversed (0 of 272,
> 0 of 22), the slot and the entries of those that read the TOC (0 of
> 253, 0 of 8), a callee or a field offset moved by four bytes for the
> others (0 of 19, 0 of 14), and the same source without
> `-frename-registers` (0 of 269, 0 of 14) or without
> `-fno-strict-aliasing` (0 of 1).  The head of a loop is aligned on
> eight bytes like the label after a return, so the section of a loop
> of an odd number of words ends with a `nop` the disc has: ten of the
> 20 take it in, and 255 of the 272 ([COMPILER.md](COMPILER.md), the
> alignment of labels).  The screen now measures that `nop` in the
> object it compiles.  What the lifter gives up on, of the 2,643: a
> loop whose test does not end it (453), more paths than it follows
> (420), a way out of the loop that meets the code after it elsewhere
> than at a return (326), a value kept on the stack or a TOC use it
> does not read (269), a loop inside another (246), and instructions it
> does not read yet.  The project had 4,389 bodies on the disc then.
>
> **The functions of one file** (11 December 2026): run again on the
> 4,618 functions they lift on the disc, the lifter's chains match 804
> on the screen, and set aside 375 of them because they call a routine
> of their own file: the call has no `nop` after it, or ends the
> function as a jump, which the compiler writes only for a callee it
> knows to bind locally - one defined in the same file.  A chain of its
> own, [`tools/unit_bodies.py`](../tools/unit_bodies.py), joins the
> functions through those calls and writes each group in one C file
> that claims every function by symbol, compiled once with
> `-ffunction-sections` and linked with each function at its address
> ([GATES.md](GATES.md)).  Of 251 groups whose every function a chain
> matches or src/text claims alone, the gate matches every function of
> 244 under one set of flags of the family: **488 functions, two in
> each file, 244 of them new**, on the disc only, 4,176 bytes; the 244
> others were claimed alone before, with the same code, and their
> files are replaced.  240 of the files are the pair GCC writes for the
> static objects of a file: the routine that tests its two arguments
> against 1 and `0xFFFF` and constructs the objects, and the function
> that calls it with those two values.  The controls fail on every
> file: the first test's relation reversed (244 files), the slot moved
> by one entry and every entry changed (241 files, 482 of 482
> functions), a callee moved by four bytes (3 files), and the same file
> without `-frename-registers` (244 files, 248 of 488 functions) or
> without `-fno-strict-aliasing` (one file).  Seven groups match under
> no set of flags, and are set aside.
>
> **More instructions** (11 December 2026): the lifter reads the indexed
> loads and stores (`lwzx`, `stwx` and the others: `p[i]`), `not`,
> `neg`, `addis`, `subfic`, `andc`, the signed division by a power of
> two (`srawi` then `addze`), the fused multiply-adds of floats, the
> shifts of doublewords (`sld`, `srd`, `sradi`, and `rldicl` by 32 for
> the high word), and a float compare whose equal bit a `cror` merges
> with the less-than or the greater-than bit (`<=` and `>=`).  Of the
> 1,768 functions on the disc the lifter gave up on for one of them,
> it now takes 723, and the screen matches 51; 44 are written as
> drafts, the others set aside for the chain's reasons, and the gate
> matches all 44.  **40 are promoted**, on the disc only, and one more
> function with a loop from the chains run again (two others: the gate
> refuses one, a line of the other's code does not fold within 79
> columns): 41 files, 2,088 bytes.  Four are set aside for the same
> reason: expressions on one line - two squared distances, and two
> masks of sums - that the text does not fold.  The controls
> fail on every file: the first test's relation reversed (0 of 23), the
> slot moved and the entries changed (0 of 27 each), a callee or a
> field offset moved by four bytes (0 of 19), and the same source
> without `-frename-registers` (0 of 21).  The project had 4,674
> bodies on the disc then.
>
> **The frame, and calls through a pointer** (11 December 2026): the
> lifter keeps the frame - a local whose address the code takes, written
> as a variable or a structure, and an argument the code stores in its
> home and hands over by address, written `&p0` - and reads a call
> through a pointer: the descriptor's first word moved to the count
> register, its second into `r2`, the caller's TOC saved at `0x28(r1)`
> around the `bctrl` ([ABI.md](ABI.md), a call through a pointer).  It
> is written as a call through a function pointer, cast to the type the
> code shows; most are the virtual calls of the C++ code, the pointer
> read from the object's table.  Of the 913 functions without a branch
> the lifter gave up on for a value of the stack or a use of the TOC
> register, it now takes 462, and the screen matches 113; 91 are written
> as drafts, the others set aside for the chain's reasons (14 call a
> routine of their own file), and the gate matches all 91.  Of the 5,218
> functions with branches it gave up on for the same reasons or for a
> branch through the count register, it takes 1,149, and the screen
> matches 243; 203 are written as drafts (35 call a routine of their own
> file), the gate matches all 203, and 202 are written (a line of the
> other's code does not fold within 79 columns).  With them, 14 more
> groups of the functions of one file match ([GATES.md](GATES.md)): 31
> functions, 14 of them new, and 17 files written alone are replaced; a
> parameter a function hands unchanged to a routine of its file takes
> the type of the routine's parameter, as the disc shows: as an integer,
> the compiler would extend it at the call.  **307 bodies are
> promoted**, on the disc only, 39,108 bytes.  The controls fail on every
> file: the first test's relation reversed (0 of 203), the slot moved and
> the entries changed (0 of 32 each), a callee or a field offset moved by
> four bytes (0 of 262), and the same source without
> `-frename-registers` (0 of 287) or without `-fno-strict-aliasing` (0
> of 26); each control of the files of one source file's functions
> refuses at least one of their functions.  What the lifter gives up on
> among them: a float a call returns (503), a test of a call's result on
> 64 bits (`cmpdi`), the conversions between floats and integers, and
> more paths than it follows.  The project had 4,981 bodies on the
> disc then.
>
> **Floats, the TOC's order, strings and functions' addresses** (11
> December 2026): the lifter reads a float a call returns, in `f1`, and
> the floats a call takes - each argument takes a doubleword of the
> parameter area, and a float goes in the next floating point register,
> leaving its doubleword's integer register unused ([ABI.md](ABI.md),
> floats among the arguments).  It reads the conversions between floats
> and integers, which go through a doubleword of the stack, and tries a
> function with a `fsel` or a square root in line with `-ffast-math`,
> the only option that writes them ([COMPILER.md](COMPILER.md), fast
> math); 1,624 functions of the disc have one.  The chain's drafts take
> four more kinds of function ([ABI.md](ABI.md), what a TOC entry
> holds): TOC entries the code reads in another order than the TOC lays
> them, claimed from the lowest; a global of the data section of the
> TOC's own segment, which the chain had refused with the rest of that
> segment; a string, written as the literal - the header's `Strings`
> line places the file's strings, and the gate compares their bytes with
> the disc's -; and the address of a function, written as its name -
> the header's `Function` line places the name at the function's
> descriptor, which the gate checks is the function's
> ([GATES.md](GATES.md)).  **173 bodies are promoted**, on the disc
> only: 55 that take or return floats, 25 whose entries the TOC lays in
> another order, 46 that name a global of that data section, 21 with
> strings, 23 that take a function's address (seven of them with
> strings too), two of `-ffast-math`, and a group of the two functions
> of one file, one of them new, which replaces the file the other was
> written in alone.  The controls fail on every file: the slot moved
> (0 of 164) and the entries changed - a global by four bytes, a float
> by one unit in the last place, a descriptor and the strings by eight
> bytes - (0 of 164), a callee or a field offset moved by four bytes (0
> of 23), the first test reversed (0 of 29), one character of a string
> changed, which leaves the code and the entries as they are (0 of 37,
> each refused by the comparison of the strings), and the same source
> without `-frename-registers` (0 of 137), without
> `-fno-strict-aliasing` (0 of 31) or without `-ffast-math` (0 of 2);
> the group's controls each refuse one of its functions at least.  What
> is left among them: the strings a function shares with the other
> functions of its file, which the disc lays among its own, and those
> the compiler writes in another order than the disc's - the order of
> their first use in the source.  Of the functions of the disc not yet
> claimed, 2,685 are kept out by their strings alone, 716 by a constant
> object of the read-only data and 567 by a function's address.  The
> project had 5,154 bodies on the disc then.
>
> **A file's own TOC** (11 December 2026): 78 files of the disc keep a
> TOC of their own (`-mminimal-toc`, [ABI.md](ABI.md), a file's own
> TOC): their functions read one entry of the TOC, a pointer 0x8000 past
> the start of the file's entries, which the compiler writes in a
> section of the file's own in the order of their first use.  The lifter
> reads a load through that pointer as the entry it names and tries
> those functions with `-mminimal-toc`; the header's `File TOC` line
> places the file's entries, and the gate compares their bytes with the
> disc's ([GATES.md](GATES.md)).  A function written alone lays its
> entries from the start of the file's, so the chain claims those whose
> entries are the first of the file's, and the unit chain joins the
> functions of such a file from the first that reads it on.  A match at
> `-O1` is claimed too, with the same source at `-O2` as a control.
> **12 bodies are promoted**, on the disc only, eight at `-O2` and four
> at `-O1`.  The controls fail on every file: the slot moved and the
> entries changed (0 of 12 each), one character of a string changed (0
> of 4), the same source at `-O2` (0 of 4) and without `-mminimal-toc`
> (0 of 12).  What is left among the 889 functions of those files: the
> entries after the first, which only the functions before them in the
> file lay, and the functions the first ones of a file wait for.  The
> project had 5,166 bodies on the disc then.
>
> **Where a function ends, and what a call hands over** (11 December
> 2026): the module descriptor names 1,774 functions that no method of
> the catalogue finds, and 1,663 of them fell inside the extent the work
> list gave the function before them - 643 extents ran over one function
> or more, which no source can match; six more ran over the linker's
> stubs.  `tools/todo.py` now ends a function at the next start of the
> catalogue or of the descriptor, or at the first stub after it
> ([TARGET.md](TARGET.md)), and lists the descriptor's other functions:
> 2,404 functions took a new extent.  At a call, the lifter now tries
> first the number of arguments the callee's own code reads, measured
> over the listing by `tools/ppu_arity.py` ([ABI.md](ABI.md), a
> routine's arity): the caller's temporaries in the registers past them
> are not arguments, and a body says so when the measure decided it.  A
> routine of a file that a caller hands more arguments than it reads
> takes them all in the unit chain.  **751 bodies are promoted**, on the
> disc only: 326 functions alone, and 209 files that join 427 functions
> of one source file, two of which were claimed alone before.  The
> controls fail on every body: for the functions alone, the TOC slot
> moved and the entries changed (0 of 80 each), another constant (0 of
> 158), the test inverted (0 of 46), one character of a string changed
> (0 of 2), the same source at `-O2` (0 of 4), without
> `-frename-registers` (0 of 165), without `-fno-strict-aliasing` (0 of
> 38) and without `-mminimal-toc` (0 of 2); for the files of several
> functions, each control fails on at least one function of the file.
> 87 functions alone, empty functions among them, have nothing a
> control could change.  Left aside: 15
> functions that call an empty routine of their file (the compiler
> drops a call to an empty function it can see, and keeps it only when
> the routine's body empties late, as a loop over a static array of
> objects whose constructor does nothing does in C++).  The project had
> 5,917 bodies on the disc then.
>
> **Named fields, conversions and structs by value** (11 December 2026):
> a field the code reads and writes back through one pointer, and a
> global's field, keep their offset in the access only when the source
> names the field of a struct: written as a pointer plus an offset, the
> compiler computes the address apart, or takes a TOC entry for the
> global plus the offset ([GATES.md](GATES.md)).  The lifter of code with
> branches names the fields, and `lift_bodies.py lift --fields` gives it
> the functions without a branch too.  The lifter also reads a signed
> integer converted to a float, which the compiler rounds to 53 bits
> first and branches around, as one conversion; a struct of four words
> built in two registers, or read whole, as a struct value
> ([ABI.md](ABI.md)); a word shifted right and zero-extended in one
> `rldicl`; and bits cleared by a rotation, a mask and the rotation back.
> The plans of a function with branches come with the fewest choices off
> their first value first, the calls of one callee agree on one
> prototype, and a register the caller wrote and nothing read before a
> call is an argument ([ABI.md](ABI.md), a routine's arity).
> **739 bodies are promoted**, on the disc only: 737 functions alone,
> and two files that join a function and the routine of its file,
> claimed alone before.  The controls fail on every body: the TOC slot
> moved and the entries changed (0 of 506 each), another constant (0 of
> 237), the test inverted (0 of 204), one character of a string changed
> (0 of 1), the same source at `-O2` (0 of 50), without
> `-frename-registers` (0 of 571) and without `-fno-strict-aliasing` (0
> of 153); for the two files, each control fails on at least one of
> their functions.  Four leaves of floats at `-O2` have nothing a control
> could change.  Two square roots of a sum of squares, tried with
> `-ffast-math`, match without it too, and are claimed without it
> ([COMPILER.md](COMPILER.md), fast math).  The lifters, run again on
> 300 functions without a branch and 200 with branches that matched
> before, match them all.  The project had 6,656 bodies on the disc
> then.
>
> **Bases declared with a key function** (11 December 2026): the
> destructors of a class below a middle class store two vtable pointers,
> the middle class's and the root's, read from two TOC entries.  The
> compiler writes a file's entries in the order its functions first name
> them; a class whose destructor is inline and that has no key function
> has its vtable and its destructors emitted in every file that needs
> them, and those destructors name the root's vtable first.  On the
> disc, the middle class's entry comes first: the classes between the
> middle class and the root, whose stores are dropped, have a key
> function in another file.  Declared so,
> [`class_bodies.py`](../tools/class_bodies.py) drafts the destructors
> of 33 classes that match, the destructor of the complete object and
> the deleting one each: **66 bodies are promoted**, on the disc only.
> The controls fail on every file: the TOC slot moved and the vtable an
> entry holds moved (0 of 66 each), and the callee moved, on each
> deleting destructor (0 of 33; the other destructor calls nothing).
> The class files already in the tree still match with the classes of
> their hierarchies declared so, and match as they are: their code does
> not tell the two declarations apart.  The project had 6,722 bodies on
> the disc then.
>
> **Destructors the module descriptor bounds** (11 December 2026): the
> class tool sized each destructor with the starts of the catalogue
> only, and the catalogue lists one start for many short functions that
> follow each other; a destructor it does not bound within 24
> instructions is not read.  Bounded, as `tools/todo.py` bounds them,
> with the starts the module descriptor names too, 137 more classes are
> read.  A class below one that has a file of its own is set aside:
> `classes.h` would declare that class with its destructor inline, and
> its file defines it (8 classes).  The destructors of 136 classes
> match, both of each class, in the forms the class chain drafts.  41 of
> those classes had a file that claimed one destructor only, which
> [`class_bodies.py --complete`](../tools/class_bodies.py) writes again
> with both: **231 bodies are promoted**, on the disc only.  The
> controls fail on every file: the TOC slot moved and the vtable an
> entry holds moved (0 of 272 each), and the callee moved, on each
> deleting destructor (0 of 136).  The project had 6,953 bodies on the
> disc then.
>
> **Variables where paths meet, and more of the stack** (11 December
> 2026): where the paths that meet at a block disagree on a value it
> reads, the lifter of code with branches also reaches the address of a
> load: the block loads once, through a variable.  Each path sets the
> variable at the end of the last block before where no path with
> another value goes on without setting it again, and a path that comes
> from a loop sets it after the loop ([GATES.md](GATES.md)).  A loop's
> variable the paths to the loop start from different values is set on
> each of them before the loop, and one a round sets before it reads it
> needs no value to start from.  The lifter follows up to 32 paths
> through a function.  It also reads sixteen bytes copied with `lvx` and
> `stvx`, the address of an argument taken before the argument is stored
> in its home, an argument of eight bytes read a word at a time - a
> struct passed by value -, the locals of a function with no frame,
> below the stack pointer, and the saved registers of a function in the
> paths of its loops.  A string too long for a line of 79 columns goes on
> in literals that follow each other, which C joins into the same bytes.
> **342 bodies are promoted**, on the disc only.  The controls fail on
> every body: the TOC slot moved and the entries changed (0 of 313
> each), another constant (0 of 28), the test inverted (0 of 342), one
> character of a string changed (0 of 5), without `-frename-registers`
> (0 of 338) and without `-fno-strict-aliasing` (0 of 6).  The project
> had 7,295 bodies on the disc, 740 of them matched in
> the package too; the other 6,555 are claimed on the disc only.
>
> **Packed-word setters** (11 December 2026). Nine leaves write a 64-bit
> word with a six-bit tag and a 58-bit payload. The payload can also be
> written as fields of 26 and 32 bits. Four bodies occur once in each
> executable. For the repeated bodies, incoming direct calls and calls
> through TOC-adjusting stubs distinguish the copies (see the source
> headers). The lifter also recovers a leaf that takes 16 bits from each
> of four words and packs them into a 64-bit return value.
> Two further leaves return a condition bit. With POWER4 tuning, one
> reproduces a floating-point comparison and the other a signed word
> comparison in both builds ([COMPILER.md](COMPILER.md#condition-field-results)).
> The lifter also recovers an inverted condition bit and can keep a
> comparison across intervening register operations. One unsigned
> comparison using an inverted bit is verified in both builds.
> In the functions of one source file, a caller can pass a byte pointer
> to a typed callee and still use byte offsets locally. The call uses
> the callee's type while the caller retains its byte view.
> The lifter recovers unsigned division by a constant when the high-word
> product and the shift give the exact quotient for every input word.
> A rotate-and-insert can be written as a C bit field. A doubleword
> written again through one of its two words uses a union for those
> overlapping accesses.
> When a callee receives an address plus an offset before it has been
> narrowed, the lifter can express the addition in an unsigned doubleword.
> The compiler then loads the base address from the TOC and adds the offset
> in a register. A same-file wrapper consisting of one branch forwards the
> target's arguments and return value.
> The same distinction applies to a returned address and an offset
> passed from an input register. Eight leaves return the full-width
> sum of a TOC-loaded address and a displacement. The literal reader
> distinguishes an offset within a string from a different object in
> the same read-only section.
> A large field can be addressed with a high displacement in a register
> and a low displacement in its load or store. The lifter recovers the
> combined byte offset. The address table also identifies globals whose
> TOC entries and referring functions are verified in both builds.
> The lifter can express an indexed load as an array access when the
> observed stride equals the element width. Read-only arrays carry an
> external declaration and their elements remain in the retail data.
> A shifted XOR immediate applies to the upper half of a word. The lifter
> also reads the adjacent subtract-with-carry and add-with-carry sequences
> that reduce a full doubleword to a zero-or-one comparison.
> The project had 7,568 bodies on the disc then.
>
> **Straight functions screened again** (11 December 2026): the 3,442
> functions without a branch that the lifter reads and no file claims
> are screened again, with the current lifter and with the screen that
> keeps compiling the other variants of a unit after the compiler
> rejects one or stops on it.  687 match in the screen.  Most of them
> cannot be written alone: 536 call a routine of their own file - the
> call has no `nop`, or is a jump - and
> [`unit_bodies.py`](../tools/unit_bodies.py) writes such a caller only
> with the routine it calls, which no chain matches for most of them;
> 124 read TOC entries that do not follow each other, a file's own TOC
> past its first entry, a reference outside a single string literal, or
> an address outside the writable data.  Of the 27 drafted alone, the
> gate matches 14; two groups of one file join 20 more with two
> functions src/text claimed alone (`unit_20CFD0.cpp`, `unit_463190.cpp`).
> **34 bodies are promoted**, on the disc only.  The controls fail on
> every body: the TOC slot moved and the entries changed (0 of 5 each),
> another constant (0 of 9) and without `-frename-registers` (0 of 14);
> the gate refuses each control of the two files on one function at
> least: the slot, the entries and without `-frename-registers` (both
> files each), the test reversed and without `-fno-strict-aliasing` (the
> one file with each).  The project had 7,602 bodies on the disc then.
>
> **The empty construction of static objects** (11 December 2026): GCC
> writes two functions for a C++ file that defines objects with a
> constructor, a routine that constructs them when its arguments are 1
> and `0xFFFF`, and a function that runs it at start-up, which hands it
> those values and jumps to it.  On the disc, 15 routines are a lone
> return whose caller still jumps to them.  Written in C, as the other
> pairs are, the call is dropped: the compiler finds the routine without
> effect.  An array of objects whose constructor is empty keeps it - the
> routine loops over the array when the compiler decides on the call, and
> the loop is removed after - and a single object does not.
> [`static_objects.py`](../tools/static_objects.py) finds the pairs on the
> disc and writes each as a C++ file that claims both functions by their
> GCC symbols; the gate matches the 30 functions and refuses each file
> with a single object instead of the array (its caller is then a lone
> return).  **15 bodies are promoted**, on the disc only; the 15 routines,
> claimed alone before as empty C functions, move into the new files.
> The project had 7,617 bodies on the disc then.
>
> **Fields through a pointer the code computes** (11 December 2026): a
> function that reaches a member of a structure, `&p->member`, and then
> the member's own fields, has the compiler compute the member's address
> once (`addi`, then `clrldi` to the 32-bit pointer) and keep each
> field's offset in the load or store that reaches it.  Written as byte
> arithmetic on a `char *`, the compiler computes the address of each
> field apart.  The lifter of code with branches now takes such a
> pointer as a base of its own: it names the fields read and written
> through it, at their displacements, and declares the pointer as a
> pointer to that structure.  Screened with `lift --fields`, 374
> functions without a branch that have the shape give 18 matches;
> **14 bodies are promoted**, on the disc only, 11 of them through such
> a pointer, and the gate refuses each control (4 with the TOC slot
> moved, 4 with the entries changed, 10 with another constant, 13
> without `-frename-registers` and 5 without `-fno-strict-aliasing`).
> The project had 7,631 bodies on the disc then.
>
> **The order of the stores, for the fields** (11 December 2026): the
> compiler's scheduler moves a store to a field past a store to another,
> so that the order of the code need not be the source's.  The
> straight-line lifter tries the orders of each run of stores between
> calls; the lifter that names the fields did not.  It now tries them
> too for a function with one path, the code's order first (24 orders at
> most).  The 356 functions of the screen above that did not match give
> 11 more; **11 bodies are promoted**, on the disc only.  The gate
> refuses each control, and the same source with the stores in the
> code's order (0 of 11): the order is the source's, not a choice the
> compiler would have made from any.
> The project had 7,642 bodies on the disc then.
>
> **Functions with branches screened again** (11 December 2026): the
> 7,070 functions with branches that the lifter builds and no file
> claims are screened again with the current lifter.  682 match in the
> screen.  Most cannot be written alone: 422 read TOC entries that do
> not follow each other - other functions of their file read the
> entries between them first, so that a function alone in a file lays
> them otherwise -, 201 call a routine of their own file, and 13 read an
> address outside the writable data, a file's own TOC past its first
> entry or a reference outside a single string literal.  Of the 44
> drafted alone, the gate matches 34.  Among the 2,368 other functions
> with branches that reach fields through a pointer the code computes,
> the screen of the fields gives 5 more.  Four groups of one file
> ([`unit_bodies.py`](../tools/unit_bodies.py)) join 6 more functions
> with four that src/text claimed alone, whose files they replace.
> **45 bodies are promoted**, on the disc only.  The gate refuses every
> control of the drafts - the TOC slot moved (0 of 36), the entries
> changed (0 of 36), another constant (0 of 14), a test reversed (0 of
> 50), a string changed (0 of 20), without `-frename-registers` (0 of
> 45) and without `-fno-strict-aliasing` (0 of 10) - and each control of
> the four groups on one function at least.
> The project had 7,687 bodies on the disc then.
>
> **TOC entries placed each at its slot** (12 December 2026): the
> compiler writes a file's TOC entries in the order of their first use,
> so a function of a file that holds others reads entries that the
> other functions read first, between its own; alone in a file, it laid
> them one after another, and none of the 422 such functions of the
> screen above could be written.  The header's `Slots` line now gives
> the slot of each entry the code reads.  The gate compiles the file to
> the compiler's assembly, gives each entry and each string literal a
> section of its own, places each entry at the slot that holds its value
> on the disc and each string at the address its entry holds there, and
> compares the code, the entries and the strings with the disc's
> (docs/GATES.md).  Of the 466 screened matches no file claimed whose
> entries do not follow each other, 430 are written alone; 29 call a
> routine of their own file, 5 read an address outside the writable data
> and 2 a reference outside a single string literal.  The same line
> serves the entries that follow each other in another order than the one
> in which the code first reads them: of the 17 such drafts the gate had
> refused, 15 match, and 13 are written (two quote a path of the authors'
> machine, which the repository's text does not take; the lifter now sets
> such a string aside).  **441 bodies are promoted**, on the disc only,
> besides the two of the next paragraph.  The gate refuses every control of the drafts -
> the slots moved (0 of 447), the entries changed (0 of 372), a string
> changed (0 of 383), a test reversed (0 of 408), without
> `-frename-registers` (0 of 443), without `-fno-strict-aliasing` (0 of
> 319) and without `-mno-sum-in-toc` (0 of 1).
>
> **The order of the stores, block by block** (12 December 2026): the
> lifter tried other orders of the stores for a function with one path
> only.  With `lift --orders`, it tries them for a function with more:
> one run of stores of one block in another order at a time, the other
> variants unchanged.  Of the 5,595 functions with branches of the
> screen above that no variant matched, 45 match so.  37 are drafted
> alone (5 call a routine of their own file, 3 a reference outside a
> single string literal); the gate matches 33, and 2 more with their
> TOC entries placed each at its slot.  **35 bodies are promoted**, on
> the disc only.  The gate refuses every control - the TOC slot moved
> (0 of 29), the entries changed (0 of 29), another constant (0 of 8), a
> test reversed (0 of 37), without `-frename-registers` (0 of 36) and
> without `-fno-strict-aliasing` (0 of 11) - and the same source with
> the stores in the code's order (0 of 40): the order is the source's.
> The screen now compiles again in halves a unit whose TOC outgrows the
> reach of its base.
>
> **The files of the later screens** (12 December 2026): the unit
> composer (`tools/unit_bodies.py`) joins again the functions of one
> file, over the matches of every screen: 16 files, 33 functions, 17 of
> them new; the 16 others, claimed alone before, are claimed by symbol
> now.  It gives too each TOC entry of a file its slot, when the file's
> entries do not follow each other or its code first reads them in
> another order than the disc lays them: 3 files more, 8 functions, 4 of
> them new.  **21 bodies are promoted**, on the disc only.  Every
> control file holds a function the gate refuses: a test reversed (19
> files), the TOC slot moved (18), the entries changed (18), another
> constant (1), without `-frename-registers` (19) and without
> `-fno-strict-aliasing` (2).  533 groups wait on a routine of their
> file that no chain matched.
>
> **Destructors whose TOC entries are apart** (12 December 2026): the
> class chain (`tools/class_bodies.py`) set aside a class whose
> destructors read TOC entries that do not follow each other; other
> functions of the game's file read the entries between them first.
> It now drafts such a class with a `Slots` line, which the gate places
> each entry at, and without the keyed forms: those differ from the
> others by the order of the entries alone, which the gate then does not
> test.  27 classes match, 15 in the form `middle` and 12 in `middle2`:
> **54 bodies are promoted**, on the disc only.  The gate refuses on
> every file the slots moved and the vtable an entry holds moved (0 of
> 54 each), and the callee moved, on each deleting destructor (0 of 27).
> The project had 8,238 bodies on the disc then.
>
> **The straight functions screened again** (12 December 2026): the
> 2,999 functions without a branch that the lifter lifts and no file
> claims were screened again with the lifter as it is now; the earlier
> screens of many of them ran before its recent changes.  214 match.
> The drafts keep 76: the others call a routine of their own file, sit
> in the package's table, or read entries of a file's own TOC after the
> first.  The gate matches 69 and refuses 7 on a displacement; one of
> the 69 has no control and is held.  The gate refuses on every file
> the slots moved and the entries moved (0 of 62 each), the flags
> without `-frename-registers` (0 of 54) or without
> `-fno-strict-aliasing` (0 of 20), the other controls (0 of 7), and
> the stores in the order the code gives them (0 of 33).
> **68 bodies are promoted**, on the disc only; 45 of them place their
> TOC entries each at its slot.  The project had 8,306 bodies on the
> disc then.
>
> **The files these matches complete** (12 December 2026): the unit
> chain (`tools/unit_bodies.py`) joins a function to the routine of its
> own file it calls.  It now reads the TOC entries a function claimed
> alone uses from the disc's words, so that a function no listing holds
> can join a file.  With the matches of the screen above, it drafts 25
> files; for 3 of them a set of flags reproduces every function, and the
> others are refused (a routine the composed file makes shorter, a
> difference, or a declaration the file does not compile).  The gate
> refuses each of the 3 files with its controls: the slots and the
> entries moved, the flags without `-frename-registers` or
> `-fno-strict-aliasing`, the first test reversed, and a callee moved
> by four bytes.  The 3 files
> claim 6 functions, 3 of them claimed alone before: **3 bodies are
> promoted**, on the disc only.  The project had 8,309 bodies on the
> disc then.
>
> **Records of 16 bytes copied whole** (12 December 2026): a copy of 16
> bytes aligned on 16 that the compiler moves in two registers that
> follow each other - two `ld`, then two `std` of the same registers -
> is the copy of one record of 16 bytes whose fields are four bytes wide
> or less: GCC gives it the mode of a 128-bit integer
> ([COMPILER.md](COMPILER.md), a record copied whole).  318 functions no
> file claimed hold such a copy.  The lifter now writes it as the copy
> of a `struct {fn}_ivec4` aligned on 16, reached as a field of the
> structures the code points to; and it writes a function that fills
> such a record at its first argument and returns that argument as the
> function that returns the record, which GCC hands back through a
> hidden first argument.  Of the 138 copies without a branch, 30 match
> as copies, 28 of them drafted, and 17 as returned records; none of
> the 180 with a branch does yet.  The functions that no screen had
> tried since the lifter's recent changes were screened again too, and
> 7 more are drafted and match.  The gate refuses on every file the
> record without its alignment (0 of 45), the slots and the entries
> moved (0 of 7 each), the other controls (0 of 43), the flags without
> `-frename-registers` (0 of 20) or without `-fno-strict-aliasing` (0
> of 10), and the stores in the code's order (0 of 2).  **52 bodies are
> promoted**, on the disc only.  The project had 8,361 bodies on the
> disc then.
>
> **A record a callee fills** (12 December 2026): the copy of a record
> of 16 bytes may read the stack, where a callee handed the address of a
> local filled it ([COMPILER.md](COMPILER.md), a record copied whole);
> the lifter now writes that local as a `struct {fn}_ivec4` the call
> fills, then assigned.  The 294 functions with such a copy that no file
> claims were screened again: 5 more match, and 4 of them call a
> routine of their own file.  The unit chain joins them to their
> routines, and with the other matches set aside for that reason it
> drafts 26 files; for 4 a set of flags reproduces every function.  The
> gate refuses each file with its controls - the record without its
> alignment, the slots and the entries moved, the first test reversed,
> a callee moved by four bytes, and the flags without
> `-frename-registers` or `-fno-strict-aliasing` - and the one function
> written alone with its own.  The 4 files claim 8 functions, 4 of them
> claimed alone before: **5 bodies are promoted**, on the disc only.
> The project had 8,366 bodies on the disc then.
>
> **An element of an array member** (12 December 2026): a function that
> adds a sign-extended index to a base, and keeps a displacement in the
> access, reads or writes the element of an array that is a member of a
> structure or of a global object.  GCC adds such an index to its base
> in 64 bits, where a pointer plus an integer is summed on 32 bits and
> extended again; and it keeps the part of the member's offset that is a
> multiple of 16 with the index, the rest in the displacement
> ([COMPILER.md](COMPILER.md), an element of an array member).  The
> lifter now writes such an access as the element of an array member,
> with the offsets that give the disc's split, and a global as the
> object that holds the array.  Of the functions no file claims, 710 that
> the lifter reads have such an index, 154 of them without a branch:
> 37 of those match, and 39 of the 556 with branches.  Set aside are 16
> that call a routine of their own file, 3 that reach an address outside
> the writable data segment and 2 the package table places.  The gate
> refuses each of the 55 others with all its controls: the element
> reached through a pointer - the base as a byte pointer plus the array's
> offset, cast and indexed, the new control - the slots and the entries
> moved, the first test reversed, a callee or a field moved by four
> bytes, and the flags without `-frename-registers` or
> `-fno-strict-aliasing`.  The unit chain joins one of them to the
> function after it in one file of two.  **56 bodies are promoted**, on
> the disc only.
> The project had 8,422 bodies on the disc then.
>
> **The functions of a file one after the other** (12 December 2026): at
> `-O2` the compiler reads a C file whole and learns from a routine's
> code that it only reads memory; a load after a call to it may then
> move before the call, and a call whose value is not used is dropped.
> The disc keeps both, as `-fno-unit-at-a-time` does
> ([COMPILER.md](COMPILER.md), the functions of a file one after the
> other).  Every accepted C file of several functions, 548 files and
> 1,132 functions, still matches with the option added.  The unit chain
> now drafts each file with the sets of its chains, then with the option
> added, and keeps the option only where the file needs it; it also
> reads a routine's prototype written over several lines, and gives a
> routine the arguments it ignores at their registers, a pointer standing
> for a pointer of another type.  The 3,326 functions without a branch
> no file claims were screened again: 183 match, 132 of them calling a
> routine of their own file.  The gate refuses each of the 7 written
> alone with all its controls.  Of the 22 files the unit chain drafts, 2
> match every function with the sets of their chains and 9 more only
> with the option.  Three more match once a routine's pointer parameter
> takes the type its callers hand it, which its code reads only through
> a cast - converted at the call, the pointer is extended again - and
> once a global two functions view through two structs is declared as
> one struct with the members of both.  The gate refuses each of the 14
> with its controls - the same file without the option, the slots and
> the entries moved, the first test reversed, a callee moved by four
> bytes, and the flags without `-frename-registers` or
> `-fno-strict-aliasing`.  The 14 files claim 40 functions, 16 of them
> claimed alone before.  **31 bodies are promoted**, on the disc only.
> The project had 8,453 bodies on the disc then.
>
> **The room the minimal TOC keeps in a frame** (12 December 2026):
> under `-mminimal-toc` the compiler assumes it will save `r30`, the
> pointer to the file's own TOC, and counts `r30` and `r31` in the save
> area of a function that saves no lower GPR, whether it uses them or
> not.  Such a frame is 16 bytes bigger than its saves need, and the
> code is otherwise the same ([COMPILER.md](COMPILER.md), the room it
> keeps in a frame).  The lifter reads that room in a frame without
> locals (`ppu_lift.toc_room`) and tries those functions with the
> `-mminimal-toc` sets only; no accepted body compiled without the
> option has such a frame.  125 functions no file claims have one: 78
> of the 109 without a branch match, and 2 of the 16 with branches.  37
> of them call a routine of their own file, which no chain matches, and
> wait for it.  The gate refuses each of the 43 others with all its
> controls: the same source without the option, the first test
> reversed, a callee moved by four bytes, and at `-O2` for a file at
> `-O1`.  The 150 functions with locals whose frame could hold the same
> room match none with the option.  The branch lifter, which also writes
> the functions without a branch for the chain that names their fields
> (`lift --fields`), wrote a function of one path only through the
> structures it names, and gave no variant to one whose code reaches no
> field - a call that hands its arguments on, for one; it now writes
> such a function with the casts it gives a function of several paths
> (`ppu_branch.variants`).  **43 bodies are promoted**, on the disc
> only.
> The project had 8,496 bodies on the disc then.
>
> **The functions the branch lifter gave no variant** (12 December
> 2026): the chain that names the fields of the functions without a
> branch passes them through the branch lifter only.  Of the 3,289 such
> functions no file claims, it gave no variant to 971 that the straight
> lifter writes, and the straight lifter matches 603 of them.  435 call a
> routine of their own file; 37 reach past a single string literal, 29
> read entries of a file's own TOC after the first, 20 are placed by the
> package table, 18 reach an address outside the writable data segment,
> 3 hold a string that names a path of one machine, and 17 are claimed
> already.  Of the 44 others, 40 match, and the gate refuses each of 39
> of them with all its controls: the slots and the entries moved, the
> element reached through a pointer, the strings moved, a callee or a
> field moved by four bytes, at `-O2` for a file at `-O1`, and the flags
> without `-frename-registers` or `-mminimal-toc`.  The unit chain joins
> three files of two functions each, four of them new, one of them among
> the 39.  **42 bodies are promoted**, on the disc only.  `progress.py`
> now refuses an extent on the disc that starts inside another file's:
> a body claimed by two files was counted twice.
>
> **The stores of three start-up routines** (12 December 2026): a C++
> file that defines objects with a constructor has a routine that
> constructs them and a function that runs it at start-up.  128 such
> routines no file claims are screened with the orders of their stores:
> 4 match in another order than the code's, the gate refuses the code's
> order for each, and 3 of them match in the gate.  The unit chain joins
> each to the function that runs it: **6 bodies are promoted**, on the
> disc only.  The header of a unit file now says which of its functions
> write their stores in another order than the code.
>
> **The routine that constructs and destroys a file's objects** (12
> December 2026): of the routines a C++ file's start-up function runs,
> 44 that no file claims destroy their objects too, when their first
> argument is 0 instead of 1.  The branch lifter now
> writes such an `if` as the two tests one after the other, hands every
> global a call receives as a doubleword when the call also receives a
> sum of one, and tries the sets of arities with fewer arguments beside
> the first ones ([COMPILER.md](COMPILER.md), the routine of a C++ file's
> objects).  Of the 128 routines no file claims, 13 match instead of 6;
> 8 of them name an address outside the writable data segment, and the
> 5 others are promoted, 4 of them with the functions that run them:
> **12 bodies are promoted**, on the disc only.  Of 800 accepted
> functions of several paths, the published lifter gives the promoted
> variant of 649, the changed one of 647.
>
> **The other functions the changed lifter matches** (12 December 2026):
> over 6,000 of the open functions, the variants the changed branch
> lifter gives and the published one does not match 87.  4 are promoted
> alone, and 2 with the routine of their file, which `unit_5AC708.cpp` now
> claims with them: **6 bodies are promoted**, on the disc only.  Of the
> others, 42 call a routine of their own file that no chain matches, and
> 37 hand on strings that follow each other in the read-only data, 34 of
> them the path of a source file on the machine that built the game,
> which the repository does not take.  The unit picker now writes the
> control that changes a byte of a string, as the lifter's chain does.
>
> **Arguments on the stack** (12 December 2026): a callee of more than
> eight integer arguments takes the others on the stack, a doubleword
> each from `0x70(r1)` of the caller's frame.  The lifter read those
> stores as locals; it now reads them as the call's arguments
> ([ABI.md](ABI.md), a routine's arity).  Of the 1,257 open functions
> that store at `0x70(r1)` before a call that sets `r10`, 109 have such a
> call, and 34 of them match: 31 routines that construct a C++ file's
> objects with one call of up to 31 arguments, promoted with the 31
> functions that run them, and 3 others, 2 of them promoted alone: **64
> bodies are promoted**, on the disc only
> ([COMPILER.md](COMPILER.md), arguments on the stack).
>
> **The next open functions the changed lifter matches** (12 December
> 2026): over 6,754 more of the open functions, the variants the
> changed branch lifter gives and the published one did not match 28.
> 14 are promoted alone, and 1 with the routine of its file, which
> `unit_100738.cpp` now claims with it: **15 bodies are promoted**, on the
> disc only.  Of the others, 9 name an address outside the writable
> data segment, 3 call a routine of their own file that no unit
> promotes with them, and 1 names an address outside a single string
> literal.
>
> **A word as a truth value, and the routine they all call** (13
> December 2026): the lifter's refusals over the open functions gave
> three general causes.  A word converted to a truth value takes four
> instructions and no branch, which 244 open functions have; the lifter
> reads them as `x != 0` and writes a returned one as `(_Bool)x`
> ([COMPILER.md](COMPILER.md), a word as a truth value).  The calls of
> one callee that pass on different numbers of floats now agree on the
> fewer ([ABI.md](ABI.md)).  And when the tests of a value the paths
> return give no variant joined, the branch lifter writes a test that
> sets the returned register apart ([GATES.md](GATES.md)).  Over the 624
> open functions the first two touch, the chains match 53; over the 183
> the third does, 3.  53 are promoted alone, and 2 call a routine of
> their own file that no unit promotes with them.  The last is the
> routine at `0x278878`; with the 22 other functions of its file that
> call it or the accessor they share, and the accessor, which src/text
> claimed alone, one file, now `unit_276CE8.cpp`, claims 24 together, with three types
> the file had to agree on, now general in `unit_bodies.py`
> ([GATES.md](GATES.md)): a routine's pointer parameter of the type its
> callers give it when it reads it as bytes or as a one-field structure,
> a routine whose 32-bit result every caller takes as a pointer
> returning `void *`, and the strings of the file.  **76 bodies are
> promoted**, on the disc only.
>
> **Temporaries, joined tests and statements before a return** (13
> December 2026): the lifter's refusals gave three more general causes.
> A call's argument register that only holds the value another argument
> register is widened from is a temporary - the compiler computes an
> address in a free register and extends it into `r3` -: the lifter
> tries the count without it first ([ABI.md](ABI.md)).  1,470 open
> functions read differently, and the chains match 129 of them.  The
> side of a test joined with `||` now takes only the paths on which one
> of its terms holds ([GATES.md](GATES.md)): over the 558 functions that
> changes, 25 match.  And a value the paths return after statements they
> run together is a variable set before them: over 222 functions, 6
> match, none promoted yet - four wait on a routine of their own file.
> The screen runs eight compiles at once.  70 bodies are promoted alone,
> and four units claim 8 functions together, 6 of them new, in place of
> two files that claimed a routine alone.  **76 bodies are promoted**, on
> the disc only.
>
> **The other compiler's forms, and the functions beside them** (13
> December 2026): three forms that the compiler never writes, whatever
> the source, mark functions another compiler built
> ([COMPILER.md](COMPILER.md#code-the-compiler-does-not-write)): a
> `cmpdi` on a word just loaded or on a call's result (1,266 open
> functions), float operations done in double on single values, stored
> with no `frsp` (1,124), and a pointer parameter read through and then
> handed to a call with no `clrldi` (555).  No accepted body has any of
> them, and they do not keep to one range of addresses.  Lifted apart
> from the first form, the range `0x4C0CF8` .. `0x7DE27C` gives
> matches: over its 1,587 functions with no branch and no `cmpdi`, the
> chains match 331, and over its 1,638 with branches, 38.  Most call a
> routine of their own file that no chain matches yet; 9 are promoted
> alone.  Two more functions match whose `cmpldi` is the compiler's
> conversion of a 64-bit integer to a float.  A parameter a function
> hands unchanged to routines of its file that take pointers of
> different types takes the first one's type, and the others see it
> through a cast, which costs no instruction ([GATES.md](GATES.md)):
> `unit_19C178.cpp` claims four functions together, one of them new, in
> place of three files that claimed the routines alone.  And the branch
> lifter's removal of dead definitions looks only at the lines that
> hold each name: a render takes about a seventh of the time, with the
> same output, and 800 accepted functions give the variant they were
> promoted with as before (635).  **12 bodies are promoted**, on the
> disc only.
>
> **A call in a loop's test, `-O1` last, and the tests apart** (13
> December 2026): a `while` whose test is a call's result,
> `while (f(p) != 0)`, is lifted, the call made again before each round
> ([GATES.md](GATES.md)).  Of the 82 functions the lifter gave up on for
> it, 52 are lifted and 7 match.  One is `sub_6C8730`, which seven
> matched functions of its file call; their file is not written yet:
> the strings they hand it lie at another address than its own, merged
> with another file's.  68% of the functions with branches the lifter
> builds reach its 400 variants, and the variants at `-O1` but the
> first plan's now come after the others: over 200 such functions the
> new order matches 7, 5 of them already matched by another chain, and
> of 800 accepted functions, 637 give the variant they were promoted
> with, none fewer than before (635).  The variants that write a test setting the value
> returned as an `if` of its own now follow those with the tests
> joined, and no longer only stand in for them when they give none:
> over the 455 open functions that have both, 49 match, 12 of them
> new.  11 are promoted alone, and one in a unit of three functions
> with the two that called it.  **21 bodies are promoted**, on the disc
> only.
>
> **The variants at `-O1` last, over the open functions** (13 December
> 2026): over the 3,640 open functions with branches the measurement
> above had not reached, the variants the new order brings within the
> 400 match 11 functions, six at `-O2 -frename-registers` and five with
> `-fno-strict-aliasing` too, none of them matched by another chain.
> **11 bodies are promoted**, on the disc only.
>
> **The variable where the paths meet before a return** (13 December
> 2026): the variable of a value the paths return after they meet now
> holds what one register holds where they meet, and the return does
> what the code after does with it - the low bit kept (`clrldi
> r3,r3,63`), a shift and an add, the low word of a pointer - instead
> of each path's whole value.  Over the 2,802 open functions whose paths
> meet before a return, 105 lift otherwise, and 10 of them match, none
> matched by another chain: eight return `(rv0 & 1)`.  **10 bodies are
> promoted**, on the disc only.
>
> **The copies of one return made one, and returned values first** (14
> December 2026): the compiler copies the return the paths meet at - the
> epilogue, `clrldi r3,r3,63` or `extsw r3,r3` before `blr` - to the end
> of each path, and the lifter read each copy as a return of its own.
> After the variants of the code as it is now come those of the copies
> made one block again, where the paths meet and a variable holds the
> value.  Over the 2,343 open functions with such copies they match 118
> functions none of the other chains had matched, 96 of them one family
> of functions that return 1 after two calls.  Where every path converts
> r3 before the return, the variants that return it come before those
> that return nothing, in what the 400 variants leave: 1,259 open
> functions show the sign and 960 of them reached the limit; over the
> 1,259, 3 more match.  Three bodies the lifter already wrote are among
> those found again.  **124 bodies are promoted**, on the disc only.
>
> **A record a callee returns** (14 December 2026): a call that hands
> its callee 16 bytes of the frame, aligned on 16, in `r3`, and reads
> them back after it - by doublewords, the high word of each with
> `rldicl`, a word alone with `lwz`, each moved to a float register
> through the stack - is a call that returns a record of floats
> (`ppu_lift.returned_records`); a record the code keeps in a local
> whose address it hands on is assigned to it.  The gate refuses the
> record without its alignment on 16, a new control.  The lifter reads
> 284 open functions otherwise, 122 of them whole, and 4 match, none
> matched by another chain: two call a routine of their own file and one
> is a function the package table places.  Of 800 accepted functions,
> 636 give the variant they were promoted with, as many as with the
> lifter before.  **1 body is promoted**, on the disc only.
>
> **Pointers the calls of one callee agree on** (14 December 2026): of
> the open functions the lifter reads whole, 116 gave no source because
> two calls of one callee disagreed on its prototype, most often a
> pointer against an integer: one call hands over the address of a
> field where another hands a word the code loaded, or one call's result
> is read through where another's is tested.  The value is now typed as
> the pointer the other call shows (`ppu_lift.agree_on_pointers`): 58 of
> the 116 give sources, and 2 match, none matched by another chain.
> **2 bodies are promoted**, on the disc only.
>
> **A test and a call as one truth value** (14 December 2026): 54 open
> functions return early when a pointer is not null and a call on it
> holds, the side that returns falling through with a copy of the
> epilogue of its own.  The compiler lays them out so for a C++
> `if (a && f(a))`, and for C's `&&` only when its value is a `_Bool`;
> C's `&&` in the `if`, or two nested `if`s, give other bytes.  The
> lifter wrote the code after such an `if` on each side; after its other
> variants now come those of the structure where it is written once,
> where the paths that do not return meet, and an `if` whose only
> statement is another `if` gives a variant with both tests in one
> `_Bool`.  The 54 match, none matched by another chain, and 800 accepted
> functions give the variant they were promoted with as before, the same
> 626.  **54 bodies are promoted**, on the disc only.
> **Checks that fail into one block** (14 December 2026): many open
> functions of the disc are the Lua bindings tolua++ generates, which
> check their arguments in one condition and jump to the report at the
> end, `if (!a || !b) goto error;`.  The compiler lays out a C++ `if` so,
> and C's only when the condition is a `_Bool`.  The branch lifter now
> gives a variant with the failures of such a chain in one `_Bool` and
> the block they fail into once, after a `goto`; a local it made larger
> than the code reaches ends where the frame keeps its size, a multiple
> of 16 bytes; the top bit of a doubleword handed on is a `_Bool`; a word
> kept past a call and copied to an argument is a structure of one word
> passed by value; and the variants that return a constant set after the
> last call come first.  Of 1,779 open functions where these apply, 454
> match.  Of the 302 that no other chain matches and no body claims, 291
> are written, the published lifter writing the code of 6 of them; nine
> call a function of their own file and wait for it, and two read an
> address outside the writable data segment.  800 accepted functions
> give the variant they were promoted with as before, the same 650.
> **291 bodies are promoted**, on the disc only.
> **A condition held in a variable** (14 December 2026): where an `if`
> joins tests with `&&`, the compiler lays out the code they reach as the
> disc does when the condition is held first in a `_Bool`, or a C++
> `bool`, and otherwise when `a && b` is written in the `if`, in C as in
> C++.  Each such `if` now gives a variant with the condition held first
> (`ppu_branch.termed`).  Of 1,322 open functions with such an `if` that
> no body claims, 11 match, and the published lifter writes the code of
> 2 of them; 9 are written, and two call a routine of their own file.
> 800 accepted functions give the variant they were promoted with as
> before.  **9 bodies are promoted**, on the disc only.
> **Functions written with their routine** (14 December 2026): 838
> functions the chains matched, that no body claims, call a routine of
> their own file declared hidden, and wait for it.  The unit chain
> (`tools/unit_bodies.py`), run again over the matches no body claims,
> joins 57 groups whose functions are each matched or claimed alone; the
> gate matches every function of 45 of them under one set of flags, and
> refuses each of their controls.  The 45 files claim 139 functions: 94
> were claimed alone, whose files they replace, and **45 bodies are
> promoted**, on the disc only.
> **SPU registration and the follow camera** (17 December 2026).
> [`ppu_jobs.py`](../tools/ppu_jobs.py) recovers fifteen static
> registrations and their thirty callers. At `0x5CB898` the member array
> matches, while a scalar first differs at offset 88. A separate file
> registers two images and releases them in reverse order. Raw SPU
> instance setup and parameter access share one layout. Both camera
> axes match at their disc addresses. See
> [GATES.md](GATES.md#static-registration-of-an-spu-job).
> **Lua execution** (17 December 2026). The [protected execution
> unit](../src/text/ldo.c) matches through the parser and the
> protected call. The lifter distinguishes repeated loads at different
> instructions and recognises a callback guarded by a verified
> returns-twice call. The number and light-userdata pushes also match
> in the package. The paired stack-top setter remains outside the
> count. See [LUA.md](LUA.md).
> **Local calls and small loops** (17 December 2026). Compiling callers
> with the indexed lookup gives 39 verified functions in one unit. The
> linked searches cover nested character scans and two array searches
> with separate success and failure exits. The strided vector stores
> and the vector clear match on the disc. Six library-style functions
> also match in the package. See [LIFTING.md](LIFTING.md).
> **Vector predicates and loop exits** (17 December 2026).
> Both [affine comparisons](LIFTING.md#vector-comparisons-and-scans)
> at `0x4AE528` and `0x59CFD8` match, including the low-bit return.
> The lifter also recognises record scans, four-word key comparisons
> and a loop test on the offset before it advances. Only the disc
> placements are claimed for these functions.
> **Functions registered for the scripts** (22 December 2026).  The game
> registers its natives for Lua through generated bindings that check
> their arguments, read them and call the engine.  The lifter reads what
> those functions share: the number and the positions of the arguments a
> callee reads, integer and floating point, claimed callees included
> ([ABI.md](ABI.md#a-routines-arity)); two words
> [handed on in one register](COMPILER.md#two-words-handed-on-in-one-register);
> a structure [returned in memory](COMPILER.md#a-structure-returned-in-memory);
> and a structure of four floats
> [passed by value](ABI.md#a-struct-of-four-words-by-value).  Of 386 open
> functions of that kind, 370 match.  The unit chain now joins functions
> that declare one routine or one structure differently.  With the other
> functions the same changes reach, **424 bodies are promoted**, on the
> disc only, and the gate refuses each of their controls.
> **Classes read in their destructors** (22 December 2026).  The code of a
> destructor names the class's parent, the root above it and the members
> that have a destructor of their own
> ([COMPILER.md](COMPILER.md#the-classes-above-a-class)).
> `class_files.py` writes the file of a class from that: its two
> destructors, and one of its own methods where a matched body gives one
> ([GATES.md](GATES.md)).  194 classes are added, 154 of them with a
> method that a C file held before, and 86 with members.  25 classes of
> the shared header were declared under a class made up for the form; the
> true parent takes its place, and the 313 accepted files below them are
> written again and still match.  The gate refuses the slot, the entry
> and the callee controls on each of the 507 files.  12 other classes
> match alone and are left out: the shared header cannot hold them yet.
> With seven functions the lifter gives, **384 bodies are promoted**, on
> the disc only.
> **Structures returned, and fields read together** (22 December 2026).  A
> function that writes through `r3` and gives it back returns a structure
> when it extends the address first and copies it back last
> ([COMPILER.md](COMPILER.md#a-structure-returned-in-memory)): 12 of the
> bodies added are of that form.  The others are ordinary functions with
> calls and tests, 134 of them of files built with
> `-fno-strict-aliasing`.  **240 bodies are promoted**, on the disc only.
> **Handle lookups and shared constants** (22 December 2026).  Two forms
> recur in the bodies added.  In 89 of the 296 files, a function finds an
> object by its handle, with the engine's lookup in line: the lifter
> writes it as one inline function, with the table it indexes.  57 read a
> constant several files name, or a table: the file declares it `extern`,
> since a definition would let the compiler fold its value
> ([ABI.md](ABI.md)).  36 files claim a function with the routines of
> its own file it calls: they hold 81 functions, 31 of which were
> claimed alone.  **310 bodies are promoted**, on the disc only.
>
> **A second compiler** (22 December 2026).  The code from `0x6D8F50` to
> `0x7DE27C` was compiled with GCC 4.0.2, whose sources are published:
> the way it tests a pointer it has loaded says so, in that range and
> nowhere else ([COMPILER.md](COMPILER.md#the-second-compiler)).  The
> recipe rebuilds it, the header of a file names the compiler that writes
> it, and the gate compiles the file with that one.  Of 241 bodies the
> lifter wrote with it, 237 pass the gate, and 2 when the same files are
> given to GCC 4.1.1.  **270 bodies are promoted**, on the disc only;
> 268 are claimed for GCC 4.0.2.
>
> **The closest variant, a step at a time** (22 December 2026).  The
> lifter takes the variant whose code is the closest to the disc's and
> writes it again with one change - an assignment moved, a type of the
> same size, an element of an array -, and goes on while a change brings
> it closer ([LIFTING.md](LIFTING.md#the-closest-variant-a-step-at-a-time)).
> It also reads a loop whose tests the compiler copied before it, a
> routine the compiler found to be pure, the fields two zeros show to be
> floats, and the types the functions of one file agree on.  **614 bodies
> are promoted**, on the disc only: 386 alone in their file, 228 with the
> routines of their file.
>
> **Structures copied whole, and `switch`** (23 December 2026).  The
> lifter writes a run of words that go from one object to another as the
> copy of a structure, and the tests of one value against constants as a
> `switch` ([LIFTING.md](LIFTING.md#a-structure-copied-whole)).  Others
> were found by a longer search over the same changes to the closest
> variant, which the published tool does not make yet.  **203 bodies are
> promoted**, on the disc only: 165 alone in their file, 38 with the
> routines of their file.
>
> **Jump tables** (23 December 2026).  The lifter reads a `switch` the
> compiler made with a table: 250 of the 269 open functions that hold one
> are read, and the others say why not
> ([LIFTING.md](LIFTING.md#a-jump-table)).  **20 bodies are promoted**, on
> the disc only, each alone in its file.  Most of the rest are long: they
> have a form elsewhere that the lifter does not write yet, a loop or a
> large number of paths.
>
> **Ignored results** (23 December 2026).  The compiler schedules a call
> that gives a value and one that gives none differently, and a caller
> that ignores the result does not say which one it is.  The rest of the
> program does: `tools/ppu_returns.py` finds 9,124 of the 23,908 routines
> to return a value ([COMPILER.md](COMPILER.md#an-ignored-result)).  29 of
> the bodies promoted need it: with `void`, none of them matches.  A
> longer search over the changes to the closest variant gives 60 others.
> **99 bodies are promoted**, on the disc only, each alone in its file; 16
> are of files compiled without `-frename-registers`.
>
> **Loops and paths that meet** (23 December 2026).  The lifter gives a
> variable to a register that two paths reach a block with different
> values in ([LIFTING.md](LIFTING.md#a-place-where-paths-meet)), reads more
> loops - left from several places, one inside another, indexed - and
> follows up to 128 paths, not 32.  **167 bodies are promoted**, 26,796
> bytes, on the disc only, each alone in its file; 23 are of files compiled
> with GCC 4.0.2.  Three more that match are held back, because a changed
> copy of them passes the gate too.  Functions that match but call a
> routine of their own file still wait for it.
>
> **Functions that waited for their file** (28 December 2026).  A match
> that calls a routine of its own file is written with it.  The tool that
> joins them repeated a declaration each time it read a large file back,
> and set aside a function that names an argument where the others write
> `...`; both are corrected ([GATES.md](GATES.md)).  **71 bodies are
> promoted**, 12,860 bytes, on the disc only: 53 with the routines of
> their file, in 20 files, one of 242 functions, and 18 alone.  Twelve of
> those 18 are small leaves with no control to refuse.
>
> **Entries past the first of a file's own TOC** (28 December 2026).  A
> function that is not the first of its file to read that TOC reads
> entries that a file of its own lays elsewhere.  The header's `File
> slots` line gives their addresses, and the gate lays each entry there
> and compares it ([GATES.md](GATES.md)).  A first link lays the strings
> on sixteen bytes: a TOC base that is not a multiple of eight had them
> looked for four bytes too early.  Strings that do not follow each other
> on the disc are placed each at its address.  A string that names a
> source file of the game's own build tree, which its assertions print,
> is a string like the others.  **334 bodies are promoted**, 53,268
> bytes, on the disc only; every changed copy of them is refused.  Of the
> stand-alone matches left, 54 make a reference outside a single string
> literal, 34 are placed by the package's table, 25 name an address
> outside the writable data, 42 fail the gate and 4 have a changed copy
> it accepts.
>
> **The language of the game's files** (28 December 2026).  The disc shows
> C++ where the game's own code lies: its classes, and the names of its
> source files.  The lifter now writes a body in the language of its
> place, C++ there, C in Lua and in the libraries, and compiles a
> comparison used as a value as the `bool` it is in C++; it reads small
> objects returned in memory, records copied in two halves and choices by
> the sign of a difference ([COMPILER.md](COMPILER.md)).  Routines that
> several functions of their file call are matched, `0x782B28` with 21
> callers and `0x466258` among them; the tool that joins a file gives a
> value passed between two routines one type at both ends.  **192 bodies
> are promoted**, 34,080 bytes, on the disc only: 112 alone, 105 of them in
> C++, and 80 with the routines of their file, in 23 files.  The gate
> refuses every changed copy of the 112; `0x651A38` has none to change.
> It refuses changed copies of each joined file, and of each new function
> in them but `0x691B10`.  The bodies that were in C where the game's
> files lie are in C++ too, 10,944 functions of the 10,996 there; 52 stay
> in C, for no C++ form of theirs that gives the disc's bytes is known.
> Of 8,525 functions compiled in both languages from the same statements,
> which all match in C++, 7,728 match in C.  The bodies are 1,254,152
> bytes of the disc's 8,510,696 of code, 14.7 %.
> **Bodies written by hand from the European build** (28 December 2026).
> cadelass wrote functions of the European disc, `BCES00052` v01.00, in
> C and C++ with their structures and the inline routines they share,
> and matched them there.  At this disc's addresses, which the distances
> between the functions of the two builds give, their sources give this
> disc's bytes too.  **485 functions are promoted**, 174,236 bytes, in
> 453 files and 32 shared headers; the 484 that were not matched before
> add 174,140 bytes.  They are the ones that call nothing hidden in
> their own file.  434 of the files are in C++, as the game's own are;
> 13 stay in C, for no C++ form of theirs that gives the disc's bytes is
> known, and six lie before the range where the disc shows C++.  The
> gate refuses a changed copy of each file.  **68 more**, 22,420 bytes,
> call a routine of their own file that was matched already: each is
> joined with it, in 64 files, and the gate refuses changed copies of
> each.
> **Files written again with one type for each object** (28 December
> 2026).  Joined with the other functions of their file, some bodies gave
> other bytes: each function had its own view of the same object, through
> casts.  With one structure for each object, `bool` where the disc
> clears the upper bits of a result, and tests as `if`s one inside the
> other, 43 files give the disc's bytes.  With the ones that needed no
> change, **94 functions are promoted**, 23,404 bytes, in 57 files; 64 of
> them, 20,080 bytes, are cadelass's.  The gate refuses a changed copy of
> each function.  The bodies are 1,474,116 bytes of the disc's 8,510,696
> of code, 17.3 %.
> **Lua, whole** (28 December 2026).  25 files of the public release of
> Lua 5.0.2 give the disc's code at `-O3`, with their descriptors, their
> TOC entries, their tables and their strings; the gate now verifies a
> whole file with its data.  They claim 395 functions, 180,460 bytes, in
> place of 134 files that held 142 of them: **253 functions are
> promoted**, 160,820 bytes.  Five functions of these files are not
> claimed ([LUA.md](LUA.md)).  The gate refuses the changed copies of the
> code, of the tables, of the strings and of their addresses.  The bodies
> are 1,634,936 bytes of the disc's 8,510,696 of code, 19.2 %.
> **Callers joined with the routines of their file** (29 December 2026).
> In 14 files, functions that call a routine of their own file stand with
> it, with one structure for each object they share: the routines were
> matched already but for two.  With one function that stands alone, **34
> functions are promoted**, 8,104 bytes; 25 of them, 6,980 bytes, are
> cadelass's, from the European build.  Three of the files are in C, for
> no C++ form of one of their functions that gives the disc's bytes is
> known.  The gate refuses a changed copy of each function.  The bodies
> are 1,643,040 bytes of the disc's 8,510,696 of code, 19.3 %.
> **Bodies from the European build** (29 December 2026): 79 functions,
> 20,600 bytes, in 67 files, matched on BCES00052 and written here with the
> US disc's addresses; the gate has not been run on them on the US disc.
> With them the bodies are 1,663,640 bytes.
> **Callers joined with their routines, from the European build**
> (29 December 2026): 14 functions, 3,116 bytes, each in one file with the
> routine it calls, matched on BCES00052; the gate has not been run on
> these files on the US disc.  The bodies are 1,666,756 bytes.
> **Further callers joined with their routines, from the European build**
> (30 December 2026): 6 functions, 808 bytes, each in one file with the
> routine it calls, matched on BCES00052; the gate has not been run on
> these files on the US disc.  The bodies are 1,667,564 bytes.
> **Routines written with their callers, from the European build**
> (30 December 2026): 52 functions, 4,692 bytes, matched on BCES00052; the
> gate has not been run on these files on the US disc.  Three bodies that
> had files of their own are now in the file of the routine or of the
> callers they share it with.  The bodies are 1,672,256 bytes.
> **More routines written with their callers** (30 December 2026):
> 30 functions, 6,068 bytes, matched on BCES00052; the gate has not been
> run on these files on the US disc.  Four bodies that had files of their
> own are now in the file of the callers they share it with.  The bodies
> are 1,678,324 bytes.
> **Missing routines written with their callers** (31 December 2026):
> 128 functions, 41,120 bytes, matched on BCES00052; the gate has not
> been run on these files on the US disc.  Ten bodies that had files of
> their own are now in the file of the routines they share it with.  The
> bodies are 1,719,444 bytes.
> The project has **14,056 byte-exact bodies** on the disc, 780 of them
> matched in the package too.
>
> Current reconciliation: [24 November 2026](STATUS-2026-11-24.md).
> Earlier stages below are preserved; the reconciliation identifies superseded next steps.
> The measurements below are the package's.

**Date:** 2026-10-21

## What exists

| Item | State |
|---|---|
| the package is read and measured | done |
| the package reader is published, with tests | done |
| the SELF container is described | done |
| the retail executable is decrypted and rebuilt into an ELF | done, in the contributor's local workspace |
| the PPU ELF reader is published, with tests | done |
| the first function catalogue | **done**: 22,212 addresses published, four methods measured against the executable's own list ([CATALOGUE.md](CATALOGUE.md)) |
| the compiler | **identified and built**: SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $), compiled from the published sources of the SDK 1.9.0 generation ([COMPILER.md](COMPILER.md)) |
| the first byte-exact body | **done**: `module_init` at 0x10210, 44 bytes reproduced ([src/text/module_init.c](../src/text/module_init.c)) |
| a second byte-exact body | **done**: `float_to_short` at 0x6F0250, 80 bytes reproduced ([src/text/float_to_short_6f0250.c](../src/text/float_to_short_6f0250.c)) |
| nine wrappers | **done**: nine more wrappers, 36 bytes each, all byte-exact ([src/README.md](../src/README.md)) |
| twenty-three more wrappers | **done**: **twenty-three** more bodies, 36 bytes each, all byte-exact, and the two rules the first nine had guessed at are now measured ([src/README.md](../src/README.md)) |
| the link layout | **done**: `-falign-functions=4` is what puts a body at the retail's address ([COMPILER.md](COMPILER.md)) |
| the same source in two games | **done**: the 80 bytes of `float_to_short` are identical in this game and in the next one ([CROSS-GAME.md](CROSS-GAME.md)) |
| the link step | **done**: the SDK's TOC-adjusting call rule is found, measured and reproduced ([ABI.md](ABI.md)) |
| the globals | **done**: 121 TOC slots, 17,789 access sites ([GLOBALS.md](GLOBALS.md)) |
| the same engine in the next game | **done**: 721 correspondences, 73.8 % of the instructions identical ([CROSS-GAME.md](CROSS-GAME.md)) |
| the retail disc | **done**: the disc's program is read, and it is a **second build** of the game ([DISC.md](DISC.md)) |
| the naming | the method is published; the names themselves stay in the contributor's workspace ([NAMING.md](NAMING.md)) |

## The measured facts

* The target is the USA retail release: content id
  `UP9000-NPUA80965_00-TOOLSOFDESTRUCT1`, package 16,933,424,960 bytes,
  784 entries, 15.8 GiB of game data.
* The main executable is `USRDIR/EBOOT.BIN`, 11,161,440 bytes, a retail
  SELF with key revision `0x001C` and a local NPDRM licence.
* The rebuilt executable is a 11,158,696-byte ELF64 big-endian PPU program:
  entry `0x874050`, 8 program headers, 34 section headers, an 8.34 MiB text
  segment.
* **The executable is stripped.** No symbol table, no section names, and the
  dynamic section is obfuscated. The only link information left is the
  list of modules in the dynamic string table and the module descriptor at
  the entry point.
* The compiler is the **SDK 1.9.0 generation** of Sony's PPC GCC 4.1.1,
  with RTTI: 24 objects at `$Rev: 1826 $` and 8 at `$Rev: 1830 $`. The
  published sources of that generation carry `$Rev: 1835 $` - the last of
  the line, **five revisions** after the one the bulk of the game was
  built with.

## What the measurements gave

### Nine wrappers, and the link layout

One recipe was applied to every small wrapper the catalogue holds - the
compiler of the right family, the optimisation level of the file, the
link rule - and **nine of them came out byte for byte**.

| | |
|---|---|
| the bodies | `0x7049B4`, `0x7049D8`, `0x709AB8`, `0x70BAD4`, `0x70BAF8`, `0x70BB1C`, `0x70BF74`, `0x735B40`, `0x735BC0` |
| their size | 36 bytes, nine instructions each |
| their flags | `-O2 -falign-functions=4` |

**`-falign-functions=4` is the link layout, and it was missing.**  The
compiler aligns the functions on eight bytes by default; the retail's are
aligned on four, and the SDK's link script packs them that way.  Without
the flag the body lands four bytes too high and the comparison fails at
the first instruction - which is what the first two bodies hid, because
their addresses happened to be sixteen-byte aligned.

The level is still a property of the file: `module_init` is reproduced at
`-O1` and the nine wrappers at `-O2`.

**Twelve wrappers were parked.**  They have the same shape but a frame of
`0x80` where the plain form has `0x70`: the caller reserves sixteen bytes
more.  The form that produces it is in the next section, and it is the
same rule the nine rest on.

### What the frame says, and what the level says

One recipe gave nine of the wrappers.  **Why** the recipe works is two
rules that the recipe had only guessed at.

**The size of the frame is the number of the callee's arguments.**  A call
to a routine of up to eight arguments leaves the caller a frame of `0x70`;
a routine of **nine** arguments makes it reserve sixteen bytes more - the
outgoing argument area - and the frame is `0x80`.  The ninth argument is
floating point: an integer in that place would have to be copied to the
stack, and the copy would be visible in the caller.  There is none.

The twelve parked wrappers are this rule at work, and their prototypes say
nine arguments.  The types of those arguments are read from the body of
the routine they call: the registers it reads are the arguments it uses.
The arguments it never touches are not determined by the code; they are
floating point here, because the last one has to be.

**The order of the epilogue is the level of the file.**  At `-O2` the
compiler restores the stack pointer before the link register; at `-O1` it
does the opposite.  The retail build has **both**, so the wrappers come
from at least two files, and the level is recovered the same way as
before - one file at a time.

| | the recipe | the two rules |
|---|---|---|
| the byte-exact bodies | 11 | **34** |
| of which the wrappers | 9 | **32** |
| the optimisation levels in use | one | two |

The third rule is about the `nop` in the delay slot: it is
the compiler's patch point for the linker's TOC rule, and the compiler
leaves **none** after a call to a routine of the same translation unit.
Thirteen wrappers call a routine of their own file - a 160 to 188 byte
function - and they are parked in
[`nonmatching/text/sub_769954.c`](../nonmatching/text/sub_769954.c): the
routine itself has to be reproduced first, because the compiler inlines a
static function whose body is trivial, and the wrapper's own bytes only
appear when the body is the authentic one.

### What is left, and why

The wrappers whose whole body is one call are taken.  The shapes that
are left are three families of **thirty-nine, nineteen and eight**
functions.

**Thirty-nine functions compare an argument first.**  They compute a
pointer into an object at an offset the code gives, and a comparison
decides whether a routine is called at all.  Their form is found - the
offset is a byte offset, the object is a sixty-four bit pointer, the
routine returns a thirty-two bit value - and the first difference is
one instruction: the retail code truncates the **sum**, the compiler
built here narrows the **object** first and truncates the sum again.
The narrowing is the tree level rewrite of `(T1)(A + C)` into `(T1)A +
C`, and twenty-three flags were tried without effect.  The retail build
used revisions `1826` and `1830` of the compiler, and the published
sources carry `1835`: **the narrowing is the difference between the
revisions**, and the family waits for the revision the retail used.  It
is parked in
[`nonmatching/text/sub_65638.c`](../nonmatching/text/sub_65638.c).

**Nineteen functions and eight others call a routine of their own
file.**  The compiler leaves no patch point after such a call, and the
`nop` in the delay slot of a call to a routine it does not know is the
patch point of the linker's TOC rule.  The routines are 140 to 188 bytes
long - the same routine with different constants, a family of their own -
and they have to be reproduced first, because the compiler inlines a
static function whose body is trivial.  The same rule reaches further
than these families: a callee declared
`__attribute__((visibility("hidden")))` binds locally, and the compiler
then leaves no patch point after the call and turns a call that ends
the function into a jump.  That declaration reproduces the code of the
functions the lifter's chain sets aside as calling "a callee of its own
file" (`tools/lift_bodies.py`), but it stands for the routine's
definition in the file.  Since 11 December 2026 such a function and
its routine are written together, in one file that claims both by
symbol ([`tools/unit_bodies.py`](../tools/unit_bodies.py)).  The thirteen
wrappers above and the eight of these families are parked in
[`nonmatching/text/sub_769954.c`](../nonmatching/text/sub_769954.c) and
[`nonmatching/text/sub_75F800.c`](../nonmatching/text/sub_75F800.c).

**The link layout is the last piece.**  Nineteen of the functions that
are left read the globals of their module through the TOC, and their
source needs the module's global layout - the same missing piece as the
link layout of the program (see [ROADMAP.md](ROADMAP.md)).

### The compiler reproduces the retail bytes

The rebuilt compiler is not a guess: it is the toolchain of the right
family, built from its own published sources, and it reproduces the
retail bytes of two functions of the target:

| Function | Address | Bytes | Flags | Result |
|---|---|---|---|---|
| `module_init` | `0x10210` | 44 | `-O1` | **match** |
| `float_to_short` | `0x6F0250` | 80 | `-O2` | **match** |

`-O1` is the only level that reproduces the first one.  At `-O2` the
candidate differs at `0x10230`, in the epilogue: the compiler restores
the stack pointer before the link register, where the retail code does the
opposite.  The second one needs `-O2` and fails at `-O1` and `-Os` with a
different frame.  **The optimisation level is a property of the *file***,
so it has to be recovered file by file, exactly as the sibling project
found on its own target.

**Five revisions of the compiler did not change the code of the function
that was matched.**  The distance between `$Rev: 1835 $` and the retail's
`$Rev: 1826 $` is measurable and did not show up in the bytes.

### The same source, in two games

`float_to_short` is the clearest result the project has.  The function
exists in the next game at `0x6E1C78`, and **the two builds carry the
same eighty bytes, instruction for instruction** - the same frame, the
same copy of the double in the caller's frame, the same reload of the
short, the same epilogue.  Only the callee's address differs.

One source, one set of options, two compilers, two games, the same bytes.
That is what rules out the coincidence: the source is the authentic form
of the routine, not a shape that happens to fit one build.

### The disc carries a second build, and the source fits both

The retail disc is read now ([DISC.md](DISC.md)), and it holds a
**different build** of the game than the package does: the disc is
`BCUS98127` version 02.00, the package is `NPUA80965` version 01.00, and
their programs are not the same file.

The two builds are close: the engine's initialisation function is at
**`0x10210` in both**, and **43 of its 44 bytes are identical** - the one
byte that differs is the displacement of the first call.  The disc's build
has 176,024 bytes less code.

And the same source reproduces it in both:

| build | the callee | the result |
|---|---|---|
| the package (v01.00) | `0x146AC` | **44 of 44 bytes** |
| the disc (v02.00) | `0x146C8` | **44 of 44 bytes** |

One source, two releases, two layouts, the same bytes.  That is the
project's evidence in its strongest form.

### What the disc was not

A retail dump is **not** encrypted at the sector level, and this one
proves it: the files' magics are in the clear (`PNG`, `RIFF`, `PSAR`,
`IGHW`) and the archives are **zlib-compressed**, not encrypted - the
psarc's header carries the tag `zlib`, and its entries decompress to the
game's own file names.

What first looked like ciphertext - sectors at 7.999 bits per byte - is
compression.  The region table in the first sector is the **3k3y
convention**: it says where the boundaries of a *re-encrypted* image would
be, and the disc key is what that tool needs.

The disc's program was opened by the **SELF key of its program type** -
the "app" key of the revision, public, from the reference implementation's
key vault - and its metadata is encrypted with AES-256, a detail the
NPDRM path does not have.  The disc key was not what opened anything.

### One attempt parked

A third candidate - the counterpart of the next game's function at
`0x6E1760` - reproduces **52 of the first 76 bytes** and then differs in
the *order* of the epilogue's loads, and in the TOC slot of a float
constant.  It is parked in
[`nonmatching/text/sub_6efd98.c`](../nonmatching/text/sub_6efd98.c) with
its first difference and its reopening condition.

One thing it settles: the **other compiler generation** (the SDK 2.7.0
one the sibling project built) produces *exactly* the same 52 bytes and
the same epilogue as this one.  The order is therefore a property of the
source form, not of the compiler revision - the five revisions between
`$Rev: 1835 $` and the retail's `$Rev: 1826 $` are not the cause.

### The `nop` after a call is a patch point

The compiler alone is 24 bytes short of the retail function.  The missing
four bytes are the delay slot of the second call, where the retail code
has `ld r2, 0x28(r1)` and the compiler leaves a `nop`.

The SDK's own header says what that `nop` is for:

```c
/* place a nop after the call so that the linker can restore the TOC
   pointer if a TOC adjusting call stub is needed.  */
```

And the retail build proves the rule, over its whole code segment:

| The delay slot of a call | the target is a stub | the target is not |
|---|---|---|
| `ld r2, 0x28(r1)` | **22,707** | 28,690 |
| `nop` | **0** | 32,044 |
| anything else | 0 | ~2,000 |

**Every** call that goes through one of the 1,037 TOC-adjusting stubs
carries the restore, and **no** call that does not, carries it.  The rule
is exact.

That is a *link* step, not a compile step, and it is the reason the
sibling project's flags (`-mno-save-restore-tocbase`, which does not
exist in this compiler) are not the answer here.  The SDK 1.9.0
generation has no such option: the restore is the linker's business.

### The TOC base and the globals

The module descriptor at the entry point names the TOC base: `0x8AB078`.
A global is a signed 16-bit displacement from it, and the measure over
the whole code segment gives **121 distinct slots** and **17,789 access
sites**, in **8,732 functions**.

The same measure on the next game gives 119 slots and 14,846 sites, and
**the same slots in the same order with almost the same counts**: the
engine's global layout survived the recompilation, even though the code
around it did not.

### The link register

Over the 9,205 functions where both the prologue and the epilogue are
identified, the link register is in `r0` in **44.4 %** of the prologues
(28.1 % in `r4`, 9.2 % in `r5`).  In the code the two games share, this
game keeps it in `r0` in 99 to 100 % of the functions - the behaviour of
the compiler rebuilt here.  The sibling project, on the newer game,
measures 28.9 % and finds the compiler it rebuilt always chooses `r0`;
that difference is what holds three of its readings a few bytes away,
and **this target does not have it**.

## What this changes

The sibling project starts from a boot executable that still carries a
symbol table, so its function boundaries and its names come for free.
Here they do not: the boundaries have to be recovered by analysis, and
every name has to be earned from the code.  That makes the *analysis* the
first real work of the project, not the compilation.

It also means the compiler question comes later than in the sibling
projects - except that on this target it does not: the compiler of the
right family is buildable from published sources, and it has already
reproduced a body byte for byte.

## The next step

1. **Qualify the link step on a second function.**  The TOC-adjusting
   call rule is measured on 22,707 calls; it has to be applied and
   verified on a body that has one.
2. **Work the catalogue from the top**: the functions whose behaviour the
   analysis makes clear, one at a time, each one ending in a comparison.
3. **Recover the link units.**  The module descriptor holds 1,748 of them,
   and the grouping decides the `nop`: a call to a function of the same
   unit is followed by no `nop`, a call to a function of another one is
   followed by one.  That is the grouping the compiler reacted to, and
   it is part of what has to be reproduced.
4. **Name the functions.**  The method is published; the names are the
   next deliverable.
5. **Extend the cross-game check**: the same source, the same options and
   the same bytes in the next game, as the sibling project did with four.
