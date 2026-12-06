#include "common.h"
extern "C" char D_007F07B0[];
extern "C" char D_007EFED0[];
extern "C" char D_007F0678[];
extern "C" char D_007EFEE8[];
extern "C" char D_007F06F0[];
extern "C" char D_007F06E0[];
extern "C" char D_007F04C0[];
extern "C" char D_007F0988[];
extern "C" void func_002194A0(void* d, void* s, void* a, void* b, int n);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
extern "C" void func_003AB130(void* p);
extern "C" void func_002178B0(void* p, void* s);
struct Bs { Bs(void* s, void* a, void* b) { func_002194A0(this, s, a, b, 1); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public Bs { public: CSDLIB_RCPtr_CSDLIB_CScene(void* s, void* a, void* b) : Bs(s, a, b) {} virtual void v0(); char pad[0x4]; };
static inline void rel(const CSDLIB_RCPtr_CSDLIB_CScene& c) { CSDLIB_RCPtrAbs_Construct2((void*)&c, 0); }
extern "C" void func_003ABAA0(char* s) {
    char* o = *(char**)(s + 0x50);
    rel(CSDLIB_RCPtr_CSDLIB_CScene(*(void**)(o + 0x86C), D_007F07B0, D_007EFED0));
    func_003AB130(o);
    CSDLIB_RCPtr_CSDLIB_CScene b(*(void**)(*(char**)(s + 0x50) + 0x86C), D_007F0678, D_007EFEE8);
    CSDLIB_RCPtrAbs_Construct2(&b, 0);
    o = *(char**)(s + 0x50);
    func_002178B0(*(void**)(o + 0x86C), D_007F0678);
    func_002178B0(*(void**)(o + 0x86C), D_007F06F0);
    func_002178B0(*(void**)(o + 0x86C), D_007F06E0);
    func_002178B0(*(void**)(o + 0x86C), D_007F04C0);
    func_002178B0(*(void**)(o + 0x86C), D_007F0988);
    *(u8*)(*(char**)(s + 0x50) + 0xA45) = 0;
}
