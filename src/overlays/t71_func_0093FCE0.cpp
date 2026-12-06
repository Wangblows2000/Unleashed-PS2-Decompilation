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
class UnkRef_0093FCE0 {
public:
    virtual ~UnkRef_0093FCE0();
    u16 h4;
    s16 h6;
};
class UnkDel_0093FCE0 {
public:
    virtual ~UnkDel_0093FCE0();
};
class UnkVirt_0093FCE0 {
public:
    virtual void v0();
    virtual void v1();
};
extern "C" {
extern u8 D_00869F60[];
extern u8 D_00869F90[];
extern u8 D_00866548[];
extern u8 D_0086A050[];
extern s32 D_00874284;
extern s8 D_00874280;
extern u8 D_00983940[];
extern void* D_00873234;
extern s8 D_00874144;
extern u8 D_00983290[];
extern u8 D_00983960[];
void func_002AF3C0(void* p);
void func_002AF400(void* p, s32 f);
void func_00539F80(void* obj, void* dtor, void* chain);
s32 func_002AF860(void* m, s32 id);
void func_002AFBD0(void* m, s32 id);
void func_00943280(void* p, s32 a, s32 b, s32 c);
void func_009422F0(void* p);
void func_008D7790(void* p);
void EnmEggTyphoonNight_CEggTyphoonParam_Destruct_ENM_NIGH(void* p, s32 a);
void func_0041BB40(void* p, s32 a);
void func_00405C70(void* p, s32 a);
void func_00388DD0(void* p, s32 a);
void func_008E44F0(void* p, s32 a);
void EnemyOpt_Destruct(void* p, s32 a);
void func_000D6BF0(void* p);
}
inline void* GetMgr() {
    if (!D_00873234) {
        if (!D_00874144) {
            func_002AF3C0(D_00983290);
            func_00539F80(D_00983290, (void*)func_002AF400, D_00983960);
            D_00874144 = 1;
        }
        D_00873234 = D_00983290;
    }
    return D_00873234;
}
extern "C" u8* EnmEggTyphoonNight_Destruct_ENM_NIGH(u8* self, s16 flag) {
    if (self) {
        *(void**)(self + 0x1C) = D_00869F60;
        *(void**)(self + 0x48) = D_00869F90;
        func_00943280(self, 0xC1CAE, 1, *(s32*)(self + 0xC88));
        *(s32*)(self + 0xC88) = -1;
        func_00943280(self, 0x43EAE, 1, *(s32*)(self + 0xC84));
        *(s32*)(self + 0xC84) = -1;
        func_00943280(self, 0x3EAE, 1, *(s32*)(self + 0xC80));
        *(s32*)(self + 0xC80) = -1;
        func_009422F0(self);
        if (func_002AF860(GetMgr(), *(s32*)(self + 0xB94))) {
            func_002AFBD0(GetMgr(), *(s32*)(self + 0xB94));
        }
        if (*(UnkRef_0093FCE0**)(self + 0xAD8)) {
            UnkRef_0093FCE0* p = *(UnkRef_0093FCE0**)(self + 0xAD8);
            if (p->h4) {
                if (--p->h6 == 0) delete p;
            }
            *(UnkRef_0093FCE0**)(self + 0xAD8) = 0;
        }
        if (*(UnkRef_0093FCE0**)(self + 0xA80)) {
            UnkRef_0093FCE0* p = *(UnkRef_0093FCE0**)(self + 0xA80);
            if (p->h4) {
                if (--p->h6 == 0) delete p;
            }
        }
        if (*(UnkDel_0093FCE0**)(self + 0xA84)) {
            delete *(UnkDel_0093FCE0**)(self + 0xA84);
        }
        ((UnkVirt_0093FCE0*)(self + 0x5A0))->v1();
        if (self[0x990]) {
            if (D_00874284 > 0) {
                if (--D_00874284 == 0) {
                    func_008D7790(D_00983940);
                    D_00874280 = 0;
                }
                self[0x990] = 0;
            }
        }
        EnmEggTyphoonNight_CEggTyphoonParam_Destruct_ENM_NIGH(self + 0xC98, -1);
        if (self + 0xC8C) {
            if (self + 0xC90) {
                Cnt* c = *(Cnt**)(self + 0xC90);
                if (c) c->release();
            }
        }
        func_0041BB40(self + 0xC74, -1);
        func_00405C70(self + 0xC6C, -1);
        if (self + 0xC50) *(void**)(self + 0xC5C) = D_00866548;
        if (self + 0xB30) *(void**)(self + 0xB3C) = D_00866548;
        if (self + 0xB20) *(void**)(self + 0xB2C) = D_00866548;
        if (self + 0xAF0) {
            if (self + 0xB10) *(void**)(self + 0xB1C) = D_00866548;
        }
        func_00388DD0(self + 0xAE4, -1);
        if (self + 0xAB0) *(void**)(self + 0xABC) = D_00866548;
        if (self + 0xAA0) *(void**)(self + 0xAAC) = D_00866548;
        if (self + 0xA90) *(void**)(self + 0xA9C) = D_00866548;
        if (self + 0xA20) {
            *(void**)(self + 0xA20) = D_0086A050;
            func_008E44F0(self + 0xA20, 0);
        }
        EnemyOpt_Destruct(self, 0);
        if (flag > 0) func_000D6BF0(self);
    }
    return self;
}
