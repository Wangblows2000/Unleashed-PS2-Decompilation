#include "common.h"
extern "C" char D_007F0E40[];
extern "C" char D_007F0E50[];
extern "C" char D_007F0E60[];
extern "C" char D_007F0E70[];
extern "C" char D_007F0E80[];
extern "C" char D_007EFF18[];
extern "C" void* D_00872F48;
extern "C" char* D_00872C08;
extern "C" s8 D_00872C04;
extern "C" char D_00874500[];
extern "C" char D_00890FB0[];
extern "C" s32 func_001ED7D0(void* p, s32 a, s32 b);
extern "C" void func_00681230(char* d, const char* s);
extern "C" s32 func_00217440(void* p, const char* n, s32 x);
extern "C" void func_002194A0(void* d, void* s, const void* a, const void* b, int n);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
extern "C" void func_003B02B0(void* s);
extern "C" void func_000D0230(void* p);
extern "C" void func_000D02D0(void* p);
extern "C" void func_00539F80(void* obj, void (*d)(void*), void* chain);
extern "C" void func_00217600(void* p, const char* n, f32 f);
struct Bs { Bs(void* s, const void* a, const void* b, int n) { func_002194A0(this, s, a, b, n); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public Bs { public: CSDLIB_RCPtr_CSDLIB_CScene(void* s, const void* a, const void* b, int n) : Bs(s, a, b, n) {} virtual void v0(); char pad[0x4]; };
static inline char* inst() {
    if (D_00872C08 == 0) {
        if (!D_00872C04) {
            func_000D0230(D_00874500);
            func_00539F80(D_00874500, func_000D02D0, D_00890FB0);
            D_00872C04 = 1;
        }
        D_00872C08 = D_00874500;
    }
    return D_00872C08;
}
static inline void setup(char* self) {
    char buf[0x20];
    if (!func_001ED7D0(D_00872F48, 0, 0)) func_00681230(buf, D_007F0E60);
    else func_00681230(buf, D_007F0E70);
    const char* names[3] = { D_007F0E40, D_007F0E50, 0 };
    for (s32 i = 0; names[i]; i++) {
        if (!func_00217440(self + 0x2C0, names[i], 0)) {
            CSDLIB_RCPtr_CSDLIB_CScene a(self + 0x2C0, names[i], buf, 1);
            CSDLIB_RCPtrAbs_Construct2(&a, 0);
            break;
        }
    }
}
static inline bool mode6() { return *(s32*)(inst() + 0x28) == 6; }
static inline void extra(char* self) {
    CSDLIB_RCPtr_CSDLIB_CScene b(self + 0x3EC, D_007F0E80, D_007EFF18, 5);
    CSDLIB_RCPtrAbs_Construct2(&b, 0);
    func_00217600(self + 0x3EC, D_007F0E80, 0.0f);
}
extern "C" void func_003AFEE0(char* self) {
    setup(self);
    func_003B02B0(self);
    s32 m = *(s32*)(inst() + 0x28) == 6;
    if (m) extra(self);
}
