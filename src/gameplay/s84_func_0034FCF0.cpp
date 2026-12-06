#include "common.h"
extern "C" void TMainTask_Construct(void* p);
extern "C" void func_00539F80(void* p, void* a, void* b);
extern "C" void* func_000E5540(void* p, s32 k);
extern "C" void func_0034FE10(void* p);
extern "C" u8 D_00877120[];
extern "C" u8 D_000E4CE0[];
extern "C" u8 D_00886A80[];
extern "C" void* volatile D_00872CD8;
extern "C" s8 D_00872C48;
class CC_000E4520 { public: char pad[0x1C]; virtual void v0() {} CC_000E4520(void* a); };
class StaticGimEvilFlame : public CC_000E4520 {
public:
    s32 a, b;
    virtual void v0() {}
    StaticGimEvilFlame();
};
static inline void* get() {
    if (!D_00872CD8) {
        if (!D_00872C48) {
            TMainTask_Construct(D_00877120);
            func_00539F80(D_00877120, D_000E4CE0, D_00886A80);
            D_00872C48 = 1;
        }
        D_00872CD8 = D_00877120;
    }
    return D_00872CD8;
}
StaticGimEvilFlame::StaticGimEvilFlame() : CC_000E4520(func_000E5540(get(), 3)) {
    a = 0;
    b = 0;
    func_0034FE10(this);
}
