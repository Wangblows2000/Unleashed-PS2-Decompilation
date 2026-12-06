// near miss: 10/57 words, collected from session-12 Phase 4 worker drafts
#include "common.h"
class UnkVirt_0031FEB0 {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
};
struct O_31FEB0 { UnkVirt_0031FEB0* m; };
extern "C" s32 D_008709A4;
extern "C" s32 func_0031FFA0(O_31FEB0*);
extern "C" s32 func_00320110(O_31FEB0*);
extern "C" void func_00320210(O_31FEB0*);
extern "C" void func_000D93D0(UnkVirt_0031FEB0*);
extern "C" void func_000D0780(void);
extern "C" s32 func_000D06B0(s32);
extern "C" void func_000D0520(void);
extern "C" void func_000D9250(UnkVirt_0031FEB0*, s32);
static inline bool isZero_31FEB0(u32 n) { return !(n != 0); }
extern "C" s32 func_0031FEB0(O_31FEB0* o) {
    o->m->v6();
    s32 r = 0;
    u32 n = D_008709A4;
    while (!isZero_31FEB0(n) && r == 0) {
        if (D_008709A4 != 0) {
            r = func_0031FFA0(o);
            D_008709A4--;
        } else {
            r = func_00320110(o);
        }
        func_000D93D0(o->m);
        n--;
    }
    func_00320210(o);
    func_000D0780();
    if (func_000D06B0(0)) {
        if (r == 0) {
            r = 3;
            func_000D0520();
            func_000D9250(o->m, 0xC);
        }
    }
    return r;
}
