# FU Globals: DOS v0.93 vs. Win32 NT v0.99a (`DIALGLO.DLL`)

## Exactness Tier & Verification

- **Exactness Tier:** **Tier 1 -- Whole-File Exact** (`cmp -s` exit 0 against untouched reference `DIALGLO.DLL`)
- **Target Binary:** Dialsoft FU Globals v0.99a Public Beta for Worldgroup 3.x NT (`DIALGLO.DLL`, 1999-06-09 14:46:20, packed DOS PE timestamp `0x75ca26c9`)
- **Size:** `167,936` bytes
- **SHA-256:** `b09645d1dd63e695e52d4b97f2254ba6079d2a0260aab0bbd2cfc1dda80467ec`
- **Verification:** Clean rebuild via `python3 build.py --ref <DIALGLO.DLL>` produces 0 differing bytes across all PE regions (`PE header`, `CODE`, `DATA`, `.INIT`, `.idata`, `.edata`, `.reloc`) and passes `cmp -s` with exit 0.
- **Baseline Note:** The unified DOS 0.93 + NT 0.99a C source tree was already present and humanized in `reconstructions/unified-mbbs-repos/fu-globals/src/`. This working directory provides a self-contained, portable NT build (`build.py` + `BUILD.BAT` + `DIALGLO.DEF` + `src/`) with zero hardcoded user paths (generating lowercase `galgsbl.lib` and `galme.lib` via `BC5/BIN/IMPLIB.EXE` from SDK `.def` files).

---

## Binary & Toolchain Comparison

| Attribute | DOS v0.93 (`DIALGLO.DLL`) | NT v0.99a (`DIALGLO.DLL`) |
|---|---|---|
| Format | 16-bit Phar Lap 286 NE DLL | 32-bit Win32 PE DLL (`image_base = 0x400000`) |
| File Size | 253,080 bytes | 167,936 bytes |
| SHA-256 | `8af50938b8565376e187cd96de5a2e23124d41f4f157706fa22fbd7f3f5624da` | `b09645d1dd63e695e52d4b97f2254ba6079d2a0260aab0bbd2cfc1dda80467ec` |
| Compiler | Borland C++ 3.1 (`BCC.EXE`) | Borland C++ 5.0 Aug 1996 (`BCC32.EXE`) |
| Compile Flags | 16-bit large/Phar Lap DLL | `-c -3 -Od -k- -a4 -d -K -w- -DGCWINNT` |
| Linker | Turbo Link 5.1 (`TLINK.EXE /Twd /s /n`) | `TLINK32.EXE` 1.6.71 Feb 1996 (`-V3.10 -Tpd -ap -m -s`) |
| Startup / RTL | `C0PHDLL.OBJ`, `PHAPI.LIB`, `BCH286.LIB` | `BC50/LIB/c0d32.obj`, `cw32mti.lib`, `import32.lib` |
| Host Imports | `GALIMP.LIB`, `GSBLIMP.LIB`, `MSGIMP.LIB` | `cw3220mt.DLL` (47), `KERNEL32.dll` (3), `WGSERVER.EXE` (167), `galgsbl.dll` (14), `galme.dll` (4) |
| Export Count | 11 exports (`_init__dialglo` + 10 runtime hooks) | 161 exports (11 core/hook exports + 150 `_tvar_*` text-variable callbacks) |
| Export DLL Name | `DIALGLO` | `dialglo.DLL` (lowercase recorded in `.edata`, renamed to `DIALGLO.DLL`) |

---

## Translation Units & Line-Count Breakdown

All 5 C translation units and 2 headers are unified under `#ifdef GCWINNT`:

