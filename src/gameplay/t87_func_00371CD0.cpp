#include "common.h"
class CO_000F98C0_000D2760 { public: char pad[0xC]; CO_000F98C0_000D2760(int); ~CO_000F98C0_000D2760(); };
extern "C" void* D_00872CC0;
extern "C" s8 D_00872C34;
extern "C" char D_00874C40[];
extern "C" char D_00890C08[];
extern "C" void func_000E1670(void*);
extern "C" void func_000E16E0();
extern "C" void func_00539F80(void*, void (*)(), void*);
extern "C" int func_000E18A0(void*, int, int);
extern "C" void func_00372050(void*, const CO_000F98C0_000D2760&, u32*, int);
extern "C" void func_00372130(void*, const CO_000F98C0_000D2760&, u32*);
extern "C" int func_00371CD0(void* self, int a, int b, int idx) {
    u32 x;
    u32 y;
    if (idx < 0 || idx > 3) idx = 0;
    if (!D_00872CC0) {
        if (!D_00872C34) {
            func_000E1670(D_00874C40);
            func_00539F80(D_00874C40, func_000E16E0, D_00890C08);
            D_00872C34 = 1;
        }
        D_00872CC0 = D_00874C40;
    }
    int r = func_000E18A0(D_00872CC0, idx, 0);
    if (!r) return 0;
    func_00372050(self, CO_000F98C0_000D2760(a), &x, r);
    func_00372130(self, CO_000F98C0_000D2760(b), &y);
    return (x & y) != 0;
}
