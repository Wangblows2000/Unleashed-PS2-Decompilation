#include "common.h"
extern "C" void TMainTask_Construct(void* p);
extern "C" void func_00539F80(void* a, void* b, void* c);
extern "C" void* func_000E5540(void* p, s32 n);
extern "C" void func_004CE220(void* p);
extern "C" u8 D_00877120[];
extern "C" u8 D_000E4CE0[];
extern "C" u8 D_008986D0[];
extern "C" void* D_00872CD8;
extern "C" s8 D_00872C48;
static inline void* getp() {
    if (D_00872CD8 == 0) {
        if (D_00872C48 == 0) {
            TMainTask_Construct(D_00877120);
            func_00539F80(D_00877120, D_000E4CE0, D_008986D0);
            D_00872C48 = 1;
        }
        D_00872CD8 = D_00877120;
    }
    return func_000E5540(D_00872CD8, 3);
}
class CC_000E4520 { public: char pad[0x1C]; virtual void v0() {} CC_000E4520(void* p); };
class C_0085C830 : public CC_000E4520 {
public:
  virtual void v0() {}
  C_0085C830();
};
C_0085C830::C_0085C830() : CC_000E4520(getp()) {
    func_004CE220(this);
}
