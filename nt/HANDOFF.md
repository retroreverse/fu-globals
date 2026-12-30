# FU Globals 95/NT v0.99a: `DIALGLO.DLL` rebuilt from C

`DIALGLO.DLL` builds from the C in `src/` and is byte-identical to the archived original.

| | |
|---|---|
| Target | FU Globals 95/NT v0.99a Public Beta (Dialsoft), `DIALGLO.DLL`, dated 1999-06-09 14:46:20 |
| Built file | `DIALGLO.DLL`, 167,936 bytes |
| SHA-256 | `b09645d1dd63e695e52d4b97f2254ba6079d2a0260aab0bbd2cfc1dda80467ec` |
| `cmp -s DIALGLO.DLL reference/DIALGLO.DLL` | exit 0 |

## Why this target

It is the only FU Globals NT DLL in the three archives named for this job.

- `FU Globals 0.99a NT.zip` holds the DLL inside `DATA.Z` (InstallShield 3).
- The "FU Globals 2.01" collection holds `FU Globals WG3.xx.zip`. Its `DATA.Z` has the same SHA-256
  (`a46385ff…`), so there is no 2.01 NT build there. The loose `FU Globals 0.99a NT [DATA].z` is that file too.
- `FU Globals unknown … NT [dialwsnt].zip` is a different product, Dialsoft Web Spinner. It has no
  FU Globals DLL.

`_Cracks/` and the key generators in the collection were not opened or used.

## Build

    python3 -B build_exact.py

This removes old outputs, checks the source rules, compiles, links and compares. It exits 0 only if the
result is identical. `python3 -B verify_exact.py` repeats the comparison alone. `OBJ/`, `faketime-prefix/`
(about 690 MB of Wine state) and the `EXACT.*`, `UNITS.LOG`, `.MAP`, `.DEF` and `.json` files are generated.

To extract the reference again, unzip `DATA.Z` from the 0.99a archive, then run
`python3 tools/unisz.py DATA.Z outdir`.

## Toolchain

The file has no Rich header and carries linker version 2.25, so it is a Borland build. Paths are in `config.py`.

| Part | File | SHA-256 |
|---|---|---|
| Compiler, Borland C++ 5.0 | `research/nt-gsbl/toolchain/BC5/BIN/BCC32.EXE` | `34a8deaee43b94d2…` |
| Linker, TLINK32 1.6.71 | `research/nt-gsbl/toolchain/BC50/BIN/tlink32.exe` | `811f05efdf6e7c3b…` |
| Startup object | `BC50/LIB/c0d32.obj` | `b9055fd26dfc1359…` |
| Run-time library | `BC50/LIB/cw32mti.lib` | `f34b5be14c04cc86…` |
| Win32 imports | `BC50/LIB/import32.lib` | `fbea7a2ac0f8ed15…` |
| `galgsbl.lib` | Worldgroup NT server build kit, `GCBUILD/WNT` | `23572b94e8172e17…` |
| `galme.lib` | Worldgroup NT server build kit, `GCBUILD/WNT` | `9611f069da2bff2a…` |
| `wgserver.lib` | `research/elwynor-rebuilds/ezeglobs/build/nt-sdk` | `8b69ca2630fc1287…` |
| Clock | `libfaketime.so.1`, `research/elwynor-rebuilds/ezedmpst` | `3d522c40cd551231…` |

- Compile: `-c -3 -Od -k- -a4 -d -K -w- -DGCWINNT`, Worldgroup 3.20 headers in `vendor/inc`.
- Link: `-V3.10 -Tpd -ap -m -s`, objects in the order DIALGLO, FUEDIT, FUGRAM, FURTKS, FUTVAR.
- Library order: cw32mti, import32, galgsbl, galme, wgserver. It decides the order of the import table.
- 161 exports, with ordinals taken from the options order of `src/EXPORTS.TXT`.
- The linker must be given the name `module_descriptor.DLL`, which it records in the export directory. The script
  then renames the file.
- TLINK32 writes the link time itself. It runs under libfaketime at 1999-06-09 14:46:20, on a private Wine
  session. `WINEPREFIX` is always `faketime-prefix/` here and `winemenubuilder.exe` is flags.
- The BC5 linker set (TLINK32 1.6.72) does not match: its startup object is 0x3C bytes longer.
- Nothing is changed in the file after the link.

`EXACT.LOG` may show a Wine "Unhandled division by zero" options from the faked-clock session. TLINK32 still
exits 0 with no errors or warnings, and the output is identical.

## Source

| File | Contents |
|---|---|
| `DIALGLO.C` | module entry points, configuration, the global commands (`dispatch_global_command`) |
| `FUEDIT.C` | full-screen editors for the user profile and the Sysop configuration |
| `FUGRAM.C` | FU-Grams, E-mail replies, block messages |
| `FURTKS.C` | timed background work, credit and day transfers, Sysop utilities |
| `FUTVAR.C` | text variables, string helpers |
| `fuglob.h` | structures, flag names, prototypes |
| `module_descriptor.h` | message numbers |

