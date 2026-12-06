#include "common.h"
struct Mgr1 { u8 on; u8 pad[3]; void* impl; };
extern "C" {
extern Mgr1* D_00873264;
extern s8 D_00874458;
extern u8 D_009A0070[];
extern u8 D_009A02F0[];
extern void* D_00873234;
extern s8 D_00874464;
extern u8 D_009A02A0[];
extern u8 D_009A0300[];
extern u8 D_0086F4E0[];
extern u8 D_0086F510[];
extern s32 D_0087447C;
extern u8 D_00874478;
extern u8 D_009A02D0[];
void func_002C2510(void* p);
void func_002C2570(void* p, s32 f);
void func_00539F80(void* obj, void* dtor, void* chain);
void func_002C5000(void* m, s32 id, s32 a, s32 b);
void func_002AF3C0(void* p);
void func_002AF400(void* p, s32 f);
void func_002AFBD0(void* m, s32 id);
void func_00995480(void*);
void EnemyShotBase_Destruct(void*, int);
void func_000D6BF0(void*);
}
static inline Mgr1* GetMgr1() {
    if (!D_00873264) {
        if (!D_00874458) {
            func_002C2510(D_009A0070);
            func_00539F80(D_009A0070, (void*)func_002C2570, D_009A02F0);
            D_00874458 = 1;
        }
        D_00873264 = (Mgr1*)D_009A0070;
    }
    return D_00873264;
}
static inline void* Mgr2() {
    if (!D_00873234) {
        if (!D_00874464) {
            func_002AF3C0(D_009A02A0);
            func_00539F80(D_009A02A0, (void*)func_002AF400, D_009A0300);
            D_00874464 = 1;
        }
        D_00873234 = D_009A02A0;
    }
    return D_00873234;
}
struct RC { virtual ~RC() {} u16 unk4; s16 unk6; };
class CVector_GAIA_2ND { public: f32 x, y, z; virtual ~CVector_GAIA_2ND() {} };
struct H { char p[0xEE8]; s32 h[2]; };
struct M { char pad[0x10]; CVector_GAIA_2ND a, b, c; };
extern "C" void* CDarkGaiaSecondBall_Destruct_GAIA_2ND(char* t, s16 flag) {
    if (t) {
        *(void**)(t + 0x1C) = D_0086F4E0;
        *(void**)(t + 0x48) = D_0086F510;
        s32 id = *(s32*)(t + 0xEF4);
        if (id != -1) {
            Mgr1* m = GetMgr1();
            if (m && m->on && m->impl) func_002C5000(m->impl, id, 0xA26AE, -1);
            *(s32*)(t + 0xEF4) = -1;
        }
        for (u32 i = 0; i < 2; i++) {
            s32* h = &((H*)t)->h[i];
            if (*h != -1) {
                func_002AFBD0(Mgr2(), *h);
                *h = -1;
            }
        }
        if (*(RC**)(t + 0xE74)) {
            RC* p = *(RC**)(t + 0xE74);
            if (p->unk4 != 0) {
                if (--p->unk6 == 0) delete p;
            }
            *(RC**)(t + 0xE74) = 0;
        }
        if (*(u8*)(t + 0xEFA)) {
            if (D_0087447C > 0) {
                if (--D_0087447C == 0) {
                    func_00995480(D_009A02D0);
                    D_00874478 = 0;
                }
                *(u8*)(t + 0xEFA) = 0;
            }
        }
        ((M*)(t + 0xE80))->~M();
        EnemyShotBase_Destruct(t, 0);
        if (flag > 0) func_000D6BF0(t);
    }
    return t;
}
