#include "common.h"
struct S135Rec { u32 a; u32 b; s32 c; s32 d; s32 e; };
struct S135In { char pad[0xF0]; void* fF0; };
struct S135Obj { char pad[0x18]; f32 f18; char pad2[0xEC]; S135In* f108; };
static const S135Rec s135_tbl[18] = {
{0, 4, 0, 25, 10},
{1000, 5, 1, 22, 7},
{2500, 3, 2, 26, 11},
{7500, 6, 3, 23, 8},
{10000, 2, 0, 0, 0},
{12500, 7, 4, 21, 6},
{15000, 1, 0, 0, 0},
{17500, 0, 0, 0, 0},
{20000, 2, 1, 0, 0},
{25000, 1, 1, 0, 0},
{30000, 0, 1, 0, 0},
{36000, 8, 5, 24, 9},
{42000, 2, 2, 0, 0},
{48000, 1, 2, 0, 0},
{54000, 0, 2, 0, 0},
{60000, 2, 3, 0, 0},
{66000, 1, 3, 0, 0},
{72000, 0, 3, 0, 0},
};
extern "C" char D_007FBC60[];
extern "C" char D_007FBE00[];
extern "C" void func_0045AD50(void*, s32);
extern "C" void func_00681230(void*, void*, s32);
extern "C" void func_002194A0(void* d, void* s, void* a, void* b, int n);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
struct Bs { Bs(void* s, void* a) { func_002194A0(this, s, a, D_007FBE00, 1); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public Bs { public: CSDLIB_RCPtr_CSDLIB_CScene(void* s, void* a) : Bs(s, a) {} virtual void v0(); char pad[0x4]; };
extern "C" void func_0045AEA0(S135Obj* self) {
    u32 i;
    func_0045AD50(self, 0);
    func_0045AD50(self, 1);
    func_0045AD50(self, 2);
    for (i = 0; i < 18; i++) {
        S135Rec r = s135_tbl[i];
        char buf[0x20];
        if (s135_tbl[i].b >= 3) {
            if ((f32)r.a <= self->f18) {
                func_00681230(buf, D_007FBC60, r.c + 4);
                CSDLIB_RCPtr_CSDLIB_CScene o(self->f108->fF0, buf);
                CSDLIB_RCPtrAbs_Construct2(&o, 0);
            }
        }
    }
}
