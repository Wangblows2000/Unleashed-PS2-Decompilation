// Family template: func_@A1@(this, func_@A0@(this+N0)); func_@A2@(this, 2, 0x10003E8); func_@A3@(this+N1, func_@A4@(this)) (16-byte class C_@A5@, name assign); func_@A6@(this, 1).
// SYMBOL: func_@SELF@
#include "common.h"
struct C_@A5@ {
    u32 unk0[3];
    virtual ~C_@A5@() {}
    virtual void unk_v1();
};
extern "C" s32 func_@A0@(void* p);
extern "C" void func_@A1@(void* self, s32 v);
extern "C" void func_@A2@(void* self, s32 a, u32 b);
extern "C" C_@A5@ func_@A4@(void* self);
extern "C" C_@A5@ func_@A3@(void* dst, const C_@A5@& src);
extern "C" void func_@A6@(void* self, s32 a);
extern "C" void func_@SELF@(u8* self) {
    func_@A1@(self, func_@A0@(self + @N0@));
    func_@A2@(self, 2, 0x10003E8);
    func_@A3@(self + @N1@, func_@A4@(self));
    func_@A6@(self, 1);
}
