#include "common.h"
extern "C" char D_007F0678[];
extern "C" char D_007F06F0[];
extern "C" char D_007F06E0[];
extern "C" char D_007F04C0[];
extern "C" char D_007F0988[];
extern "C" char D_007F0638[];
extern "C" char D_007F0658[];
extern "C" char D_007EFED8[];
extern "C" void func_00217920(void* s, void* a);
extern "C" void func_003AAE40(void* self, void* p);
extern "C" void func_002194A0(void* d, void* s, void* a, void* b, int n);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
struct Bs { Bs(void* s, void* a, void* b) { func_002194A0(this, s, a, b, 1); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public Bs { public: CSDLIB_RCPtr_CSDLIB_CScene(void* s, void* a, void* b) : Bs(s, a, b) {} virtual void v0(); char pad[0x4]; };
extern "C" void func_003AB960(char* self) {
    char* o = *(char**)(self + 0x50);
    func_00217920(*(void**)(o + 0x86C), D_007F0678);
    func_00217920(*(void**)(o + 0x86C), D_007F06F0);
    func_00217920(*(void**)(o + 0x86C), D_007F06E0);
    func_00217920(*(void**)(o + 0x86C), D_007F04C0);
    func_00217920(*(void**)(o + 0x86C), D_007F0988);
    func_003AAE40(*(char**)(self + 0x50), D_007EFED8);
    func_00217920(*(void**)(*(char**)(self + 0x50) + 0x86C), D_007F0638);
    func_00217920(*(void**)(*(char**)(self + 0x50) + 0x86C), D_007F0658);
    { CSDLIB_RCPtr_CSDLIB_CScene a(*(void**)(*(char**)(self + 0x50) + 0x86C), D_007F0638, D_007EFED8); CSDLIB_RCPtrAbs_Construct2(&a, 0); }
    { CSDLIB_RCPtr_CSDLIB_CScene a(*(void**)(*(char**)(self + 0x50) + 0x86C), D_007F0658, D_007EFED8); CSDLIB_RCPtrAbs_Construct2(&a, 0); }
    *(u8*)(*(char**)(self + 0x50) + 0xA45) = 1;
}
