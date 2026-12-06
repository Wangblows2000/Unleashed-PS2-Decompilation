#include "common.h"
extern "C" char D_007EFF08[];
extern "C" char D_007EFF18[];
extern "C" char D_0087F7B0[];
extern "C" int func_0010D330(void* a);
extern "C" void func_00217920(void* a, void* b);
extern "C" void func_002194A0(void* d, void* s, void* a, void* b, int k);
extern "C" void func_00217600(void* a, void* b, f32 f);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
struct Bs { Bs(void* s) { func_002194A0(this, s, D_007EFF08, D_007EFF18, 5); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public Bs { public: CSDLIB_RCPtr_CSDLIB_CScene(void* s) : Bs(s) {} virtual void v0(); char pad[0x4]; };
extern "C" void func_003A60A0(char* self) {
    self[0xA47] = 0;
    self[0xA48] = 1;
    if (func_0010D330(D_0087F7B0)) {
        func_00217920(self + 0x854, D_007EFF08);
        CSDLIB_RCPtr_CSDLIB_CScene a(self + 0x854);
        CSDLIB_RCPtrAbs_Construct2(&a, 0);
        func_00217600(self + 0x854, D_007EFF08, 0.0f);
    } else {
        func_00217920(*(void**)(self + 0x86C), D_007EFF08);
        CSDLIB_RCPtr_CSDLIB_CScene a(*(void**)(self + 0x86C));
        CSDLIB_RCPtrAbs_Construct2(&a, 0);
        func_00217600(*(void**)(self + 0x86C), D_007EFF08, 0.0f);
    }
}
