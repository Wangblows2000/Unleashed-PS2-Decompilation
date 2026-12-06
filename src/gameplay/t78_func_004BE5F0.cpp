#include "common.h"
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* p, int a);
class CSDLIB_RCPtr_CSDLIB_CTexList { public: virtual void v0(); ~CSDLIB_RCPtr_CSDLIB_CTexList() { CSDLIB_RCPtrAbs_Construct2(this, 0); } } __attribute__((aligned(8)));
struct P_004BE5F0 { char pad[0xC]; int pC; };
extern "C" int func_00216E60(void* p);
extern "C" CSDLIB_RCPtr_CSDLIB_CTexList func_002851E0(P_004BE5F0* p);
extern "C" int func_00286520(CSDLIB_RCPtr_CSDLIB_CTexList* t);
extern "C" void func_002184A0(void* p, f32 a, f32 b, f32 c);
extern "C" f32 func_0067B168();
extern "C" void func_003462C0(void* p, int a, int b, int c);
extern "C" void func_003400B0(void* p);
struct S_004BE5F0 {
    char pad[0x174]; int a174; int a178; u8 b180_pad[4]; u8 b180; char pad2[0x724 - 0x181];
    P_004BE5F0* p724; char pad3[0x14]; void* p73C;
};
extern "C" void func_004BE5F0(S_004BE5F0* self) {
    if (func_00216E60(&self->p724)) {
        if (self->p724->pC) {
            int r;
            {
                CSDLIB_RCPtr_CSDLIB_CTexList t = func_002851E0(self->p724);
                r = func_00286520(&t);
            }
            if (r && self->b180 == 1) {
                func_002184A0(&self->p724, 0.0f, 1.0f, 1.0f);
                func_002184A0(&self->p724, 1.0f, 3.40282347e+38f, func_0067B168());
                func_003462C0(self->p73C, self->a174, 1, -1);
                func_003462C0(self->p73C, self->a178, 0, -1);
                func_003400B0(self->p73C);
            }
        }
    }
}
