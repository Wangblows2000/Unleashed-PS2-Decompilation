/* The pad's action map, once an update for every map: func_000E2160 (map m, set n, pad p) and what it calls for each of the ~14 rows,
 * action on and off (pad_map.h) -- (bin2asm, no decomp source).
 * map: actions held +0, up +4, pressed +8, released +0xC, repeat +0x10, updates held +0x14 [32], copy of the pad +0x94, set +0x100, sets +0x104
 * { -, -, rows, count }, table +0x114 (its slots start at +8). row (28 bytes): action bit +0, kind +4, how many buttons +8, how they combine +9,
 * buttons +0xC / +0x10 / +0x14, index of the action's counter +0x18.
 * The rows' tests (slots 0-4: 0xE25C0 buttons, 0xE2820 / 0xE28F0 stick directions, 0xE2890 / 0xE2960 stick moved) are done here when the table holds
 * those very functions, as all five tables of the game do; slot 5 differs from table to table and is always called.
 * Verification: tests/asm_c/test_padmap.sh. */
#include "pad_map.h"
#define CALL(k, fn, ...) ((fn)mips_ic(&ic[k], W(W(m + 0x114) + 8 + 4 * (k))))(__VA_ARGS__)
typedef void (*row_fn)(u32, u32, u32, u32);
extern "C" {
void func_000E25C0(void); void func_000E2820(void); void func_000E2890(void); void func_000E28F0(void); void func_000E2960(void); void func_000E29C0(void);
void func_000E29D0(void); void func_000E2B30(void);
}
/* 1 on, 0 off, -1 neither (a row the original leaves alone) */
SH_INL s32 buttons(u32 p, u32 row) {
    const u32 now = W(p), a = now & W(row + 0xC), how = B(row + 9);
    switch (B(row + 8)) {
    case 1: return a != 0;
    case 2:
        if (how == 1) return a || (now & W(row + 0x10));
        if (how == 2) return a && (W(p + 8) & W(row + 0x10));
        return -1;
    case 3:
        if (how == 1) return a || (now & W(row + 0x10)) || (now & W(row + 0x14));
        if (how == 2) return (a && (now & W(row + 0x10))) || (W(p + 8) & W(row + 0x14));
        return -1;
    }
    return -1;
}
SH_INL bool usual_table(u32 t) {
#define IS(k, f) (W(t + 8 + 4 * (k)) == (u32)(uintptr_t)&func_##f)
    return IS(0, 000E25C0) && IS(1, 000E2820) && IS(2, 000E2890) && IS(3, 000E28F0) && IS(4, 000E2960) && IS(6, 000E29D0) && IS(7, 000E2B30);
}
extern "C" void func_000E2160(u32 m, u32 n, u32 p) {   /* argmask: 3 0 0 - */
    static dc_ic_t ic[6];
    for (u32 i = 0x94; i < 0xE8; i += 4) W(m + i) = W(p + i);
    W(m + 0xF8) = W(p + 0xF8); W(m + 0xFC) = W(p + 0xFC);
    W(m + 0x100) = n;
    const u32 set = m + 0x104 + 16 * n;
    const bool usual = usual_table(W(m + 0x114));
    u32 mapped = 0;
    for (u32 i = 0; i < W(set + 0xC); i++) {
        const u32 row = W(set + 8) + 28 * i, kind = W(row + 4);
        mapped |= W(row);
        if (kind > 5) continue;
        if (!usual || kind == 5) {
            if (W(W(m + 0x114) + 8 + 4 * kind) != (u32)(uintptr_t)&func_000E29C0) CALL(kind, row_fn, m, set, p, i);
            continue;
        }
        const s32 on = kind == 0 ? buttons(p, row) : kind == 1 ? (B(p + 0xD9) & W(row + 0xC)) != 0 : kind == 2 ? B(p + 0xD8) != 0
                       : kind == 3 ? (B(p + 0xE9) & W(row + 0xC)) != 0 : B(p + 0xE8) != 0;
        if (on > 0) action_on(m, m, row, 7);
        else if (!on) action_off(m, row);
    }
    W(m) &= mapped; W(m + 8) &= mapped; W(m + 4) |= ~mapped;   /* actions without a row are up */
    for (u32 c = m + 0x14, b = mapped; c != m + 0x94; c += 4, b >>= 1) if (!(b & 1)) W(c) = 0;
}
