#include "common.h"
extern "C" {
void func_002194A0(void*, void*, const char*, const char*, s32);
extern char D_007CE028[];
}
struct Bs {
    Bs(void* s, const char* a, const char* b, s32 k) { func_002194A0(this, s, a, b, k); }
};
class CSDLIB_RCPtr_CSDLIB_CScene : public Bs {
public:
    CSDLIB_RCPtr_CSDLIB_CScene(void* s, const char* a, const char* b, s32 k) : Bs(s, a, b, k) {}
    virtual void v0(); char pad[0x4];
};
extern "C" void CSDLIB_RCPtrAbs_Construct2(const CSDLIB_RCPtr_CSDLIB_CScene&, s32);
struct Str002B8B90 {
    u32 w;
    char pad[4];
    const char* ptr;
    const char* c_str() const { return (w & 1) ? ptr : (const char*)this + 1; }
};
struct S002B8B90 {
    char pad0[0x10];
    void* scene;
    Str002B8B90 name;
    u16 state;
};
extern "C" s32 func_002B8B90(S002B8B90* s) {
    if (!s->scene) return 4;
    int b = 1;
    switch (s->state) {
    case 0:
        CSDLIB_RCPtrAbs_Construct2(CSDLIB_RCPtr_CSDLIB_CScene(s->scene, s->name.c_str(), D_007CE028, 1), 0);
        do {
            b = 0;
            s->state = 399;
    case 399:;
        } while ((s8)b);
        return 1;
    case 402:
        s->state = 402;
        while ((s8)b) {
            b = 0;
        }
        return 1;
    default:
        s->state = 0;
        return 3;
    }
}
