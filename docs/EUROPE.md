# The European build

**Date:** 2026-12-22

The European disc, `BCES00052` version 01.00, is a further build the
accepted bodies can be run on.  The disc `BCUS98127` stays the target
([TARGET.md](TARGET.md)): a body that matches on the European build alone
earns no C credit, and the counts of the documents do not include it.

## What was measured

The identity is in [`config/target.json`](../config/target.json), under
`eu`.  The executable has the size of the target's and another content; its
PPU ELF here is the one RPCS3's decryption writes.

* The entry point (`0x859418`) and the sizes of both data segments are the
  target's.  The text segment is 640 bytes shorter.
* The code moved by a handful of distances, not one: a placement cannot be
  computed from a single offset.
* Some data moved too.  Of the addresses in the table from `0x840000` on,
  7 in the data segments from `0x00800000` and 71 from `0x10000000` differ:
  TOC slots, strings and globals, by a few bytes each.  The rest are the
  target's.
* The two destructors of `class_8512F8` are in the other order.

## The two files

| File | What it holds |
|---|---|
| [`config/functions-bces00052.tsv`](../config/functions-bces00052.tsv) | every address of the module descriptor (23,908), with the methods that also find it.  It is a wider set than the target's catalogue, which leaves some descriptor addresses out. |
| [`config/disc-to-eu.tsv`](../config/disc-to-eu.tsv) | disc address, European address: every address a matching body places something at - the body, its callees and globals, its TOC base and slots, its strings. |

A row is published only when a body placed with it matches byte for byte.
The tool proposes addresses from the spacing of the two catalogues.  For a
file that fails it tries further proposals: the other distances the code
moved by, nearby function starts, the targets of the European body's calls,
the TOC entries it reads and what they hold.  The body gate decides; a
proposal that fails is not in the table, and a file whose bodies match at
two places in the same round of proposals is left out.

The rows are not all proven alike.  A body's address, and the address of
its strings, are proven by the bytes compared there.  A callee's address,
or a global's, may be one read from the European build - a call's target, a
word a TOC slot holds - and the match then shows that it is consistent
with the source, not that anything at that address was compared.

Some bodies the further proposals place have bytes that occur more than
once in the European text, such as the second functions of
`unit_398B50.c` (459 times) and `unit_48B578.c` (4 times).  Each is as far
from the first function of its file as on the disc, and that is what places
it.

## Running it

The European ELF goes in `work/eu/EBOOT.elf` (git-ignored), or is given with
`--eu` or `RAC6_EU_ELF`.

```sh
python3 tools/verify_bodies.py --cell <the compiler's root> \
    --cell-402 <the second compiler's root> --eu
```

The run compiles each source with `RAC6_EU` defined and links it at the
addresses the table gives.  A file with an address the table does not place
is listed as `not placed` and is not run, which does not fail the run.  On
2026-12-24, all 12,217 claims match.

The table was built from bodies that match, so a run matching them again
shows that the published files reproduce the result, and no more.  The
evidence is that a single table, placing no address two ways, lets all
those bodies, each compiled and linked on its own, match.

To rebuild the two files:

```sh
python3 tools/eu_placements.py catalogue work/eu/EBOOT.elf
python3 tools/eu_placements.py table --cell <the compiler's root> \
    --cell-402 <the second compiler's root>
```

The `table` command keeps a file only when all its functions match at the
addresses its search proposes, within a limit of tries.  The addresses that
`unit_276D28.c` uses were read from the European code at the relocated
fields of its compiled object and then proven by the body gate, so compare a
rebuilt table with the published one before replacing it.

## What differs

A source that differs selects the European form under `RAC6_EU`; without it
the source is the disc's.

