# FU Globals v0.93 (DOS): byte-exact source reconstruction

`python3 build.py` compiles and links `SRC/` with the period toolchain and writes `DIALGLO.DLL`.
`python3 compare.py` compares it with the DLL in the distribution archive and exits 0 only if the
two are identical.

| | |
|---|---|
| Target | Dialsoft FU Globals **v0.93**, DOS (Phar Lap 286 NE DLL), dated 1998-12-28 |
| File | `DIALGLO.DLL`, 253,080 bytes |
| SHA-256 | `8af50938b8565376e187cd96de5a2e23124d41f4f157706fa22fbd7f3f5624da` |
| Result | clean rebuild: `cmp -s` exit 0, same SHA-256 |

## Which version is the latest DOS one

All DLLs were read from the vendor's own archives; `_Cracks/` was not used.

| Archive | DLL |
|---|---|
| `FU Globals 0.93 DOS.zip`, `FU Globals 0.93 DOS [dialg093].zip` | v0.93, 253,080 bytes, same file in both: **the target** |
| `FU Globals 0.91 DOS.zip` | v0.91, 248,984 bytes |
| `FU Globals 0.87 DOS [dialg087].zip` | v0.87, 242,840 bytes |
| `FU Globals 0.85b DOS Upgrade.zip` | v0.85b, 241,816 bytes |
| `... + FU Globals 2.01.zip` (collection) | no DOS DLL. Its `FU Globals WG3.xx.zip` is the NT installer: `FILE_ID.DIZ` says "WG 3.X NT ONLY VERSION", and its `DATA.Z` is the same file (SHA-256 `a46385ff...`) as `FU Globals 0.99a NT [DATA].z` |

## Files

| | |
|---|---|
| `SRC/DIALGLO.C` | initialisation, settings, sysop menus, the 110 global commands, module handlers (61 functions) |
| `SRC/FUEDIT.C` | full screen editors for commands, colors, pictures, preferences, configuration (54) |
| `SRC/FUGRAM.C` | command recall, e-mail, FUgrams, announcements (41) |
| `SRC/FURTKS.C` | kicked and cycled tasks, transfers, host routine patches, retained vendor routine (32) |
| `SRC/FUTVAR.C` | text variables (161) |
| `SRC/FUGLOB.H` | structures, flags, externs and prototypes |
| `SRC/DIALGLO.H` | message numbers, in the order of the product's `DIALGLO.MSG` |
| `SRC/DIALGLO.DEF` | linker definition file; exports come from `EXPORT` in the C code |
| `SRC/MAJORBBS.DEF` | the host's export list, input to IMPLIB |
| `build.py`, `compare.py`, `ne.py` | build and check |

`work/` is made by the build and deleted at the start of the next one.

## Toolchain

Borland C++ 3.1 (BCC), Turbo Link 5.1 and IMPLIB from the same package, Phar Lap 286|DOS-Extender
`C0PHDLL.OBJ`, `PHAPI.LIB` and `BCH286.LIB`, run in headless dosbox-staging. All are used where they
are, under `/home/retroreverse/agent/dedos/research/mbbs-62-td/toolchain`, mounted read-only.

| | SHA-256 |
|---|---|
| `BC31/BIN/BCC.EXE` | `87c6dfbad817eeca31c069043f08063f7122663e51932ad089e6d1c563450d3b` |
| `BC31/BIN/TLINK.EXE` | `ab8b8b96c1bde5ff6f56c8be2c3b928d21ead7430e72b01e3b22f1fa179ad006` |
| `BC31/BIN/IMPLIB.EXE` | `ef489c6a308b42937748a4032792dac3b5f0aa96f212a30e52ddfe533d55c770` |
| `RUN286/BC3/LIB/C0PHDLL.OBJ` | `6a22aed8ab9307d0263e6b9bcf8e42afc1505c6c0e9d7c04192f6e5bf95c4141` |
| `RUN286/BC3/LIB/PHAPI.LIB` | `9a3858381611d55bbdcafa8e3fdb797a759badfca3e0e367dc41cfa618c0ff1c` |
| `RUN286/BC3/LIB/BCH286.LIB` | `290243b6a0da2aa33df2cdae4d6874f6b7bf86707f0ac70565c7490a1a981242` |
| `kit/DLIB/GSBLIMP.LIB` | `b2d1d7eba42bd060915081db0b826319768f5d003ae807fa6f7b3bd3b3d42701` |
| `kit/DLIB/MSGIMP.LIB` | `3082f2481162d0eb2bcfacc3624e1a8c44502934771f0755393031891b62edc4` |

- `GALIMP.LIB` is made by IMPLIB from `MAJORBBS.DEF`, a copy of
  `reconstructions/forgejo-byte-exact/BladeMaster/SRC/MAJORBBS.DEF`.
- Link order: `C0PHDLL DIALGLO FUEDIT FUGRAM FURTKS FUTVAR`, then `PHAPI GALIMP GSBLIMP MSGIMP BCH286`,
  with `/Twd /s /n`. `BCH286` has to be last.

## Rules kept

- C only. No inline assembler. Two macros, `PUSHF()` and `POPF()`, use the compiler's `__emit__()`
  for one instruction each; they save the interrupt flag while a host routine is patched.
- Nothing is changed after TLINK writes the file. `compare.py` is the only thing that reads the
  original DLL.
- No hex byte lists. Two string constants have three or more octal escapes in a row, because their
  characters aren't printable: `PICPFX` (a 3-byte record key prefix) and `seed` in `FURTKS.C`.
