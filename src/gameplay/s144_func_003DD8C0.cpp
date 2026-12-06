#include "common.h"
extern "C" u8 D_007F48F0[];
extern "C" u8 D_007F4960[];
extern "C" u8 D_007F4980[];
extern f32 D_00871EF0;
extern f32 D_00871EF4;
extern "C" void func_00681230(void*, void*, void*, int);
extern "C" int func_002173B0(void*, void*);
extern "C" int func_00217440(void*, void*, void*);
extern "C" void func_002194A0(void* d, void* s, void* a, void* b, int n);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
struct Bs { Bs(void* s, void* b, void* n) { func_002194A0(this, s, b, n, 1); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public Bs { public: CSDLIB_RCPtr_CSDLIB_CScene(void* s, void* b, void* n) : Bs(s, b, n) {} virtual void v0(); char pad[0x4]; };
extern "C" void func_003DD8C0(char* self, void* name) {
    unsigned i = 0;
    f32 tbl[2]; tbl[0] = D_00871EF0; tbl[1] = D_00871EF4;
    do {
        char buf[0x20];
        func_00681230(buf, D_007F48F0, name, i + 1);
        if (func_002173B0(self + 0x4FC, buf)) {
            if (func_00217440(self + 0x4FC, buf, D_007F4960)) {
                CSDLIB_RCPtr_CSDLIB_CScene a(self + 0x4FC, buf, D_007F4960);
                CSDLIB_RCPtrAbs_Construct2(&a, 0);
            }
            for (unsigned j = 0; j < 2; j++) {
                if (func_00217440(self + 0x4FC, buf, ((void**)tbl)[j])) {
                    CSDLIB_RCPtr_CSDLIB_CScene a(self + 0x4FC, buf, D_007F4960);
                    CSDLIB_RCPtrAbs_Construct2(&a, 0);
                }
            }
            if (func_00217440(self + 0x4FC, buf, D_007F4980)) {
                CSDLIB_RCPtr_CSDLIB_CScene a(self + 0x4FC, buf, D_007F4960);
                CSDLIB_RCPtrAbs_Construct2(&a, 0);
            }
        }
    } while (++i < 4);
}
