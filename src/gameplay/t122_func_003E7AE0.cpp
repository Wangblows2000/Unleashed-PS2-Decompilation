#include "common.h"
extern "C" char D_007F4EC0[];
extern "C" char D_007F4EB0[];
extern "C" char D_007F4DF0[];
extern "C" char D_007F4960[];
extern "C" char D_007F4A60[];
extern "C" void func_00681230(char* buf, const char* fmt, ...);
extern "C" int func_00217440(void* t, char* s, void* d);
extern "C" void func_002194A0(void* d, void* s, void* a, void* b, int n);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
struct Bs { Bs(void* s, char* n, void* d) { func_002194A0(this, s, n, d, 1); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public Bs { public: CSDLIB_RCPtr_CSDLIB_CScene(void* s, char* n, void* d) : Bs(s, n, d) {} virtual void v0(); char pad[0x4]; };
#define BODY(FMT) \
        func_00681230(buf, FMT, i + 1); \
        if (i == *(u32*)(self + 0x8FC)) { \
            if (func_00217440(self + 0x474, buf, D_007F4960)) { \
                CSDLIB_RCPtr_CSDLIB_CScene a(self + 0x474, buf, D_007F4A60); \
                CSDLIB_RCPtrAbs_Construct2(&a, 0); \
            } \
        } else { \
            CSDLIB_RCPtr_CSDLIB_CScene b(self + 0x474, buf, D_007F4960); \
            CSDLIB_RCPtrAbs_Construct2(&b, 0); \
        }
extern "C" void func_003E7AE0(char* self) {
    char buf[32];
    u32 i;
    switch (*(s32*)(self + 0x194)) {
    case 1:
        for (i = 0; i < 4; i++) { BODY(D_007F4EC0) }
        for (i = 0; i < 4; i++) { BODY(D_007F4EB0) }
        break;
    case 2:
        for (i = 0; i < 8; i++) { BODY(D_007F4DF0) }
        break;
    }
}