There is no assembly and there are no hex byte runs (`check_source.py`). Exported names are original. Names of
other functions, locals, structure members and flags are reconstructed, so they may differ from Dialsoft's.

### Original defects, kept because the bytes require them

- `audit_filename[13]` is too small for the `FU_AUDIT\MMDDYYYY.TXT` name that `set_audit_filename()` writes to it.
- `save_config()` calls `memset(system_config->disdate,7,0)`, with value and length swapped, so it clears nothing.
- One macro path clears `FF_INMAC` in `system_flags`, where `UF_INMAC` in `current_user->flags` looks intended.
- Command 83 passes `i` to `find_online_user()` without setting it.
- `CSCHGTY` and `AFKDSCM` share configuration flag 0x400000.
- Two status functions test `lock==lock`.
- `debug_log()` returns before its logging code.

## Checks

- Clean rebuild with all outputs and the Wine prefix deleted first: 0 differing bytes in the whole file.
- `cmp -s` exit 0 against `reference/DIALGLO.DLL` and against a fresh extraction from `FU Globals 0.99a NT.zip`.
- The DLL was not run in a Worldgroup server.
- Reference archives were only read. Nothing was committed to git.

## Readability and cross-edition polish (2026-12-23)

The DOS and NT source now share descriptive helper, record, editor, flag, field and text-label names.
Examples include `text_on`, `message_filename`, `color_names`, `current_user`, `system_config`,
`read_config_options`, `edit_command`, `send_fugram` and `order_menu_options`. The latter correctly
names the NT helper previously called `fedins`: it reorders a menu page, matching DOS behavior.
All **161 exports and ordinals**, including the text-variable ABI and runtime data export, are
unchanged; `src/EXPORTS.TXT` remains byte-for-byte unchanged. `source-names.json` records naming
provenance, and `.clang-format` records the common four-space K&R style.

- Placeholder identifiers: **0** across all seven reconstructed C/header files.
- Function comments: **351/351**, each ending in an original virtual address from the baseline map
  (`image base + .text RVA + map offset`). Per unit: DIALGLO 61, FUEDIT 54, FUGRAM 40, FURTKS 31,
  FUTVAR 165.
- Structure fields: **210/210** have verified hexadecimal offsets, across **18** records, including
  anonymous nested switch-table fields. The compiler checks 210 offsets plus 18 record sizes on
  every build. Nested offsets are relative to the nested record; the enclosing field has its own
  outer offset. Four-byte alignment and NT-specific record sizes remain intact.
- `goto`: **0 → 0**, with no retained jumps requiring a note. There are **12 `(sic)` notes** overall,
  including the original undersized audit filename buffer, swapped clear arguments, macro flag
  mismatch, self-comparisons and disabled debug-log entry point.
- Every source/header has a file banner. The existing `check_source.py` rules remain enabled.
- Clean rebuild, native comparison and literal **`cmp -s`: exit 0**; **167,936 bytes**.
- Verified SHA-256: **`b09645d1dd63e695e52d4b97f2254ba6079d2a0260aab0bbd2cfc1dda80467ec`**.

### Repeat the checks

```
python3 -B -m unittest -v test_source_audit
python3 -B audit_source.py
```

The audit runs clean `build_exact.py` and `verify_exact.py`, then literal `cmp -s` against
`reference/DIALGLO.DLL`. `audit-result.json` and `audit-build.log` are the latest results.
`--source-only` provides a quick source check.

The **22 regression/mutation tests pass**. Earlier checks proved output equality but did not enforce
source naming, documentation coverage or layout annotations. The new audit inventories lexical C
functions and fields, validates addresses against the fresh linker map, checks every field/size using
the production Borland compiler, rejects every placeholder family and unexplained jump, and rejects
instruction sources and hex byte runs. Tests deliberately break each rule, including nested-record
coverage and split OMF layout records.

`source-contract.json` pins original addresses; `structure-layouts.json` contains compiler-produced
`offsetof`/`sizeof` values; `source-invariants.json` pins file-scope ordering, retained routines and
the exact export-list hash. Do not regenerate these contracts to bypass a failure. The generated
`OBJ/LAYOUT.C` probe uses the production flags/headers and is **never linked** into the DLL.

Generated build outputs are replaced on every build. Temporary polish scripts, baseline logs,
backups and Python caches were removed; `reference/`, `vendor/` and the scoped Wine prefix remain.
Wine operations keep `WINEPREFIX` at this directory's `faketime-prefix/` and disable
`winemenubuilder.exe`; server termination is scoped through that environment.

This is source-only polish with unchanged runtime bytes. No live-server behavior claim was added.
Vendor-only assets were not added, sensitive vendor internals were not documented, and no commits or
pushes were made.
