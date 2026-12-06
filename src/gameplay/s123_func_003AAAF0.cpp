#include "common.h"
extern "C" char D_007F0960[];
extern "C" char D_007F0970[];
extern "C" char D_007EFED8[];
extern "C" char D_007EFED0[];
extern "C" void* D_00872F48;
extern "C" int func_00217440(void* a, void* b, void* c);
extern "C" int func_002173B0(void* a, void* b);
extern "C" int func_001ED7D0(void* a, int b, int c);
extern "C" void func_002194A0(void* d, void* s, void* a, void* b, int n);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
struct BsA { BsA(void* s, void* a) { func_002194A0(this, s, a, D_007EFED0, 1); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public BsA { public: CSDLIB_RCPtr_CSDLIB_CScene(void* s, void* a) : BsA(s, a) {} virtual void v0(); char pad[0x4]; };
extern "C" void func_003AAAF0(char* self) {
    if (func_00217440(self + 0x7DC, D_007F0960, D_007EFED8)) {
        if (func_002173B0(self + 0x7DC, D_007F0960)) {
            if (func_001ED7D0(D_00872F48, 0, 0)) {
                CSDLIB_RCPtr_CSDLIB_CScene a(self + 0x7DC, D_007F0960);
                CSDLIB_RCPtrAbs_Construct2(&a, 0);
            }
        }
    }
    if (func_00217440(self + 0x7DC, D_007F0960, D_007EFED0)) {
        func_002173B0(self + 0x7DC, D_007F0960);
    }
    if (func_00217440(self + 0x7DC, D_007F0970, D_007EFED8)) {
        if (func_002173B0(self + 0x7DC, D_007F0970)) {
            if (func_001ED7D0(D_00872F48, 0, 0)) {
                CSDLIB_RCPtr_CSDLIB_CScene b(self + 0x7DC, D_007F0970);
                CSDLIB_RCPtrAbs_Construct2(&b, 0);
            }
        }
    }
    if (func_00217440(self + 0x7DC, D_007F0970, D_007EFED0)) {
        func_002173B0(self + 0x7DC, D_007F0970);
    }
}
