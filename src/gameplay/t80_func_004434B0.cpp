#include "common.h"
extern "C" char D_007FAA38[];
extern "C" char D_007FA8C0[];
extern "C" char D_007FAA48[];
extern "C" char D_007FAA58[];
extern "C" s32 D_0087F7B4[];
extern "C" void func_00217920(void* p, void* s);
extern "C" void func_002194A0(void* d, void* s, void* a, void* b, int n);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
extern "C" void func_00218A70(void* p, void* a, void* b, u32 i);
struct Bs { Bs(void* s, void* a, void* b) { func_002194A0(this, s, a, b, 1); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public Bs { public: CSDLIB_RCPtr_CSDLIB_CScene(void* s, void* a, void* b) : Bs(s, a, b) {} virtual void v0(); char pad[0x4]; };
extern "C" void func_004434B0(char* self) {
    func_00217920(self + 0x80C, D_007FAA38);
    CSDLIB_RCPtr_CSDLIB_CScene a(self + 0x80C, D_007FAA38, D_007FA8C0);
    CSDLIB_RCPtrAbs_Construct2(&a, 0);
    s32 key = D_0087F7B4[0];
    s32 tab[7] = { 0, 6, 1, 2, 3, 4, 5 };
    for (u32 i = 0; i < 7; i++) {
        if (tab[i] == key) {
            func_00218A70(self + 0x80C, D_007FAA38, D_007FAA48, i);
            func_00218A70(self + 0x80C, D_007FAA38, D_007FAA58, i);
            return;
        }
    }
}
