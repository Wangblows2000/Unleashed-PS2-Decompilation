#include "common.h"
extern "C" char D_007D4FB0[];
extern "C" int D_0087F7B0[6];
struct CD_000D2760 {
    u32 w0;
    s32 n;
    char* p;
    CD_000D2760(const CD_000D2760&);
    ~CD_000D2760();
    const char* c_str() { return (w0 & 1) ? p : (char*)this + 1; }
};
struct O_00334A30 {
    char p0[0x8C];
    f32 f8C;
    char p90[0xB0 - 0x90];
    f32 fB0;
    char pB4[0x124 - 0xB4];
    s32 n124;
    char p128[0x1A4 - 0x128];
    char m1A4[4];
};
extern "C" f32 func_00332690(O_00334A30* s);
extern "C" CD_000D2760 func_00332B70(O_00334A30* self, s32 i);
extern "C" void func_00217920(void* a, const char* s);
extern "C" void func_002194A0(void* d, void* s, const char* a, const char* b, int n);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
extern "C" void func_002C5C30(s32 a, s32 b, s32 c, s32 d);
struct Bs { Bs(void* s, const char* t, const char* u) { func_002194A0(this, s, t, u, 1); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public Bs { public: CSDLIB_RCPtr_CSDLIB_CScene(void* s, const char* t, const char* u) : Bs(s, t, u) {} virtual void v0(); char pad[0x4]; };
inline bool due00334A30(O_00334A30* s, f32 v) {
    if (v <= 0.0f) return true;
    if (func_00332690(s) < v) return true;
    return false;
}
extern "C" void func_00334A30(O_00334A30* s) {
    f32 v;
    if (D_0087F7B0[5] == 0) {
        v = s->fB0;
    } else {
        v = s->f8C;
    }
    if (due00334A30(s, v)) {
        CD_000D2760 name(func_00332B70(s, 0));
        func_00217920(s->m1A4, name.c_str());
        CSDLIB_RCPtr_CSDLIB_CScene l(s->m1A4, name.c_str(), D_007D4FB0);
        CSDLIB_RCPtrAbs_Construct2(&l, 0);
        func_002C5C30(0x1503A9, 0x10, 1, 0);
    }
    s32* c = &s->n124;
    if (s->n124 >= 0) {
        *c = s->n124 + 1;
    }
}
