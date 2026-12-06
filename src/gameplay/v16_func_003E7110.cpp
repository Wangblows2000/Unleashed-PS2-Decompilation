#include "common.h"
extern "C" {
extern char D_007F4EF8[];
extern char D_007F4ED0[];
extern char D_007F4F18[];
extern char D_007F4A50[];
extern char D_007F4A60[];
extern char D_007F4960[];
extern char D_007F4EC0[];
extern char D_007F4DF0[];
s32 func_00681230(char*, const char*, ...);
s32 func_00217530(void*, const char*, const char*);
void func_002194A0(void* d, void* s, const char* a, const char* b, s32 n);
void CSDLIB_RCPtrAbs_Construct2(void* p, s32 f);
}
struct Bs { Bs(void* s, const char* a, const char* b) { func_002194A0(this, s, a, b, 1); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public Bs {
public:
    CSDLIB_RCPtr_CSDLIB_CScene(void* s, const char* a, const char* b) : Bs(s, a, b) {}
    virtual void v0();
    char pad[0x4];
};
static inline void Run(const CSDLIB_RCPtr_CSDLIB_CScene& a) { CSDLIB_RCPtrAbs_Construct2((void*)&a, 0); }
extern "C" void func_003E7110(u8* s) {
    {
    const char* tab[4] = {D_007F4EF8, D_007F4ED0, D_007F4F18, 0};
    char buf[0x20];
    u32 i;
    s32 j;
    for (i = 0; i < 4; i++) {
        func_00681230(buf, D_007F4EC0, i + 1);
        for (j = 0; tab[j]; j++) {
            if (func_00217530(s + 0x474, buf, tab[j])) {
                if (i == *(u32*)(s + 0x8FC)) {
                    Run(CSDLIB_RCPtr_CSDLIB_CScene(s + 0x474, buf, D_007F4A60));
                } else {
                    Run(CSDLIB_RCPtr_CSDLIB_CScene(s + 0x474, buf, D_007F4960));
                }
            }
        }
    }
    for (i = 0; i < 8; i++) {
        func_00681230(buf, D_007F4DF0, i + 1);
        for (j = 0; tab[j]; j++) {
            if (func_00217530(s + 0x474, buf, tab[j])) {
                if (i == *(u32*)(s + 0x8FC)) {
                    Run(CSDLIB_RCPtr_CSDLIB_CScene(s + 0x474, buf, D_007F4A60));
                } else {
                    Run(CSDLIB_RCPtr_CSDLIB_CScene(s + 0x474, buf, D_007F4960));
                }
            }
        }
    }
    }
    {
    const char* tab2[3] = {D_007F4A50, D_007F4A60, 0};
    char buf2[0x20];
    u32 k;
    s32 m;
    for (k = 0; k < 4; k++) {
        func_00681230(buf2, D_007F4EC0, k + 1);
        for (m = 0; tab2[m]; m++) {
            if (func_00217530(s + 0x474, buf2, tab2[m])) {
                Run(CSDLIB_RCPtr_CSDLIB_CScene(s + 0x474, buf2, tab2[0]));
            }
        }
    }
    for (k = 0; k < 8; k++) {
        func_00681230(buf2, D_007F4DF0, k + 1);
        for (m = 0; tab2[m]; m++) {
            if (func_00217530(s + 0x474, buf2, tab2[m])) {
                Run(CSDLIB_RCPtr_CSDLIB_CScene(s + 0x474, buf2, tab2[0]));
            }
        }
    }
    }
}
