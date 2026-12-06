#include "common.h"
struct E { u32 a, b, c, d, e; };
struct S { char pad0[8]; f32 f8; f32 fC; char pad10[0x18 - 0x10]; f32 f18; char pad1C[0x38 - 0x1C]; f32 f38; char pad3C[0x108 - 0x3C]; char* p108; };
extern "C" E D_00765780[];
extern "C" u8 D_00872278;
extern "C" char D_007FBC60[], D_007FBD88[], D_007FBD90[];
extern "C" void func_0045AEA0(S* s);
extern "C" void func_00458790(S* s, u32 i);
extern "C" int func_00681230(char* buf, const char* fmt, ...);
extern "C" void func_002194A0(void* d, void* s, void* a, void* b, int n);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
struct Bs { Bs(void* s, char* a, char* b) { func_002194A0(this, s, a, b, 1); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public Bs { public: CSDLIB_RCPtr_CSDLIB_CScene(void* s, char* a, char* b) : Bs(s, a, b) {} virtual void v0(); char pad[4]; };
extern "C" int func_0045A1D0(S* self, f32 a, f32 b) {
    for (u32 i = 0; i < 0x12; i++) {
        E e = D_00765780[i];
        if ((f32)e.a <= a && (f32)e.a > b) {
            if (D_00872278) {
                f32 v = (self->f8 + self->fC) - (f32)e.a;
                if (self->f38 <= 0.0f) self->f38 = v;
            }
            self->f18 = (f32)e.a;
            func_0045AEA0(self);
            E e2 = D_00765780[i];
            char buf[0x20];
            if (e2.b >= 3) {
                func_00681230(buf, D_007FBC60, e2.c + 4);
                CSDLIB_RCPtr_CSDLIB_CScene o(*(void**)(self->p108 + 0xF0), buf, D_007FBD88);
                CSDLIB_RCPtrAbs_Construct2(&o, 0);
            } else {
                func_00681230(buf, D_007FBC60, e2.b + 1);
                CSDLIB_RCPtr_CSDLIB_CScene o(*(void**)(self->p108 + 0xF0), buf, D_007FBD90);
                CSDLIB_RCPtrAbs_Construct2(&o, 0);
            }
            func_00458790(self, i);
            return 1;
        }
    }
    return 0;
}
