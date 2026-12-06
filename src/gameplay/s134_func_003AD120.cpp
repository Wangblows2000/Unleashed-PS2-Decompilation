#include "common.h"
extern "C" char D_007F0A90[];
extern "C" char D_007F0A58[];
extern "C" char D_007F0A68[];
extern "C" char D_007F0A78[];
extern "C" char D_007F0A88[];
extern "C" char D_007EFED8[];
extern "C" char D_00874A00[];
extern "C" char D_00890F70[];
extern s8 D_00872C2C;
extern char* D_00873264;
extern u32 D_0087307C;
extern "C" void func_002194A0(void* d, void* s, void* a, void* b, int n);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
extern "C" void func_00217920(void* a, void* b);
extern "C" void func_002C2570();
extern "C" void func_002C2510(void* a);
extern "C" void func_00539F80(void* a, void* b, void* c);
extern "C" void func_002C2320(void* a);
extern "C" void func_002167F0(u32 a, f32 f);
struct Bt { Bt(void* s, void* a2, void* a3, int n) { func_002194A0(this, s, a2, a3, n); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public Bt { public: CSDLIB_RCPtr_CSDLIB_CScene(void* s, void* a2, void* a3, int n) : Bt(s, a2, a3, n) {} virtual void v0(); char pad[4]; };
static inline char* getS() {
    if (!D_00873264) {
        if (!D_00872C2C) {
            func_002C2510(D_00874A00);
            func_00539F80(D_00874A00, (void*)func_002C2570, D_00890F70);
            D_00872C2C = 1;
        }
        D_00873264 = D_00874A00;
    }
    return D_00873264;
}
extern "C" void func_003AD120(char* self) {
    char* arr[5] = {D_007F0A58, D_007F0A68, D_007F0A78, D_007F0A88, 0};
    int i = 0;
    char* s2;
    goto test;
body:
    {
        { CSDLIB_RCPtr_CSDLIB_CScene c(self + 0x628, (void*)s2, D_007EFED8, 1); CSDLIB_RCPtrAbs_Construct2(&c, 0); }
        func_00217920(self + 0x628, (void*)s2);
    }
    i++;
test:
    s2 = (char*)arr[i];
    if (s2) goto body;
    { CSDLIB_RCPtr_CSDLIB_CScene c(self + 0x5E4, D_007F0A90, D_007EFED8, 1); CSDLIB_RCPtrAbs_Construct2(&c, 0); }
    func_00217920(self + 0x5E4, D_007F0A90);
    char* p = getS();
    if (*(void**)(p + 8)) {
        func_002C2320(*(void**)(getS() + 8));
    }
    func_002167F0(D_0087307C, 0.0f);
}
