#include "common.h"
extern "C" char D_007D5050[];
extern "C" char D_007D4FB0[];
extern "C" char D_007D4FB8[];
extern "C" char D_0087F7B0[];
extern "C" u8 D_00874A00[];
extern "C" u8 D_008869B0[];
struct SndMgr { u8 u0; u8 pad[3]; void* u4; };
extern "C" SndMgr* D_00873264;
extern "C" s8 D_00872C2C;
extern "C" void func_002194A0(void* d, void* s, void* a, void* b, int n);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
extern "C" void func_003352D0(void);
extern "C" void func_00335460(char* s);
extern "C" void func_003357C0(char* s);
extern "C" s32 func_002173B0(void* p, const char* a);
extern "C" s32 func_00217440(void* p, const char* a, const char* b);
extern "C" void func_002C5C30(s32 a, s32 b, s32 c, s32 d);
extern "C" s32 func_0010D300(void* p);
extern "C" void func_002C2510(void* p);
extern "C" void func_002C2570(void* p, s32 f);
extern "C" void func_00539F80(void* obj, void* dtor, void* chain);
extern "C" void func_002C5000(void* p, s32 a, s32 id, s32 b);
struct Bs { Bs(void* s) { func_002194A0(this, s, D_007D5050, D_007D4FB8, 1); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public Bs { public: CSDLIB_RCPtr_CSDLIB_CScene(void* s) : Bs(s) {} virtual void v0(); char pad[0x4]; };
static inline SndMgr* GetSnd() {
    if (!D_00873264) {
        if (!D_00872C2C) {
            func_002C2510(D_00874A00);
            func_00539F80(D_00874A00, (void*)func_002C2570, D_008869B0);
            D_00872C2C = 1;
        }
        D_00873264 = (SndMgr*)D_00874A00;
    }
    return D_00873264;
}
static inline bool ready(char* self) {
    if (func_0010D300(D_0087F7B0)) {
        if (*(s32*)(self + 0x124) < 4) return false;
    } else {
        if (*(s32*)(self + 0x124) < 4) return false;
        if (*(s32*)(self + 0x128) < 4) return false;
        if (*(s32*)(self + 0x12C) < 4) return false;
    }
    return true;
}
extern "C" void func_00337490(char* self) {
    func_003352D0();
    func_00335460(self);
    func_003357C0(self);
    if (func_002173B0(self + 0x1A4, D_007D5050) && func_00217440(self + 0x1A4, D_007D5050, D_007D4FB0)) {
        CSDLIB_RCPtr_CSDLIB_CScene a(self + 0x1A4);
        CSDLIB_RCPtrAbs_Construct2(&a, 0);
        func_002C5C30(0x1303A9, 0x10, 1, 0);
    }
    if (ready(self)) {
        s32 id = *(s32*)(self + 0x70);
        SndMgr* m = GetSnd();
        if (m && m->u0 && m->u4) func_002C5000(m->u4, id, -1, -1);
        s32* p = (s32*)(self + 0x80);
        if (*p >= 0) (*p)++;
    }
}
