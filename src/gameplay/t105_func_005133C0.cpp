#include "common.h"
extern "C" void func_002194A0(void* d, void* s, const char* a, const char* b, int n);
struct Bs { Bs(void* s, const char* a, const char* b, int n) { func_002194A0(this, s, a, b, n); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public Bs {
public:
    CSDLIB_RCPtr_CSDLIB_CScene(void* s, const char* a, const char* b, int n) : Bs(s, a, b, n) {}
    virtual void v0();
    char pad[0x4];
};
extern "C" void CSDLIB_RCPtrAbs_Construct2(const CSDLIB_RCPtr_CSDLIB_CScene& p, int f);
extern "C" char D_00816580[];
extern "C" char D_00816730[];
extern "C" char D_00816728[];
extern "C" char D_008166D8[];
extern "C" s32 func_00217530(void* l, const char* a, const char* b);
extern "C" s32 func_00217440(void* l, const char* a, const char* b);
struct Self { char p0[0x6B0]; char l[4]; };
extern "C" void func_005133C0(Self* self, const char** names, u8 n, u8 sel) {
    for (u32 i = 0; i < n; i++) {
        const char** e = &names[i];
        if (func_00217530(self->l, *e, D_00816580)) CSDLIB_RCPtrAbs_Construct2(CSDLIB_RCPtr_CSDLIB_CScene(self->l, *e, D_00816730, 3), 0);
        if (func_00217440(self->l, *e, D_00816730)) {
            if (i == sel) CSDLIB_RCPtrAbs_Construct2(CSDLIB_RCPtr_CSDLIB_CScene(self->l, *e, D_00816728, 1), 0);
        }
        if (func_00217530(self->l, *e, D_00816728)) {
            if (i != sel) CSDLIB_RCPtrAbs_Construct2(CSDLIB_RCPtr_CSDLIB_CScene(self->l, *e, D_00816730, 1), 0);
        }
        if (func_00217530(self->l, *e, D_008166D8)) CSDLIB_RCPtrAbs_Construct2(CSDLIB_RCPtr_CSDLIB_CScene(self->l, *e, D_00816730, 3), 0);
    }
}