- **`seed` and `chkact()` are the vendor's activation check.** They have to be there for the DLL to be
  identical. No activation code is in the source or in this file, and how the check works is
  deliberately not written up. The same goes for the vendor's override in `fuglob()`. Consider that
  before publishing the source.

## If you edit the source

Rebuild and compare after every change. These look odd but matter:

- Each of six variables in `DIALGLO.C` has an `extern` right before its definition (`cmdnam`,
  `prvinp`, `curdat`, `curtim`, `thunk1`, `thunk2`). It changes how the compiler addresses them. The
  other variables must not be declared `extern` in the unit that defines them, hence the
  `#ifndef DIALGLO_C` blocks in `FUGLOB.H`.
- The order of file-scope variables is their order in the data segment.
- `(char near *)"LONG"` in `edtcf6()`, repeated statements in the arms of `if`, and assignments inside
  conditions are needed as they are.
- `fuglob()` only compiles to the same code with all of `dofucmd()` ahead of it in the same file.

## Names and comments

The DLL has no symbols beyond its 11 exports. Function names mostly follow the NT version's
reconstruction in `../fu-globals-nt`; the names of variables, structure fields and flags, and all
comments, are inferred from use and from the product's message file. They are not the vendor's.

## Vendor bugs, kept

- `save_config()`: the size and value given to `setmem()` are swapped, so nothing is cleared.
- `read_config_options()`: CTXFRTY is read the wrong way round; FREE makes credit transfers post as paid.
- `read_config_options()`, `finish_config_page_5()`, `finish_config_page_6()`: one flag bit (`CF_AFKLONG`) holds both the surcharge type and the
  length of the AFK text, so the last one set wins.
- `finish_config_page_6()`: saving screen 6 overwrites the credit transfer surcharge.
- `finish_command()`: reads six help lines into room for five.
- Command 83 passes an uninitialised variable as "may see invisible users"; so does command 77.
- `fuglob()`: after a `/GO` in a macro, clears the macro flag in the wrong variable.

## Not done

- The DLL was not run in a BBS. The claim is identical bytes, nothing more.
- Only the DLL was rebuilt. The `.MSG`, `.MCV`, `.MDF` and `.DAT` files are the vendor's and aren't here.
- Nothing was committed.

## Readability and cross-edition polish (2026-12-23)

Shared private helpers, record tags, editor callbacks, flags, settings fields and text labels now
follow the same vocabulary as the NT edition. For example, both use `text_on`, `message_filename`,
`color_names`, `current_user`, `system_config`, `read_config_options`, `edit_command`,
`send_fugram` and `order_menu_options`. The 150 private text-variable callbacks use the corresponding
NT ABI spellings; all **11 DOS exports** retain their original names and ordinals. Naming provenance is
in `source-names.json`. `.clang-format` records the common four-space K&R style.

- Placeholder identifiers: **0** across all seven reconstructed C/header files.
- Function comments: **349/349**, each ending in its original segment:offset from the baseline map.
  Per unit: DIALGLO 61, FUEDIT 54, FUGRAM 41, FURTKS 32, FUTVAR 161.
- Structure fields: **241/241** have verified hexadecimal offsets, across **24** records.
  The compiler checks all 241 offsets plus 24 record sizes on every build. DOS records retain their
  packed layout and far pointers; the shared vocabulary does not imply the NT storage layout.
- `goto`: **11 → 2**. Nine direct-return substitutions reproduce the original bytes. The two retained
  exits have adjacent `(sic)` explanations: direct return changes BCC 3.1 output. `goto-trials.json`
  records the individual compiler trials. There are **17 `(sic)` notes** in the source overall.
- Every source/header has a file banner. Original defects, the six extern-before-definition pairs,
  the near string cast and the two approved flag-save/restore intrinsics have `(sic)` notes.
- Clean rebuild, native comparison and literal **`cmp -s`: exit 0**; **253,080 bytes**.
- Verified SHA-256: **`8af50938b8565376e187cd96de5a2e23124d41f4f157706fa22fbd7f3f5624da`**.

### Repeat the checks

```
python3 -B -m unittest -v test_source_audit
python3 -B audit_source.py
```

The audit runs the normal clean `build.py` and `compare.py`, then invokes literal `cmp -s` against an
archive extraction inside `.audit-reference/` and removes that temporary directory. `audit-result.json`
and `audit-build.log` are the latest results. `--source-only` provides a quick source check.

The **22 regression/mutation tests pass**. Earlier verification checked the DLL, leaving documentation
coverage, source naming and field annotations unchecked. The audit now inventories lexical C
functions and fields, validates addresses against the fresh linker map, checks every field/size with
the actual Borland compiler, rejects all placeholder families and unexplained jumps, and rejects
unapproved instruction sources and hex byte runs. The test suite deliberately breaks each rule,
including nested-record coverage and split OMF layout records.

`source-contract.json` pins original function addresses; `structure-layouts.json` contains compiler
`offsetof`/`sizeof` values; `source-invariants.json` pins file-scope ordering and retained routines.
Do not regenerate these contracts to bypass a failure. `LAYOUT.C` is generated in `work/`, compiled
with the production headers/flags, and **never linked** into the DLL. `work/` is still removed at the
start of every build. Temporary polish scripts, baseline logs, backups and Python caches were removed.

This is source-only polish with unchanged runtime bytes. No live-host behavior claim was added.
Vendor-only assets were not added, sensitive vendor internals were not documented, and no commits or
pushes were made.