| File | Role | Total Lines | Shared | NT-only (`GCWINNT`) | DOS-only |
|---|---|---:|---:|---:|---:|
| `src/FUGLOB.H` | Structures, flags, globals, prototypes | 1,866 | 0 | 856 | 997 |
| `src/DIALGLO.H` | `.MSG` symbolic IDs (868 NT / 873 DOS) | 1,760 | 1 | 875 | 878 |
| `src/DIALGLO.C` | Lifecycle, config, menus, 110 global commands | 12,128 | 2,645 | 3,456 | 3,275 |
| `src/FUEDIT.C` | Full-screen user profile & Sysop config editors | 3,162 | 1,034 | 774 | 727 |
| `src/FUGRAM.C` | FU-Grams, e-mail replies, command recall, blocks | 4,096 | 944 | 974 | 1,004 |
| `src/FURTKS.C` | Real-time/cycled tasks, credit/day transfers, utils | 3,412 | 679 | 924 | 1,058 |
| `src/FUTVAR.C` | Text variables (`_tvar_*`) and string helpers | 5,017 | 1,049 | 1,425 | 1,328 |

---

## Key Architectural & Functional Differences (DOS 0.93 -> NT 0.99a)

1. **Data Model & Record Alignment (`FUGLOB.H`)**
   - DOS uses 16-bit `int` and 1-byte struct packing; NT uses 32-bit `int` and `-a4` 4-byte alignment across all 18 records (210 fields).
   - DOS `near`/`far` pointer qualifiers and `setmem` calls map to flat 32-bit pointers and standard `memset` on NT.

2. **Exports & Text-Variable ABI (`EXPORTS.TXT`, `FUTVAR.C`)**
   - DOS exports only 11 symbols (module init + real-time kick hooks), keeping the 150 text-variable callbacks internal.
   - NT exports all **161 symbols** with explicit ordinals `@1..@161` via `DIALGLO.DEF` (`_init__dialglo`, 9 `_FUrtkick_*` hooks, 150 `_tvar_*` callbacks, and exported runtime data).

3. **Removal of DOS Host-Routine Patching (`DIALGLO.C`, `FURTKS.C`, `FUGLOB.H`)**
   - DOS uses `PUSHF()`/`POPF()` (`__emit__(0x9C)`/`__emit__(0x9D)`) and `thunk1`/`thunk2` stubs to live-patch host routines in 16-bit memory.
   - NT removes inline host-memory patching entirely and uses clean Worldgroup 3.20 NT APIs (`vdaoff`, `vdaptr`, `usaptr`, `usrptr`, `gmeSendMsg`, `inigmerq`, `clsgmerq`).

4. **Worldgroup 3.20 NT Messaging & SDK Integration (`FUGRAM.C`, `DIALGLO.C`)**
   - NT links against `galme.dll` (`_inigmerq`, `_clsgmerq`, `_valadr`, `_gmeSendMsg`) and `galgsbl.dll` (14 `_btu*` Btrieve/GSBL exports) alongside `WGSERVER.EXE` (167 exports).
   - Includes `gme.h`, `dfaapi.h`, `fsdbbs.h`, and `filexfer.h` from the Worldgroup 3.20 NT SDK.

5. **Message Catalog Differences (`DIALGLO.H`)**
   - NT defines **868** message IDs vs. **873** in DOS.
   - NT-only IDs (3): `EDTCNF6e`, `MYMKDIR`, `UNDEMO2`.
   - DOS-only IDs (8): `DPRMNO`, `EDTCNF6g`, `FPRVINV`, `MKDIR`, `NOINJKY`, `NORLGO`, `NORLGS`, `RLGSANE`.

6. **Release Notes & Preserved Original Defects (`dialglo.rln`, `src/`)**
   - Per `dialglo.rln` (6-2-99 Public Beta): NT v0.99a fixed activation code handling, disk free-space reading, and memory free-space reading, while noting `;durt` and `;vat` were still in progress.
   - Original vendor bugs are preserved verbatim to maintain Tier 1 byte-exactness (documented with `/* (sic) ... */` comments), including undersized `audit_filename[13]`, swapped `memset(system_config->disdate, 7, 0)` arguments in `save_config()`, shared `CF_AFKLONG` flag bit `0x400000` between `CSCHGTY` and `AFKDSCM`, uninitialized `i` passed to `find_online_user()` in command 83, self-comparing `lock == lock` checks, and early-returning `debug_log()`.
