#include "common.h"
struct T62G527 { s32 x; s32 idx; u64 tab[8]; };
extern "C" T62G527 D_00768C80;
extern "C" char D_0089EB00[];
extern "C" s32 D_00873E44;
extern "C" void* D_00873E40;
extern "C" void func_00538270(void* p, s32 n, long id, u64 v);
extern "C" void* func_005381A0(void* p, s32 sz, s32 n);
extern "C" void func_00538210(void* q);
extern "C" void func_00527EB0(s32 a) {
    D_00873E44 = 0;
    D_00768C80.idx = a;
    for (s32 i = 0; i < 2; i++) {
        func_00538270(D_0089EB00, D_00873E44++, i + 0x4E, D_00768C80.tab[D_00768C80.idx]);
    }
    D_00873E40 = func_005381A0(D_0089EB00, 0x30, D_00873E44);
    func_00538210(D_00873E40);
}
