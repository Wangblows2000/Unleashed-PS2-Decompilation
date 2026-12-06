#include "common.h"
extern "C" char D_007F0580[];
extern "C" char D_007F05A0[];
extern "C" char D_007F09A8[];
extern "C" char D_007F09B8[];
extern "C" char D_007F09C8[];
extern "C" char D_007F09D8[];
extern "C" char D_007F09E8[];
extern "C" char D_007EFED8[];
extern "C" char D_007EFF78[];
extern "C" char D_007EFED0[];
extern "C" char D_007F04C0[];
extern "C" char D_007F0988[];
extern "C" char D_007F0638[];
extern "C" char D_007F0658[];
extern "C" char D_007F03D8[];
extern "C" s32 D_0087F7B0[];
extern "C" void func_002194A0(void* d, void* s, void* a, void* b, int n);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
extern "C" void func_00217920(void* s, void* a);
extern "C" void func_002178B0(void* s, void* a);
struct Bs { Bs(void* s, char* a, char* b) { func_002194A0(this, s, a, b, 1); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public Bs { public: CSDLIB_RCPtr_CSDLIB_CScene(void* s, char* a, char* b) : Bs(s, a, b) {} virtual void v0(); char pad[0x4]; };
extern "C" void func_003ABBB0(char* self) {
    if (D_0087F7B0[0] == 0x58) {
        CSDLIB_RCPtr_CSDLIB_CScene a(*(void**)(self + 0x87C), D_007F0580, D_007EFED8);
        CSDLIB_RCPtrAbs_Construct2(&a, 0);
        CSDLIB_RCPtr_CSDLIB_CScene b(*(void**)(self + 0x87C), D_007F05A0, D_007EFED8);
        CSDLIB_RCPtrAbs_Construct2(&b, 0);
        CSDLIB_RCPtr_CSDLIB_CScene c(*(void**)(self + 0x87C), D_007F09A8, D_007EFED8);
        CSDLIB_RCPtrAbs_Construct2(&c, 0);
        CSDLIB_RCPtr_CSDLIB_CScene d(*(void**)(self + 0x87C), D_007F09B8, D_007EFED8);
        CSDLIB_RCPtrAbs_Construct2(&d, 0);
        CSDLIB_RCPtr_CSDLIB_CScene e(*(void**)(self + 0x87C), D_007F09C8, D_007EFED8);
        CSDLIB_RCPtrAbs_Construct2(&e, 0);
        CSDLIB_RCPtr_CSDLIB_CScene f(*(void**)(self + 0x87C), D_007F09D8, D_007EFED8);
        CSDLIB_RCPtrAbs_Construct2(&f, 0);
        CSDLIB_RCPtr_CSDLIB_CScene g(*(void**)(self + 0x87C), D_007F09E8, D_007EFED8);
        CSDLIB_RCPtrAbs_Construct2(&g, 0);
        func_00217920(*(void**)(self + 0x87C), D_007F0580);
        func_00217920(*(void**)(self + 0x87C), D_007F05A0);
        func_00217920(*(void**)(self + 0x87C), D_007F09A8);
        func_00217920(*(void**)(self + 0x87C), D_007F09B8);
        func_00217920(*(void**)(self + 0x87C), D_007F09C8);
        func_00217920(*(void**)(self + 0x87C), D_007F09D8);
        func_00217920(*(void**)(self + 0x87C), D_007F09E8);
        CSDLIB_RCPtr_CSDLIB_CScene h(*(void**)(self + 0x87C), D_007EFF78, D_007EFED0);
        CSDLIB_RCPtrAbs_Construct2(&h, 0);
        func_002178B0(*(void**)(self + 0x87C), D_007EFF78);
        func_002178B0(*(void**)(self + 0x86C), D_007F04C0);
        func_002178B0(*(void**)(self + 0x86C), D_007F0988);
        func_002178B0(*(void**)(self + 0x86C), D_007F0638);
        func_002178B0(*(void**)(self + 0x86C), D_007F0658);
    } else if (D_0087F7B0[0] == 0x2E) {
        CSDLIB_RCPtr_CSDLIB_CScene i(*(void**)(self + 0x87C), D_007F03D8, D_007EFED8);
        CSDLIB_RCPtrAbs_Construct2(&i, 0);
        func_00217920(*(void**)(self + 0x87C), D_007F03D8);
        func_002178B0(*(void**)(self + 0x86C), D_007F04C0);
        func_002178B0(*(void**)(self + 0x86C), D_007F0988);
        func_002178B0(*(void**)(self + 0x86C), D_007F0638);
        func_002178B0(*(void**)(self + 0x86C), D_007F0658);
    }
}
