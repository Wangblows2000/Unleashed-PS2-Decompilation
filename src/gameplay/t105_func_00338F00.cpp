#include "common.h"
class CD_000D2760 {
public:
    u32 w0; u32 w4; char* p;
    const char* c_str() const { return (w0 & 1) ? p : (const char*)this + 1; }
    CD_000D2760(const CD_000D2760&);
    ~CD_000D2760();
};
struct S { char p0[0x1A4]; char list[4]; };
extern "C" CD_000D2760 func_00332800(S* s, u32 i);
extern "C" CD_000D2760 func_00332A50(S* s, u32 i);
extern "C" CD_000D2760 func_00332970(S* s, u32 i);
extern "C" void func_002178B0(void* l, const char* t);
extern "C" void func_00338E10(S* s);
extern "C" char D_007D51A0[];
extern "C" char D_007D5060[];
extern "C" char D_007D5040[];
extern "C" char D_007D5070[];
extern "C" char D_007D4FA0[];
extern "C" char D_007D5050[];
extern "C" void func_00338F00(S* s) {
    u32 i;
    for (i = 0; i < 8; i++) func_002178B0(s->list, func_00332800(s, i).c_str());
    func_002178B0(s->list, D_007D51A0);
    for (i = 0; i < 8; i++) func_002178B0(s->list, func_00332A50(s, i).c_str());
    func_00338E10(s);
    for (i = 0; i < 4; i++) func_002178B0(s->list, func_00332970(s, i).c_str());
    for (i = 0; i < 8; i++) {
        CD_000D2760 t = func_00332800(s, i);
        func_002178B0(s->list, t.c_str());
    }
    func_002178B0(s->list, D_007D5060);
    func_002178B0(s->list, D_007D5040);
    func_002178B0(s->list, D_007D5070);
    func_002178B0(s->list, D_007D4FA0);
    func_002178B0(s->list, D_007D5050);
}
