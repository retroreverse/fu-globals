# FU Globals (`DIALGLO.DLL`)

Unified MajorBBS / Worldgroup source repository (DOS + NT + support utilities).

## Status Summary

| Field | Value |
|---|---|
| **Module / Game** | FU Globals |
| **DLL / Binary ID(s)** | `DIALGLO.DLL` |
| **Version(s)** | 0.93 (DOS) / 0.99a (NT) |
| **DOS Platform** | Yes (BC++ 3.1 NE16) |
| **NT Platform** | Yes (BC++ 5.0 PE32) |
| **DOS Byte-Exact** | Whole-DLL Exact (`cmp -s` exit 0) |
| **NT Byte-Exact** | Whole-DLL Exact (`cmp -s` exit 0) |
| **Humanization** | Full |
| **Source Unification** | Unified `src/` with `#ifdef GCWINNT` (7 merged files, 0 DOS-only, 0 NT-only) |
| **Support Utilities** | None |

## Build & Verification

```bash
python3 build.py                 # build & verify all targets (DOS, NT, utils)
python3 build.py --target dos    # DOS only (or BUILD_TARGET=dos)
python3 build.py --target nt     # NT only  (or BUILD_TARGET=nt)
python3 build.py --target utils  # support utilities only
```

Original per-target handoff and recovery notes are preserved in `dos/`, `nt/`, `utils/`, or `docs/`.

## Known Original Bugs & DOS/NT Divergences (For Future Light-Patch Pass)

> Kept verbatim in this repository to preserve byte-exactness (`cmp -s` exit 0). Planned for cleanup in a future light-patch branch.

- **DOS→NT uppercase type macros / search-and-replace artifacts:** Uses `CHAR, INT, LONG, SHORT, UCHAR, UINT, ULONG, USHORT` (often from lazy DOS 16-bit `int`/`long` → NT Win32 search-and-replace porting).
- **Preserved original bugs / `(sic)` quirks:**
  - `DIALGLO.C`: /* (sic) Keep this extern immediately before its definition: BCC selects different addressing. */
  - `DIALGLO.C`: /* (sic) Keep this extern immediately before its definition: BCC selects different addressing. */
  - `DIALGLO.C`: /* (sic) Keep this extern immediately before its definition: BCC selects different addressing. */
  - `DIALGLO.C`: /* (sic) Keep this extern immediately before its definition: BCC selects different addressing. */
  - `DIALGLO.C`: /* (sic) Keep this extern immediately before its definition: BCC selects different addressing. */
  - `DIALGLO.C`: /* (sic) Keep this extern immediately before its definition: BCC selects different addressing. */

