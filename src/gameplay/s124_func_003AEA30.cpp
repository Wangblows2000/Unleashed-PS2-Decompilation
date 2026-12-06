#include "common.h"
extern "C" char D_0087F7B0[];
extern "C" void* D_00872F48;
extern "C" char D_007F00A0[];
extern "C" char D_007F00B0[];
extern "C" char D_007F00C0[];
extern "C" char D_007EFED8[];
extern "C" char D_007EFED0[];
extern "C" int func_0010D330(void*);
extern "C" int func_001ED7D0(void*, int, int);
extern "C" void func_00681230(void*, void*);
extern "C" int func_002173B0(void*, void*);
extern "C" int func_00217440(void*, void*, void*);
extern "C" void func_002178B0(void*, void*);
extern "C" void func_002194A0(void* d, void* s, void* a, void* b, int n);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
struct Bs { Bs(void* s, void* a, void* b) { func_002194A0(this, s, a, b, 1); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public Bs { public: CSDLIB_RCPtr_CSDLIB_CScene(void* s, void* a, void* b) : Bs(s, a, b) {} virtual void v0(); char pad[0x4]; };
struct Buf { char b[0x28]; };
extern "C" void func_003AEA30(char* self, float x) {
    Buf buf;
    char* s0;
    if (func_0010D330(D_0087F7B0)) {
        if (!func_001ED7D0(D_00872F48, 0, 0)) func_00681230(&buf, D_007F00A0);
        else func_00681230(&buf, D_007F00B0);
        s0 = self + 0x854;
    } else {
        func_00681230(&buf, D_007F00C0);
        if (!func_001ED7D0(D_00872F48, 0, 0)) s0 = self + 0xA98;
        else s0 = self + 0xB24;
    }
    if (func_002173B0(s0, &buf)) {
        if (func_00217440(s0, &buf, D_007EFED8)) {
            float f = *(float*)(self + 0xA70);
            if (f < 0.0f) {
                CSDLIB_RCPtr_CSDLIB_CScene a(s0, &buf, D_007EFED0);
                CSDLIB_RCPtrAbs_Construct2(&a, 0);
            } else {
                *(float*)(self + 0xA70) = f - x;
            }
        } else {
            if (func_00217440(s0, &buf, D_007EFED0)) func_002178B0(s0, &buf);
        }
    }
}
