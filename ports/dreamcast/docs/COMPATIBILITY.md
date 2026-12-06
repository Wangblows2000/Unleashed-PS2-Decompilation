# Compatibility ledger

| System | Status | Notes |
|---|---|---|
| Entry/boot | Replaced (platform) | KOS `main` in `src/main.c`; original `main` (SLUS) not yet linked. |
| Video | Platform stub | PVR init + frame loop only. |
| Input | Platform stub | Maple poll, START+A exit (test only). |
| All gameplay | Not yet integrated | — |

## Known behavioural differences
- None yet (no original code linked).

## Regression tests
- Boot test in flycast-headless: serial selftest lines, sizeof checks (int/long/ptr 4, double 8 with `-m4-single`).

## Outstanding
- PS2 `long` in EE code: mwccps2 EABI64 `long` may be 64-bit in some code paths; audit before linking.
