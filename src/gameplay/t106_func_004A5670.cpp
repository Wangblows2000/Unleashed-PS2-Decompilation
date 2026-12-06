#include "common.h"
extern "C" void func_001F94C0(void*);
extern "C" void func_00517E30(void*, const void*);
class C_0084A2C0 {
public:
    f32 x, y, z;
    C_0084A2C0(const void* a) { func_00517E30(this, a); }
    virtual ~C_0084A2C0() {}
};
struct S90 { s32 w[36]; };
struct Q4A { f32 v[4]; };
struct T4A5670 {
    char pad0[0x1C];
    void* vt1C;
    char pad20[0x48 - 0x20];
    void* vt48;
    char pad4C[0x4D0 - 0x4C];
    char o4D0[0x990 - 0x4D0];
    u8 b990;
    char pad991[3];
    S90 s994;
    void* vtA24;
    char padA28[0xA7C - 0xA28];
    s32 wA7C;
    s32 wA80;
    char padA84[0xA88 - 0xA84];
    s32 wA88;
    s32 wA8C;
    s32 wA90;
    s32 wA94;
    s32 wA98;
    char padA9C[0xAA0 - 0xA9C];
    char oAA0[0xAAC - 0xAA0];
    void* vtAAC;
    char padAB0[0xAF0 - 0xAB0];
    char oAF0[0xB30 - 0xAF0];
    s32 wB30;
    s32 wB34;
    s32 wB38;
};
extern "C" u8 D_0085B860[];
extern "C" u8 D_0085B890[];
extern "C" u8 D_0085B910[];
extern "C" u8 D_0084A2C0[];
extern "C" char D_007C2DE0[];
extern "C" void* D_00872D88;
extern "C" s8 D_00872D50;
extern "C" char D_0087C7C0[];
extern "C" char D_00898320[];
extern "C" void EnemyOpt_Construct(void*, f32, s32, s32, f32);
extern "C" void CStateMachineBase_Construct(void*);
extern "C" void CMessageManager_Construct(void*);
extern "C" void CMessageManager_Destruct(void*, s32);
extern "C" void func_00539F80(void*, void*, void*);
extern "C" void func_00109F00(void*, s32, void*);
extern "C" void func_00516E40(Q4A*, void*);
extern "C" void func_001FA0B0(void*, C_0084A2C0*);
extern "C" void func_001F9E80(void*, Q4A*);
extern "C" void func_00278B40(void*, C_0084A2C0*);
extern "C" void func_00278BB0(void*, Q4A*);
extern "C" void func_001FA490(void*, void*);
static inline void* mgr() {
    if (!D_00872D88) {
        if (!D_00872D50) {
            CMessageManager_Construct(D_0087C7C0);
            func_00539F80(D_0087C7C0, (void*)CMessageManager_Destruct, D_00898320);
            D_00872D50 = 1;
        }
        D_00872D88 = D_0087C7C0;
    }
    return D_00872D88;
}
extern "C" T4A5670* EnmDarkGaiaFlyingHand_Construct(T4A5670* s, S90* src) {
    EnemyOpt_Construct(s, *(f32*)((char*)src + 0x30), 1, 0, 0.0f);
    s->vt1C = D_0085B860;
    s->vt48 = D_0085B890;
    s->b990 = 0;
    s->s994 = *src;
    void** m = &s->vtA24;
    CStateMachineBase_Construct(m);
    *m = D_0085B910;
    s->wA7C = 0;
    s->wA80 = 0;
    s->wA88 = 0;
    s->wA8C = 0;
    s->vtAAC = D_0084A2C0;
    func_001F94C0(s->oAA0);
    s->wB30 = 0;
    s->wB34 = 1;
    s->wB38 = -1;
    void* up = s;
    if (s) up = (char*)s + 0x20;
    func_00109F00(mgr(), 1, up);
    C_0084A2C0 v((char*)s + 0x99C);
    Q4A q;
    func_00516E40(&q, (char*)s + 0x9A8);
    func_001FA0B0(s->o4D0, &v);
    func_001F9E80(s->o4D0, &q);
    func_00278B40(s, &v);
    func_00278BB0(s, &q);
    func_001FA490(s->oAF0, D_007C2DE0);
    s->wA90 = -1;
    s->wA94 = -1;
    s->wA98 = -1;
    return s;
}
/* EnmDarkGaiaFlyingHand_Construct was func_004A5670 (address 0x004A5670); evidence: analysis/naming/names.csv */
