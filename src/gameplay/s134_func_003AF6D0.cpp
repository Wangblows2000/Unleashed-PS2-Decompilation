#include "common.h"
extern "C" char D_007F0700[];
extern "C" char D_007F0720[];
extern "C" char D_007F0E10[];
extern "C" char D_007EFED8[];
extern "C" int func_00216E60(void* a);
extern "C" void func_00681230(void* d, void* f, u32 a, u32 b, u32 c);
extern "C" void func_00218D20(void* a, void* b, void* c, void* d);
extern "C" void func_00217920(void* a, void* b);
extern "C" void func_002194A0(void* d, void* s, void* a, void* b, int n);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
struct Bt { Bt(void* s, void* a2, void* a3) { func_002194A0(this, s, a2, a3, 1); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public Bt { public: CSDLIB_RCPtr_CSDLIB_CScene(void* s, void* a2, void* a3) : Bt(s, a2, a3) {} virtual void v0(); char pad[4]; };
struct Buf { char b[0x28]; };
extern "C" void func_003AF6D0(char* self, f32 t) {
    char* o = *(char**)(self + 0x50);
    if (*(void**)(o + 0x86C)) {
        if (func_00216E60(*(void**)(o + 0x86C))) {
            o = *(char**)(self + 0x50);
            { CSDLIB_RCPtr_CSDLIB_CScene c(*(void**)(o + 0x86C), D_007F0E10, D_007EFED8); CSDLIB_RCPtrAbs_Construct2(&c, 0); }
            o = *(char**)(self + 0x50);
            func_00217920(*(void**)(o + 0x86C), D_007F0E10);
            u32 s = (u32)t;
            u32 m = (u32)(t / 60.0f);
            u32 ms = (u32)((t - (f32)s) * 1000.0f);
            Buf buf;
            func_00681230(&buf, D_007F0700, m % 60, s % 60, ms);
            o = *(char**)(self + 0x50);
            func_00218D20(*(void**)(o + 0x86C), D_007F0E10, D_007F0720, &buf);
        }
    }
}
