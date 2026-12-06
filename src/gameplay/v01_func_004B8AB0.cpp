#include "common.h"
struct W19B { u32 d[4]; };
struct Mgr { char pad[8]; void* x8; char padC[0x14]; };
struct Self {
    char pad0[0x1CC]; char x1CC[0x118]; char x2E4[0x334]; u8 x618; u8 x619; char pad61A[3]; u8 x61D; u8 x61E;
    char pad61F[0x35]; f32 x654; char pad658[4]; s32 x65C; char pad660[0x14]; s16 x674; s16 x676;
};
extern Mgr D_00874A00;
extern W19B D_00898410;
extern Mgr* D_00873264;
extern s8 D_00872C2C;
extern "C" char D_00803160[];
extern "C" char D_00802DA0[];
extern "C" char D_00802D70[];
extern "C" char D_00803000[];
extern "C" char D_00803010[];
extern "C" void func_002C2510(Mgr*);
extern "C" void func_002C2570();
extern "C" void func_00539F80(Mgr* m, void (*d)(), W19B* b);
extern "C" s32 func_002C1900(void*);
extern "C" s32 func_004B8D90(Self*);
extern "C" s32 func_00217440(void*, char*, char*);
extern "C" s32 func_00217A50(void*, char*);
extern "C" void func_00217920(void*, char*);
extern "C" void func_002194A0(void* d, void* s, char* a, char* b, s32 n);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* p, s32 f);
struct Bs { Bs(void* s, char* a, char* b) { func_002194A0(this, s, a, b, 1); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public Bs { public: CSDLIB_RCPtr_CSDLIB_CScene(void* s, char* a, char* b) : Bs(s, a, b) {} virtual void v0(); char pad[0x4]; };
inline Mgr* GetMgr() {
    if (!D_00873264) {
        if (!D_00872C2C) {
            func_002C2510(&D_00874A00);
            func_00539F80(&D_00874A00, func_002C2570, &D_00898410);
            D_00872C2C = 1;
        }
        D_00873264 = &D_00874A00;
    }
    return D_00873264;
}
inline bool Eq(f32 a, f32 b) { return a == b; }
inline bool Idle(Self* s) {
    if (!s->x618 && !s->x619 && Eq(s->x654, 0.0f)) return true;
    return false;
}
extern "C" void func_004B8AB0(Self* s) {
    s->x61E = s->x61D;
    s->x61D = func_002C1900(GetMgr()->x8) != 0;
    if (s->x61E && !s->x61D) {
        if (Idle(s)) {
            if (!func_004B8D90(s)) {
                if (s->x674 < 0 && s->x676 < 0) {
                    if (!func_00217440(s->x2E4, D_00803160, D_00802DA0)) {
                        if (func_00217A50(s->x1CC, D_00803000)) {
                            func_00217920(s->x1CC, D_00803000);
                            {
                                CSDLIB_RCPtr_CSDLIB_CScene a(s->x1CC, D_00803000, D_00802D70);
                                CSDLIB_RCPtrAbs_Construct2(&a, 0);
                            }
                            func_00217920(s->x1CC, D_00803010);
                            s->x65C = 0;
                        }
                    }
                }
            }
            if (!func_00217440(s->x2E4, D_00803160, D_00802DA0)) {
                CSDLIB_RCPtr_CSDLIB_CScene b(s->x2E4, D_00803160, D_00802DA0);
                CSDLIB_RCPtrAbs_Construct2(&b, 0);
            }
        }
    } else if (!s->x61E && s->x61D) {
        if (!func_004B8D90(s)) {
            {
                CSDLIB_RCPtr_CSDLIB_CScene c(s->x2E4, D_00803160, D_00802D70);
                CSDLIB_RCPtrAbs_Construct2(&c, 0);
            }
            if (func_00217A50(s->x1CC, D_00803000)) {
                func_00217920(s->x1CC, D_00803000);
                {
                    CSDLIB_RCPtr_CSDLIB_CScene d(s->x1CC, D_00803000, D_00802D70);
                    CSDLIB_RCPtrAbs_Construct2(&d, 0);
                }
                func_00217920(s->x1CC, D_00803010);
                s->x65C = 0;
            }
        }
    }
}
