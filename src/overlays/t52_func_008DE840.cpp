#include "common.h"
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
extern "C" u8 D_00866A80[];
extern "C" u8 D_00866AB0[];
extern "C" u8 D_00866548[];
class UnkVirt_008DE840_B {
public:
    virtual ~UnkVirt_008DE840_B();
};
class UnkVirt_008DE840 : public UnkVirt_008DE840_B {
public:
    u16 unk4;
    s16 unk6;
};
extern "C" void func_008DF3E0(u8* self);
extern "C" void func_008DF400(u8* self);
extern "C" void func_008DF4F0(u8* self);
extern "C" void func_0041BB40(void* p, s32 a);
extern "C" void func_00405C70(void* p, s32 a);
extern "C" void func_00388DD0(void* p, s32 a);
extern "C" void EnemyOpt_Destruct(void* p, s32 a);
extern "C" void func_000D6BF0(void* p);
inline void RelRef(u8* slot) {
    UnkVirt_008DE840* p = *(UnkVirt_008DE840**)slot;
    if (p) {
        if (p->unk4 != 0) {
            if (--p->unk6 == 0) {
                delete p;
            }
        }
        *(UnkVirt_008DE840**)slot = 0;
    }
}
inline void RelCount(u8* c) {
    if (c) {
        UnkSpCountedBase* pi = *(UnkSpCountedBase**)c;
        if (pi) pi->release();
    }
}
extern "C" u8* EnmDarkFloat_Destruct_ENM_NIGH(u8* self, s16 flag) {
    if (self) {
        *(void**)(self + 0x1C) = D_00866A80;
        *(void**)(self + 0x48) = D_00866AB0;
        func_008DF3E0(self);
        func_008DF400(self);
        RelRef(self + 0xA3C);
        UnkVirt_008DE840_B* q = *(UnkVirt_008DE840_B**)(self + 0xA40);
        if (q) {
            delete q;
            *(void**)(self + 0xA40) = 0;
        }
        RelRef(self + 0xA44);
        func_008DF4F0(self);
        if (self + 0xB80) *(void**)(self + 0xB8C) = D_00866548;
        if (self + 0xB70) *(void**)(self + 0xB7C) = D_00866548;
        if (self + 0xB60) *(void**)(self + 0xB6C) = D_00866548;
        if (self + 0xB50) *(void**)(self + 0xB5C) = D_00866548;
        if (self + 0xB40) *(void**)(self + 0xB4C) = D_00866548;
        if (self + 0xB30) *(void**)(self + 0xB3C) = D_00866548;
        if (self + 0xB20) *(void**)(self + 0xB2C) = D_00866548;
        if (self + 0xB10) *(void**)(self + 0xB1C) = D_00866548;
        if (self + 0xB00) *(void**)(self + 0xB0C) = D_00866548;
        if (self + 0xAF0) *(void**)(self + 0xAFC) = D_00866548;
        func_0041BB40(self + 0xA98, -1);
        func_00405C70(self + 0xA90, -1);
        if (self + 0xA60) {
            if (self + 0xA80) *(void**)(self + 0xA8C) = D_00866548;
        }
        if (self + 0xA50) RelCount(self + 0xA54);
        func_00388DD0(self + 0xA34, -1);
        if (self + 0xA2C) RelCount(self + 0xA30);
        EnemyOpt_Destruct(self, 0);
        if (flag > 0) func_000D6BF0(self);
    }
    return self;
}
