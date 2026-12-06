#include "common.h"
struct Pn { char pad[0x30]; };
extern u8 D_00872C90[8];
extern u8 D_00872C98;
extern u32 D_00872C9C;
extern Pn D_00877280[];
extern "C" u32 func_000D5460(Pn*, u32, int);
extern "C" u32 func_000D53D0(Pn*, u32, int);
extern "C" u32 Heap_Alloc(u32 size, int b, int c, int d) {
    int s1 = 0;
    u32 r;
    u32 sz;
    u8 st = D_00872C90[D_00872C98];
    if (st == 11) {
        if (D_00872C9C & 1) {
            if (size < 0x401) {
                s1 = 1;
                D_00872C98++;
                D_00872C90[D_00872C98] = 10;
            }
        }
    } else if (st == 5) {
        size = (size + 0xFF) & ~0xFF;
    }
    sz = size;
retry:
    if (s1) r = func_000D5460(&D_00877280[D_00872C90[D_00872C98]], sz, b);
    else r = func_000D53D0(&D_00877280[D_00872C90[D_00872C98]], sz, b);
    if (s1) {
        s1 = 0;
        D_00872C90[D_00872C98] = 0;
        D_00872C98--;
        if (r == 0) goto retry;
    }
    return r;
}
/* Heap_Alloc was func_000D6550 (address 0x000D6550); evidence: analysis/naming/names.csv */
