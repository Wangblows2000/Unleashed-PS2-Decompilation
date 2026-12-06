#include "common.h"
extern "C" u8 D_00865160[];
extern "C" u8 D_00865190[];
extern "C" u8 D_00862360[];
extern "C" u8 D_008621F8[];
class UnkVirt_0090FEC0_B {
public:
    virtual ~UnkVirt_0090FEC0_B();
};
class UnkVirt_0090FEC0 : public UnkVirt_0090FEC0_B {
public:
    u16 unk4;
    s16 unk6;
};
class UnkVirt_0090FEC0_C {
public:
    virtual void v0();
    virtual void v1();
};
struct UnkSpCountedBase {
    long use_count_;
    long weak_count_;
    virtual ~UnkSpCountedBase();
    virtual void dispose() = 0;
    virtual void destroy();
    void release() {
        if (--use_count_ == 0) {
            dispose();
            weak_release();
        }
    }
    void weak_release() {
        if (--weak_count_ == 0) destroy();
    }
};
inline void RelCount(u8* c) {
    if (c) {
        UnkSpCountedBase* pi = *(UnkSpCountedBase**)c;
        if (pi) pi->release();
    }
}
struct Mgr8D6530 { u8 b0; char pad[3]; void* w4; };
extern "C" {
extern Mgr8D6530* D_00873264;
extern s8 D_00873F94;
extern s32 D_008740A8;
extern s8 D_008740A4;
extern void* D_00872F48;
extern u8 D_009481A0[];
extern u8 D_009488C0[];
extern u8 D_009488A0[];
void func_002C2510(void* p);
void func_002C2570(void* p, s32 f);
void func_00539F80(void* obj, void* dtor, void* chain);
void func_002C5000(void* a, s32 b, s32 c, s32 d);
void func_001ECFC0(void* a, void* b);
void func_005F4340(void* p);
void func_008D4320(void* p);
void func_009102E0(void* p);
void func_00912DF0(void* p);
void EnmAirChaser_CAirChaserParam_Destruct_ENM_DAY(void* p, s32 a);
void func_00388DD0(void* p, s32 a);
void func_0029BB80(void* p, s32 a);
void func_002F3970(void* p, s32 a);
void EnemyOpt_Destruct(void* p, s32 a);
void func_000D6BF0(void* p);
}
inline Mgr8D6530* GetMgr() {
    if (!D_00873264) {
        if (!D_00873F94) {
            func_002C2510(D_009481A0);
            func_00539F80(D_009481A0, (void*)func_002C2570, D_009488C0);
            D_00873F94 = 1;
        }
        D_00873264 = (Mgr8D6530*)D_009481A0;
    }
    return D_00873264;
}
inline void RelRef(u8* slot) {
    UnkVirt_0090FEC0* p = *(UnkVirt_0090FEC0**)slot;
    if (p) {
        if (p->unk4 != 0) {
            if (--p->unk6 == 0) {
                delete p;
            }
        }
        *(UnkVirt_0090FEC0**)slot = 0;
    }
}
inline void DelPtr(u8* slot) {
    UnkVirt_0090FEC0_B* q = *(UnkVirt_0090FEC0_B**)slot;
    if (q) {
        delete q;
        *(void**)slot = 0;
    }
}
extern "C" u8* EnmAirChaser_Destruct_ENM_DAY(u8* self, s16 flag) {
    if (self) {
        *(void**)(self + 0x1C) = D_00865160;
        *(void**)(self + 0x48) = D_00865190;
        RelRef(self + 0xA98);
        if (*(void**)(self + 0xA94)) DelPtr(self + 0xA94);
        func_009102E0(self);
        if (*(void**)(self + 0xD1C)) {
            void* q = *(void**)(self + 0xD1C);
            if (q) {
                func_000D6BF0(q);
                *(void**)(self + 0xD1C) = 0;
            }
        }
        s32 id = *(s32*)(self + 0xD24);
        if (id >= 0) {
            Mgr8D6530* m = GetMgr();
            if (m && m->b0 && m->w4) func_002C5000(m->w4, id, -1, -1);
            *(s32*)(self + 0xD24) = -1;
        }
        func_00912DF0(self);
        ((UnkVirt_0090FEC0_C*)(self + 0x5A0))->v1();
        if (self[0x990]) {
            if (D_008740A8 > 0) {
                if (--D_008740A8 == 0) {
                    func_008D4320(D_009488A0);
                    D_008740A4 = 0;
                }
                self[0x990] = 0;
            }
        }
        EnmAirChaser_CAirChaserParam_Destruct_ENM_DAY(self + 0xD2C, -1);
        func_00388DD0(self + 0xD14, -1);
        if (self + 0xD00) *(void**)(self + 0xD0C) = D_008621F8;
        if (self + 0xB70) *(void**)(self + 0xB7C) = D_008621F8;
        if (self + 0xB60) *(void**)(self + 0xB6C) = D_008621F8;
        if (self + 0xB50) *(void**)(self + 0xB5C) = D_008621F8;
        if (self + 0xB40) *(void**)(self + 0xB4C) = D_008621F8;
        if (self + 0xB30) *(void**)(self + 0xB3C) = D_008621F8;
        if (self + 0xB20) *(void**)(self + 0xB2C) = D_008621F8;
        if (self + 0xB10) *(void**)(self + 0xB1C) = D_008621F8;
        if (self + 0xB00) *(void**)(self + 0xB0C) = D_008621F8;
        if (self + 0xAF0) *(void**)(self + 0xAFC) = D_008621F8;
        func_0029BB80(self + 0xAB0, -1);
        func_002F3970(self + 0xA9C, -1);
        if (self + 0xA8C) RelCount(self + 0xA90);
        if (self + 0x9A0) {
            if (self + 0xA20) *(void**)(self + 0xA2C) = D_008621F8;
            if (self + 0x9F0) *(void**)(self + 0x9FC) = D_008621F8;
            if (self + 0x9E0) *(void**)(self + 0x9EC) = D_008621F8;
            if (self + 0x9C0) *(void**)(self + 0x9CC) = D_008621F8;
            if (self + 0x9B0) *(void**)(self + 0x9BC) = D_008621F8;
        }
        EnemyOpt_Destruct(self, 0);
        if (flag > 0) func_000D6BF0(self);
    }
    return self;
}
