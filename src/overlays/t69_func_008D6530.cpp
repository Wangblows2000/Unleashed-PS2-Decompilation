#include "common.h"
extern "C" u8 D_00862370[];
extern "C" u8 D_008623A0[];
extern "C" u8 D_00862360[];
extern "C" u8 D_008621F8[];
class UnkVirt_008D6530_B {
public:
    virtual ~UnkVirt_008D6530_B();
};
class UnkVirt_008D6530 : public UnkVirt_008D6530_B {
public:
    u16 unk4;
    s16 unk6;
};
class UnkVirt_008D6530_C {
public:
    virtual void v0();
    virtual void v1();
};
struct Mgr8D6530 { u8 b0; char pad[3]; void* w4; };
extern "C" {
extern Mgr8D6530* D_00873264;
extern s8 D_00873F94;
extern s32 D_00873FA0;
extern s8 D_00873F9C;
extern void* D_00872F48;
extern u8 D_009481A0[];
extern u8 D_00948430[];
extern u8 D_00948400[];
void func_002C2510(void* p);
void func_002C2570(void* p, s32 f);
void func_00539F80(void* obj, void* dtor, void* chain);
void func_002C5000(void* a, s32 b, s32 c, s32 d);
void func_001ECFC0(void* a, void* b);
void func_005F4340(void* p);
void func_008D4320(void* p);
void func_002A34F0(void* p, s32 a);
void EnemyOpt_Destruct(void* p, s32 a);
void func_000D6BF0(void* p);
}
inline Mgr8D6530* GetMgr() {
    if (!D_00873264) {
        if (!D_00873F94) {
            func_002C2510(D_009481A0);
            func_00539F80(D_009481A0, (void*)func_002C2570, D_00948430);
            D_00873F94 = 1;
        }
        D_00873264 = (Mgr8D6530*)D_009481A0;
    }
    return D_00873264;
}
inline void RelRef(u8* slot) {
    UnkVirt_008D6530* p = *(UnkVirt_008D6530**)slot;
    if (p) {
        if (p->unk4 != 0) {
            if (--p->unk6 == 0) {
                delete p;
            }
        }
        *(UnkVirt_008D6530**)slot = 0;
    }
}
inline void DelPtr(u8* slot) {
    UnkVirt_008D6530_B* q = *(UnkVirt_008D6530_B**)slot;
    if (q) {
        delete q;
        *(void**)slot = 0;
    }
}
extern "C" u8* EnmAirCannon_Destruct_ENM_DAY(u8* self, s16 flag) {
    if (self) {
        *(void**)(self + 0x1C) = D_00862370;
        *(void**)(self + 0x48) = D_008623A0;
        s32 id = *(s32*)(self + 0xAFC);
        if (id >= 0) {
            Mgr8D6530* m = GetMgr();
            if (m && m->b0 && m->w4) func_002C5000(m->w4, id, 0x12CAE, -1);
        }
        RelRef(self + 0xA2C);
        RelRef(self + 0xB00);
        if (*(void**)(self + 0xB08)) {
            func_001ECFC0(D_00872F48, *(void**)(self + 0xB08));
            DelPtr(self + 0xB08);
        }
        if (*(void**)(self + 0xB04)) func_005F4340(*(void**)(self + 0xB04));
        RelRef(self + 0xA30);
        DelPtr(self + 0xA34);
        ((UnkVirt_008D6530_C*)(self + 0x5A0))->v1();
        ((UnkVirt_008D6530_C*)(self + 0x840))->v1();
        ((UnkVirt_008D6530_C*)(self + 0x6F0))->v1();
        if (self[0x990]) {
            if (D_00873FA0 > 0) {
                if (--D_00873FA0 == 0) {
                    func_008D4320(D_00948400);
                    D_00873F9C = 0;
                }
                self[0x990] = 0;
            }
        }
        if (self + 0xB0C) {
            *(void**)(self + 0xB14) = D_00862360;
            func_002A34F0(self + 0xB0C, 0);
        }
        if (self + 0xAD0) *(void**)(self + 0xADC) = D_008621F8;
        if (self + 0xAC0) *(void**)(self + 0xACC) = D_008621F8;
        if (self + 0xAB0) *(void**)(self + 0xABC) = D_008621F8;
        if (self + 0xAA0) *(void**)(self + 0xAAC) = D_008621F8;
        if (self + 0xA90) *(void**)(self + 0xA9C) = D_008621F8;
        if (self + 0xA80) *(void**)(self + 0xA8C) = D_008621F8;
        if (self + 0xA70) *(void**)(self + 0xA7C) = D_008621F8;
        if (self + 0xA60) *(void**)(self + 0xA6C) = D_008621F8;
        if (self + 0xA50) *(void**)(self + 0xA5C) = D_008621F8;
        EnemyOpt_Destruct(self, 0);
        if (flag > 0) func_000D6BF0(self);
    }
    return self;
}
