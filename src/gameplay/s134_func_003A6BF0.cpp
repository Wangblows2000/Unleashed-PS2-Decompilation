#include "common.h"
extern "C" char D_007F0700[];
extern "C" char D_007F0720[];
extern "C" char D_007EFED8[];
extern u32 D_00872F48;
extern f32 D_008708D8;
extern "C" int func_001ED7D0(u32 a, int b, int c);
extern "C" void func_00681230(void* d, void* f, u32 a, u32 b, u32 c);
extern "C" void func_00218D20(void* a, void* b, void* c, void* d);
extern "C" void func_00217920(void* a, void* b);
extern "C" void func_002194A0(void* d, void* s, void* a, void* b, int n);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
extern "C" void func_00445780(void* a);
struct Bt { Bt(void* s, void* a2, void* a3) { func_002194A0(this, s, a2, a3, 1); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public Bt { public: CSDLIB_RCPtr_CSDLIB_CScene(void* s, void* a2, void* a3) : Bt(s, a2, a3) {} virtual void v0(); char pad[4]; };
struct Buf { char b[0x28]; };
extern "C" void func_003A6BF0(char* self, f32 t) {
    if (func_001ED7D0(D_00872F48, 0, 0) == 1) return;
    if (!(t <= 3600.0f)) t = D_008708D8;
    u32 s = (u32)t;
    u32 m = (u32)(t / 60.0f);
    u32 ms = (u32)((t - (f32)s) * 1000.0f);
    Buf buf;
    func_00681230(&buf, D_007F0700, m % 60, s % 60, ms);
    char* o = *(char**)(self + 0x50);
    func_00218D20(*(void**)(o + 0x870), D_007F0720, D_007F0720, &buf);
    o = *(char**)(self + 0x50);
    func_00217920(*(void**)(o + 0x870), D_007F0720);
    o = *(char**)(self + 0x50);
    CSDLIB_RCPtr_CSDLIB_CScene c(*(void**)(o + 0x870), D_007F0720, D_007EFED8); CSDLIB_RCPtrAbs_Construct2(&c, 0);
    func_00445780(*(void**)(self + 0x50));
}