| File | Disc | European | Difference |
|---|---|---|---|
| `sub_3B5BD0.c` | `0x003B5BD0` | `0x003B59A0` | the byte it tests is at offset `0x52E6`, not `0x5386` |
| `unit_276D28.c` | `0x0028E678` | `0x0028E648` | the fields `sub_28E678` writes are 0xA0 bytes nearer the start of their structure |
| `unit_276D28.c` | `0x0028E850` | `0x0028E820` | the fields `sub_28E850` writes are 0xA0 bytes nearer the start of their structure |
| `unit_276D28.c` | `0x0028E920` | `0x0028E8F0` | the fields `sub_28E920` writes are 0xA0 bytes nearer the start of their structure |
| `unit_276D28.c` | `0x0028EA00` | `0x0028E9D0` | the fields `sub_28EA00` writes are 0xA0 bytes nearer the start of their structure |
| `unit_276D28.c` | `0x0028EAE0` | `0x0028EAB0` | the fields `sub_28EAE0` writes are 0xA0 bytes nearer the start of their structure |

With the define left out, each of these files' object code is the same as before the
variant was added.

### A field offset that moved

In the six bodies above, the European code has the disc's instructions and
differs in the displacement of a field: it is 0xA0 bytes smaller.  The source
keeps the disc's offset in sight and subtracts the distance:

```c
#ifdef RAC6_EU
#define EU_SHIFT 0xA0
#else
#define EU_SHIFT 0
#endif

/* in a structure */
char pad_0[0x51DC - EU_SHIFT];

/* through a pointer */
*(const unsigned char *)(p0 + (0x5386 - EU_SHIFT))
```

A European body that differs from the disc's only in a displacement needs
this shift to match.  It is not a rule of the European build: the other
claims match without it, and the distance is not to be assumed.  Read it from
the European bytes and prove it with the body gate.  A file with two distances
needs a name for each.  A call or a global that moved is another matter, which
`config/disc-to-eu.tsv` handles without a change to the source.

## From a European body to the disc

The sources of [`src/eu`](../src/eu/README.md) go the other way: each is
proven on the European build alone, its header holds European addresses (in
the fields marked `(disc)`, because the gate is run with `--disc-only` on the
European ELF), and none has been run on the disc.  No tool moves them; these
are the steps.

**1. Propose the addresses.**  `disc-to-eu.tsv` read backwards gives the
disc address of whatever a shared claim already places, such as many callees.
For the rest, the spacing of the two catalogues gives a proposal.  From the
repository's root:

```python
import sys; sys.path.insert(0, "tools")
import eu_placements as eu, verify_bodies as vb

def starts(path):
    return sorted(int(l.split("\t")[0], 16) for l in open(path) if l.startswith("0x"))

back = {e: d for d, e in eu.pair_by_spacing(
    starts(vb.CATALOGUES["disc"]), starts(vb.EU_CATALOGUE)).items()}
back.update({e: d for d, e in vb.read_placements(vb.EU_PLACEMENTS).items()})
print(hex(back[0x00014F28]))        # European address in, disc address out
```

A proposal is not a placement.  An address it lacks (a callee, a global, a
TOC slot or a string) is read from the disc's code at the matching
instruction.

**2. Write the disc's claim.**  Replace every European address in the header -
the body, its extent, the callees, TOC base and slots, strings - and the
`Target` line.  A `sub_` alias takes the disc address.

**3. Run the gate on the disc.**

```sh
python3 tools/verify_bodies.py --cell <the compiler's root> \
    --cell-402 <the second compiler's root> \
    --disc <the disc's ELF> --disc-only --src <a folder with the source>
```

**4. Read a failure by what differs.**

| What differs | What to change |
|---|---|
| the target of a call, a global, a TOC entry or a string | the address in the header; the C stays |
| only the displacement of a field | the offset: the disc's value is the source's, and `RAC6_EU` subtracts the distance (above) |
| instructions, their order or the logic | a second form under `#ifdef RAC6_EU`; if the two no longer read as one function, keep two sources |

The distance is read from the bytes, not assumed: `0xA0` is what
`sub_3B5BD0` and the five bodies of `unit_276D28.c` measure, and nothing more.

**5. Move it.**  Once it matches on the disc, and again on the European build
through `disc-to-eu.tsv` (add the rows it needs), move the source to
`src/text` and delete the copy in `src/eu`: a function has one owner.  Update
the row in `src/README.md` and the counts, and run `tools/progress.py --check`
and `tools/check_repository.py`.  Only then does it earn C credit.  A body
that needs `FPU.h` stays where it is and earns none.
