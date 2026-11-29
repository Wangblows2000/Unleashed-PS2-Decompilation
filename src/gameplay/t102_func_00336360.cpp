#include "common.h"
// For three named entries on self+0x1BC, plays a sound when their value crosses two thresholds (TENTATIVE roles).
class CD_000D2760 {
public:
    u32 w0; u32 w4; char* p;
    const char* c_str() const { return (w0 & 1) ? p : (const char*)this + 1; }
    CD_000D2760(const CD_000D2760&);
    ~CD_000D2760();
};
struct T102S { char pad[0x74]; int st[3]; char pad2[0x1BC - 0x80]; char list[4]; };
extern "C" f32 D_0075FE68[];
extern "C" f32 D_0075FE78[];
extern "C" char D_007D4FB0[];
extern "C" CD_000D2760 func_00332790(T102S* s, u32 i);
extern "C" int func_00217A50(void* l, const char* n);
extern "C" int func_00217440(void* l, const char* n, const char* t);
extern "C" f32 func_002181F0(void* l, const char* n);
extern "C" void func_002C5C30(int id, int a, int b, int c);
extern "C" void func_00336360(T102S* self) {
    for (u32 i = 0; i < 3; i++) {
        CD_000D2760 s = func_00332790(self, i);
        if (func_00217A50(self->list, s.c_str())) continue;
        if (!func_00217440(self->list, s.c_str(), D_007D4FB0)) continue;
        f32 lo = D_0075FE68[i];
        f32 hi = D_0075FE78[i];
        f32 v = func_002181F0(self->list, s.c_str());
        if (v >= hi) {
            if (self->st[i] == 1) {
                self->st[i] = 2;
                func_002C5C30(0x1903A9, 0x10, 1, 0);
            }
        } else if (v >= lo) {
            if (self->st[i] == 0) {
                self->st[i] = 1;
                func_002C5C30(0x1803A9, 0x10, 1, 0);
            }
        }
    }
}
