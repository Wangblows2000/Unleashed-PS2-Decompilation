#include "common.h"
extern "C" char D_007F8680[];
extern "C" char D_007F8688[];
extern "C" char D_007F8690[];
extern "C" char D_007F8670[];
extern "C" s32 func_00217530(void* a, const char* b, const char* c);
extern "C" void func_002194A0(void* d, void* a, const char* b, const char* c, int n);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
struct Bs { Bs(void* a, const char* b, const char* c) { func_002194A0(this, a, b, c, 3); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public Bs { public: CSDLIB_RCPtr_CSDLIB_CScene(void* a, const char* b, const char* c) : Bs(a, b, c) {} virtual void v0(); char pad[0x4]; };
struct Str { u32 w; u32 pad; char* p; };
static inline const char* cs(Str* s) { return (s->w & 1) ? s->p : (char*)s + 1; }
struct O { char pad[0x10]; void* f10; Str s14; };
extern "C" void func_00420FA0(O* s) {
    const char* a[3] = { D_007F8680, D_007F8688, 0 };
    const char* b[3] = { D_007F8690, D_007F8670, 0 };
    s32 i;
    for (i = 0; a[i]; i++) {
        if (func_00217530(s->f10, cs(&s->s14), a[i])) {
            CSDLIB_RCPtr_CSDLIB_CScene t(s->f10, cs(&s->s14), a[0]);
            CSDLIB_RCPtrAbs_Construct2(&t, 0);
        }
    }
    for (i = 0; b[i]; i++) {
        if (func_00217530(s->f10, cs(&s->s14), b[i])) {
            CSDLIB_RCPtr_CSDLIB_CScene t(s->f10, cs(&s->s14), b[0]);
            CSDLIB_RCPtrAbs_Construct2(&t, 0);
        }
    }
}
