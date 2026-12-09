# work

The private workspace. Everything here is git-ignored, and nothing here is
published.

| Path | What it holds |
|---|---|
| `pkg/` | the package and the files extracted from it |
| `extracted/` | the decrypted executable and the rebuilt ELF |
| `iso/` | the retail disc image |
| `disc/` | the disc's executable and its rebuilt ELF - the target's program |
| `analysis/` | the function catalogue, the prologue and call scans, the cross-game study |
| `bounds/` | the catalogue's measurements, the truth list, the evaluation |
| `gate/` | the body's scratch output and its receipts |
| `toolchain-src/` | the published toolchain sources of the SDK 1.9.0 generation |
| `ps3gcc-190/` | the build of that toolchain, and its log |
| `compiler/` | what `tools/compiler/build.py` fetches and builds: `src/`, `cell/`, and a patched compiler in its own directory |
| `drafts/` | one directory per area of work: its scripts, its candidates, its gate output |
| `lift/` | the lifter's chain: the decoded instructions, the screen's results, the drafts and their controls |
| `branch/` | the same chain for the functions with branches (`lift --branches --work work/branch`) |
| `rebuild/` | the linked candidates kept by the gate, and the executable composed from them |
| `tools/` | the private helpers: the SELF decryption and the key extraction |
| `tools_pub/` | a copy of the published tools, for the measurements |

The rules are the same as everywhere else in the project: the workspace
holds the game-derived material, the repository holds the written result.
A drafts directory is temporary; what matters is what the pull request says.

## The pipeline

1. **Read the package** (the published tool, no keys needed):

   ```sh
   python master/tools/pkg.py inspect "<package>.pkg"
   python master/tools/pkg.py extract  "<package>.pkg" --out pkg --only EBOOT.BIN --only PARAM.SFO
   ```

2. **Rebuild the executable** (private: the console key material stays
   here). The `.rap` file that belongs to the console is the one that
   came with the disc dump:

   ```sh
   python tools/eboot_decrypt.py pkg/USRDIR/EBOOT.BIN extracted/USRDIR/EBOOT.elf --rap "<licence>.rap"
   ```

3. **Read the executable** (the published tools):

   ```sh
   python master/tools/ppu_elf.py info     extracted/USRDIR/EBOOT.elf
   python master/tools/ppu_funcs.py catalogue extracted/USRDIR/EBOOT.elf --out analysis/catalogue.tsv
   python master/tools/ppu_bounds.py functions extracted/USRDIR/EBOOT.elf --out bounds/functions.tsv
   python master/tools/ppu_stubs.py extracted/USRDIR/EBOOT.elf
   ```

4. **Build the compiler** (the published recipe: the sources of the SDK
   1.9.0 generation, in a Debian jessie container; see
   `tools/compiler/README.md`):

   ```sh
   python master/tools/compiler/build.py --source compiler/src --out compiler/cell
   ```

5. **Try a body** (the published tool; the claim is read from the
   draft's header, or given on the command line):

   ```sh
   python master/tools/try_body.py drafts/<area>/sub_XXXXXX.c --cell compiler/cell \
       --docker rac6-ppu-toolchain --disc disc/EBOOT.elf
   python master/tools/todo.py --class ready --limit 20 --disc disc/EBOOT.elf
   ```

   The tool compiles the draft, links it at the measured address,
   applies the SDK's TOC-adjusting call rule and compares every word with
   the retail ones; the differing words are shown and classed.
   `todo.py` sorts the functions no source claims yet.

   Drafts in number come from the lifting chain (the published tool;
   its steps are listed in `docs/GATES.md`):

   ```sh
   python master/tools/todo.py --disc disc/EBOOT.elf --tsv todo-disc.tsv
   python master/tools/lift_bodies.py lift --work lift --todo todo-disc.tsv \
       --disc disc/EBOOT.elf --cell compiler/cell --docker rac6-ppu-toolchain
   ```

   With `--work lift`, the decoded instructions, the screen's
   results, the drafts and the controls stay in this workspace.

6. **Run every accepted body again** (the published tool; the paths are
   given on the command line, relative to this workspace):

   ```sh
   python master/tools/verify_bodies.py --cell ps3gcc-190/out --docker <image> \
       --disc disc/EBOOT.elf --package extracted/USRDIR/EBOOT.elf --keep gate
   ```

   Each source is compiled once and linked at its address in every build
   its header claims; the whole extent is compared, and the claims are
   checked against `config/package-to-disc.tsv` (see `docs/GATES.md`).

7. **Compose the executable** from the kept candidates, and count:

   ```sh
   python master/tools/rebuild_program.py --gate gate --disc disc/EBOOT.elf \
       --package extracted/USRDIR/EBOOT.elf
   python master/tools/progress.py --check
   ```
