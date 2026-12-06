#include "common.h"
struct It { void* p; It(void* q) : p(q) {} It(const It& o) : p(o.p) {} };
extern "C" {
extern u8 D_008684F0[];
extern u8 D_00868520[];
extern u8 D_008685A0[];
extern u8 D_00866548[];
extern void* D_00873234;
extern s8 D_00874144;
extern s32 D_008741DC;
extern s8 D_008741D8;
extern u8 D_00983290[];
extern u8 D_00983710[];
extern u8 D_009836F0[];
void func_002AF3C0(void* p);
void func_002AF400(void* p, s32 f);
void func_00539F80(void* obj, void* dtor, void* chain);
s32 func_002AF860(void* m, s32 id);
void func_002AFBD0(void* m, s32 id);
void func_00911290(u8* self);
void func_009112D0(u8* self);
void func_008D7790(void* p);
It func_008F49E0(void* l, It a, It b);
void CVector_Destruct56(void* p, s32 a);
void NNTexList_Destruct(void* p, s32 a);
void NNOptMotionObject_Destruct(void* p, s32 a);
void func_0029BB80(void* p, s32 a);
void func_0041BB40(void* p, s32 a);
void func_00405C70(void* p, s32 a);
void func_005396D0(void* p, void* dtor, s32 size, s32 n);
void func_00388DD0(void* p, s32 a);
void func_008E44F0(void* p, s32 a);
void EnemyOpt_Destruct(void* p, s32 a);
void func_000D6BF0(void* p);
}
inline void* GetMgr() {
    if (!D_00873234) {
        if (!D_00874144) {
            func_002AF3C0(D_00983290);
            func_00539F80(D_00983290, (void*)func_002AF400, D_00983710);
            D_00874144 = 1;
        }
        D_00873234 = D_00983290;
    }
    return D_00873234;
}
extern "C" u8* EnmTitan_Destruct_ENM_NIGH(u8* self, s16 flag) {
    if (self) {
        *(void**)(self + 0x1C) = D_008684F0;
        *(void**)(self + 0x48) = D_00868520;
        for (u32 i = 0; i < 2; i++) {
            if (func_002AF860(GetMgr(), *(s32*)(self + i * 4 + 0x1110))) {
                func_002AFBD0(GetMgr(), *(s32*)(self + i * 4 + 0x1110));
            }
        }
        func_00911290(self);
        func_009112D0(self);
        if (self[0x990]) {
            if (D_008741DC > 0) {
                if (--D_008741DC == 0) {
                    func_008D7790(D_009836F0);
                    D_008741D8 = 0;
                }
                self[0x990] = 0;
            }
        }
        if (self + 0x1118) {
            if (self + 0x1118) {
                if (self + 0x1118) {
                    func_008F49E0(self + 0x1118, It(*(void**)(self + 0x1120)), It(self + 0x111C));
                }
            }
        }
        if (self + 0x10F0) *(void**)(self + 0x10FC) = D_00866548;
        if (self + 0x10E0) *(void**)(self + 0x10EC) = D_00866548;
        if (self + 0x10D0) *(void**)(self + 0x10DC) = D_00866548;
        if (self + 0x10C0) *(void**)(self + 0x10CC) = D_00866548;
        if (self + 0x10B0) *(void**)(self + 0x10BC) = D_00866548;
        if (self + 0x10A0) *(void**)(self + 0x10AC) = D_00866548;
        if (self + 0x1090) *(void**)(self + 0x109C) = D_00866548;
        if (self + 0x1080) *(void**)(self + 0x108C) = D_00866548;
        if (self + 0x1070) *(void**)(self + 0x107C) = D_00866548;
        CVector_Destruct56(self + 0xF20, -1);
        NNTexList_Destruct(self + 0xEC0, -1);
        NNOptMotionObject_Destruct(self + 0xD70, -1);
        func_0029BB80(self + 0xD30, -1);
        func_0041BB40(self + 0xD24, -1);
        func_00405C70(self + 0xD1C, -1);
        func_005396D0(self + 0xAB0, (void*)CVector_Destruct56, 0x90, 4);
        if (self + 0xA80) {
            if (self + 0xAA0) *(void**)(self + 0xAAC) = D_00866548;
        }
        func_00388DD0(self + 0xA64, -1);
        if (self + 0xA0C) {
            *(void**)(self + 0xA0C) = D_008685A0;
            func_008E44F0(self + 0xA0C, 0);
        }
        EnemyOpt_Destruct(self, 0);
        if (flag > 0) func_000D6BF0(self);
    }
    return self;
}
