#include "common.h"
extern "C" char D_007F1AE0[], D_007F1AD0[], D_007F18D0[], D_007F1970[], D_007F1880[], D_007F1968[];
extern f32 D_00871CEC;
extern "C" int func_00217440(void*, char*, char*);
extern "C" int func_002173B0(void*, char*);
extern "C" int func_00217530(void*, char*, char*);
extern "C" f32 func_00218290(void*, char*);
extern "C" f32 func_002181F0(void*, char*);
extern "C" void func_00343AC0(void*, f32);
extern "C" void func_002194A0(void* d, void* s, void* a, void* b, int n);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
extern "C" void func_003B94B0(void*);
extern "C" void PauseMenu_ConfirmSelection(void*);
struct Bs { Bs(void* s, void* a, void* b) { func_002194A0(this, s, a, b, 1); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public Bs { public: CSDLIB_RCPtr_CSDLIB_CScene(void* s, void* a, void* b) : Bs(s, a, b) {} virtual void v0(); char pad[0x4]; };
extern "C" void PauseMenu_UpdateControlInfoSelection(char* self) {
    char* a[3] = {D_007F1AE0, D_007F1AD0, 0};
    for (int i = 0; a[i]; i++) {
        if (func_00217440(self + 0x3A8, a[i], D_007F18D0)) {
            f32 f20 = func_00218290(self + 0x3A8, a[i]);
            f32 f0 = func_002181F0(self + 0x3A8, a[i]);
            f32 f2 = f0 - D_00871CEC;
            if (f20 > 0.0f && f2 > 0.0f) {
                f32 r = f2 / (f20 - D_00871CEC);
                if (r > 1.0f) r = 1.0f;
                func_00343AC0(*(void**)(self + 0x588), r);
            } else {
                func_00343AC0(*(void**)(self + 0x588), 0.0f);
            }
            if (func_002173B0(self + 0x3A8, a[i])) {
                if (i == *(int*)(self + 0xD24)) {
                    CSDLIB_RCPtr_CSDLIB_CScene t(self + 0x3A8, a[i], D_007F1970);
                    CSDLIB_RCPtrAbs_Construct2(&t, 0);
                } else {
                    CSDLIB_RCPtr_CSDLIB_CScene t(self + 0x3A8, a[i], D_007F1880);
                    CSDLIB_RCPtrAbs_Construct2(&t, 0);
                }
                func_00343AC0(*(void**)(self + 0x588), 1.0f);
            }
        }
        if (i == *(int*)(self + 0xD24)) {
            if (func_00217530(self + 0x3A8, a[i], D_007F1968)) {
                if (*(int*)(self + 0xD24)) func_003B94B0(self);
                else PauseMenu_ConfirmSelection(self);
            }
        }
    }
}
/* PauseMenu_UpdateControlInfoSelection was func_003B9C30 (address 0x003B9C30); evidence: analysis/naming/names.csv */
