#include "common.h"
extern "C" void* D_00803288[3];
extern "C" void* D_008032A0[3];
extern "C" void* D_008032D0[3];
extern "C" void* D_008032B8[3];
extern "C" char D_00803340[];
extern "C" char D_00803348[];
extern "C" s32 func_002173B0(void* p, void* a);
extern "C" s32 func_00217440(void* p, void* a, void* b);
extern "C" s32 func_00217A50(void* p, void* a);
extern "C" void func_00217920(void* p, void* a);
extern "C" void func_002178B0(void* p, void* a);
extern "C" void func_005145D0(void* p, void* a, int b, void* c, f32 f);
extern "C" void func_003448A0(int a, int b, f32 f);
extern "C" void func_002194A0(void* d, void* s, void* a, void* b, int n);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
struct Bs { Bs(void* s, void* a, void* b, int n) { func_002194A0(this, s, a, b, n); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public Bs { public: CSDLIB_RCPtr_CSDLIB_CScene(void* s, void* a, void* b, int n) : Bs(s, a, b, n) {} virtual void v0(); char pad[0x4]; };
extern "C" s32 func_004BEF50(char* self) {
    if (*(u8*)(self + 0x180) == 0) return 0;
    void* s1 = D_00803288[0];
    if (func_002173B0(self + 0x724, s1) == 0) {
        if (func_00217440(self + 0x724, s1, D_00803340) != 0) goto act;
    }
    s1 = D_008032A0[0];
    if (func_002173B0(self + 0x724, s1) != 0) goto next;
    if (func_00217440(self + 0x724, s1, D_00803340) == 0) goto next;
act:
    func_005145D0(self + 0x724, (void*)*(int*)(self + 0x73C), *(int*)(self + 0x174), D_008032A0[0], 0.9f);
    return 1;
next:
    if (func_00217440(self + 0x724, s1, D_00803340)) {
        func_003448A0(*(int*)(self + 0x73C), *(volatile int*)(self + 0x174), 1.0f);
    }
    if (*(u8*)(self + 0x182) == 0) {
        if (func_00217A50(self + 0x724, D_008032B8[0])) {
            void* s = D_008032B8[0];
            func_00217920(self + 0x724, s);
            {
                CSDLIB_RCPtr_CSDLIB_CScene a(self + 0x724, s, D_00803348, 3);
                CSDLIB_RCPtrAbs_Construct2(&a, 0);
            }
            func_002178B0(self + 0x724, D_008032D0[0]);
        }
    }
    return 0;
}
