#include "common.h"
struct Cnt {
    long use_count_;
    long weak_count_;
    virtual ~Cnt();
    virtual void dispose();
    virtual void destroy();
    void release() {
        if (--use_count_ == 0) {
            dispose();
            if (--weak_count_ == 0) destroy();
        }
    }
};
class UnkRef_008D02A0 {
public:
    virtual ~UnkRef_008D02A0();
    u16 h4;
    s16 h6;
};
class UnkDel_008D02A0 {
public:
    virtual ~UnkDel_008D02A0();
};
class UnkVirt_008D02A0 {
public:
    virtual void v0();
    virtual void v1();
};
extern "C" {
extern u8 D_00866440[];
extern u8 D_00866470[];
extern u8 D_00866548[];
extern u8 D_008668F0[];
extern u8 D_008669D0[];
extern s32 D_00874134;
extern s8 D_00874130;
extern u8 D_00983210[];
void func_008D2EE0(void* p, s32 a);
void func_00539630(void* p, void* f);
void CSfxNodeInfoNightmare_Destruct_ENM_NIGH(void* p);
void func_008D7790(void* p);
void DisplayerBase_Destruct(void* p, s32 a);
void func_0041BB40(void* p, s32 a);
void func_00405C70(void* p, s32 a);
void func_00388DD0(void* p, s32 a);
void func_005396D0(void* p, void* dtor, s32 size, s32 n);
void CVector_Destruct56(void* p, s32 a);
void func_0029BB80(void* p, s32 a);
void EnemyOpt_Destruct(void* p, s32 a);
void func_000D6BF0(void* p);
}
static inline void RelRef(UnkRef_008D02A0*& r) {
    if (r) {
        UnkRef_008D02A0* p = r;
        if (p->h4) {
            if (--p->h6 == 0) delete p;
        }
        r = 0;
    }
}
extern "C" u8* EnmNightmare_Destruct_ENM_NIGH(u8* self, s16 flag) {
    if (self) {
        *(void**)(self + 0x1C) = D_00866440;
        *(void**)(self + 0x48) = D_00866470;
        func_008D2EE0(self, 0);
        ((UnkVirt_008D02A0*)(self + 0x6F0))->v1();
        ((UnkVirt_008D02A0*)(self + 0x840))->v1();
        ((UnkVirt_008D02A0*)(self + 0x5A0))->v1();
        RelRef(*(UnkRef_008D02A0**)(self + 0xA68));
        if (*(UnkDel_008D02A0**)(self + 0xA6C)) {
            delete *(UnkDel_008D02A0**)(self + 0xA6C);
            *(UnkDel_008D02A0**)(self + 0xA6C) = 0;
        }
        RelRef(*(UnkRef_008D02A0**)(self + 0xA70));
        if (*(void**)(self + 0xA80)) {
            func_00539630(*(void**)(self + 0xA80), (void*)CSfxNodeInfoNightmare_Destruct_ENM_NIGH);
            *(void**)(self + 0xA80) = 0;
        }
        if (self[0x990]) {
            if (D_00874134 > 0) {
                if (--D_00874134 == 0) {
                    func_008D7790(D_00983210);
                    D_00874130 = 0;
                }
                self[0x990] = 0;
            }
        }
        DisplayerBase_Destruct(self + 0x1110, -1);
        if (self + 0x1094) {
            if (self + 0x1098) {
                Cnt* c = *(Cnt**)(self + 0x1098);
                if (c) c->release();
            }
        }
        func_0041BB40(self + 0x1088, -1);
        func_00405C70(self + 0x1080, -1);
        func_00388DD0(self + 0x1078, -1);
        if (self + 0x1050) {
            if (self + 0x1060) *(void**)(self + 0x106C) = D_00866548;
        }
        if (self + 0x1020) {
            if (self + 0x1040) *(void**)(self + 0x104C) = D_00866548;
        }
        func_005396D0(self + 0xDE0, (void*)CVector_Destruct56, 0x90, 4);
        func_0029BB80(self + 0xD50, -1);
        if (self + 0xD40) *(void**)(self + 0xD4C) = D_00866548;
        if (self + 0xD30) *(void**)(self + 0xD3C) = D_00866548;
        if (self + 0xD20) *(void**)(self + 0xD2C) = D_00866548;
        if (self + 0xD10) *(void**)(self + 0xD1C) = D_00866548;
        if (self + 0xD00) *(void**)(self + 0xD0C) = D_00866548;
        if (self + 0xCF0) *(void**)(self + 0xCFC) = D_00866548;
        if (self + 0xCE0) *(void**)(self + 0xCEC) = D_00866548;
        if (self + 0xCD0) *(void**)(self + 0xCDC) = D_00866548;
        if (self + 0xCC0) *(void**)(self + 0xCCC) = D_00866548;
        func_0029BB80(self + 0xC08, -1);
        if (self + 0xAB0) {
            if (self + 0xB40) {
                *(void**)(self + 0xB40) = D_008668F0;
                if (self + 0xB50) *(void**)(self + 0xB5C) = D_00866548;
            }
            if (self + 0xAE0) {
                *(void**)(self + 0xAE0) = D_008669D0;
                if (self + 0xAF0) *(void**)(self + 0xAFC) = D_00866548;
            }
        }
        EnemyOpt_Destruct(self, 0);
        if (flag > 0) func_000D6BF0(self);
    }
    return self;
}
