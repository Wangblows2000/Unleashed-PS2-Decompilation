#include "common.h"
struct Str {
    u32 f; char pad[4]; const char* p;
    const char* c_str() const { return (f & 1) ? p : (const char*)this + 1; }
};
struct S { char pad[0x10]; void* h; Str name; u16 state; };
extern "C" char D_007F8680[];
extern "C" void func_002194A0(void* d, void* h, const char* n, void* x, s32 k);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* p, s32 f);
struct Bs { Bs(void* h, const char* n) { func_002194A0(this, h, n, D_007F8680, 3); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public Bs { public: CSDLIB_RCPtr_CSDLIB_CScene(void* h, const char* n) : Bs(h, n) {} virtual void v0(); char pad[0x4]; };
extern "C" s32 func_004217F0(S* s) {
    if (s->h == 0) return 4;
    s8 b = 1;
    switch (s->state) {
    case 0:
        {
            CSDLIB_RCPtr_CSDLIB_CScene a(s->h, s->name.c_str());
            CSDLIB_RCPtrAbs_Construct2(&a, 0);
        }
        do {
            b = 0;
            s->state = 0x21B;
    case 0x21B:;
        } while ((s32)b != 0);
        return 1;
    default:
        s->state = 0;
        return 3;
    }
}
