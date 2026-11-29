#include "common.h"
struct CO_000DCC90_000D2760;
extern "C" void func_000F98C0(CO_000DCC90_000D2760* d, const CO_000DCC90_000D2760* s);
struct CO_000DCC90_000D2760 {
    u32 unk0;
    u32 unk4;
    u32 unk8;
    CO_000DCC90_000D2760(u32 a);
    CO_000DCC90_000D2760(const CO_000DCC90_000D2760& o) { func_000F98C0(this, &o); }
    ~CO_000DCC90_000D2760();
};
extern "C" s32 func_00119AD0(void* L);
extern "C" void func_001192E0(void* L, s32 i, u32* v);
extern "C" bool func_003652D0(void* self, CO_000DCC90_000D2760 a, CO_000DCC90_000D2760 b);
extern "C" s32 func_00365A20(void* self, void* L) {
    s32 n = func_00119AD0(L);
    if (n == 3) {
    u32 u;
    u32 w;
    u = 0;
    if (n >= 2) func_001192E0(L, 2, &u);
    CO_000DCC90_000D2760 a(u);
    w = 0;
    if (n >= 3) func_001192E0(L, 3, &w);
    CO_000DCC90_000D2760 b(w);
    if (func_003652D0(self, a, b)) return 1;
    return 0;
    }
    return 0;
}
