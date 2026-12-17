# nonmatching

Useful attempts that do not match the retail bytes.

A file here is a kept piece of work, not a failure: it records what was
tried, where the bytes first differ, and what would make it worth another
attempt. Each one is indexed by the function it belongs to.

Every file states:

* the function and its measured address range;
* the source, as written;
* the first difference from the retail bytes (address, expected, got);
* the hypothesis that was being tested;
* the reopening condition: what would have to change for the attempt to be
  worth repeating.

An attempt that is not understood well enough to be reopened is deleted
rather than parked.

## Lua stack top

[`0x668698`](text/sub_668698.c) matches the disc. The package routine at
`0x6911A8` is four bytes longer and has a different branch displacement.
The existing callee mapping is retained until both placements match.

## Vector predicates

[`0x4AE528`](text/sub_4AE528.c) and [`0x59CFD8`](text/sub_59CFD8.c)
differ in the last result conversion. Check the callers' expectations
for a boolean or mask before revisiting the return type.
