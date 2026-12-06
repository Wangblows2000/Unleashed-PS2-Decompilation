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
extern "C" u8 D_008672E0[];
extern "C" u8 D_00867310[];
extern "C" u8 D_00867390[];
extern "C" u8 D_00866548[];
extern "C" u8 D_009835A0[];
extern "C" s32 D_00874174;
extern "C" s8 D_00874170;
extern "C" void func_008EF5B0(char* p);
extern "C" void func_008EFBB0(char* p);
extern "C" void func_008D7790(void* p);
extern "C" void func_00388DD0(void* p, s32 f);
extern "C" void func_008E44F0(void* p, s32 f);
extern "C" void func_0041BB40(void* p, s32 f);
extern "C" void func_00405C70(void* p, s32 f);
extern "C" void func_008F49E0(void* r, void* c, void* a, void* b);
extern "C" void EnemyOpt_Destruct(char* p, s32 f);
extern "C" void func_000D6BF0(void* p);
static inline void vdt(char* v) {
    if (v != 0) *(void**)(v + 0xC) = D_00866548;
}
extern "C" char* EnmKillerBee_Destruct_ENM_NIGH(char* p, s16 f) {
    if (p != 0) {
        *(void**)(p + 0x1C) = D_008672E0;
        *(void**)(p + 0x48) = D_00867310;
        func_008EF5B0(p);
        func_008EFBB0(p);
        if (*(u8*)(p + 0x990) != 0 && D_00874174 > 0) {
            if (--D_00874174 == 0) {
                func_008D7790(D_009835A0);
                D_00874170 = 0;
            }
            *(u8*)(p + 0x990) = 0;
        }
        func_00388DD0(p + 0xC80, -1);
        if (p + 0xC50 != 0) {
            vdt(p + 0xC70);
        }
        if (p + 0xBDC != 0) {
            *(void**)(p + 0xBDC) = D_00867390;
            func_008E44F0(p + 0xBDC, 0);
        }
        func_0041BB40(p + 0xBD0, -1);
        func_00405C70(p + 0xBC8, -1);
        char* c = p + 0xB14;
        if (c != 0) {
            if (c != 0) {
                if (c != 0) {
                    char tmp[4];
                    void* a;
                    void* b;
                    b = p + 0xB18;
                    a = *(void**)(p + 0xB1C);
                    func_008F49E0(tmp, c, &a, &b);
                }
            }
        }
        vdt(p + 0xAE0);
        vdt(p + 0xAD0);
        vdt(p + 0xAC0);
        vdt(p + 0xAB0);
        vdt(p + 0xAA0);
        vdt(p + 0xA90);
        vdt(p + 0xA80);
        vdt(p + 0xA70);
        if (p + 0xA08 != 0) {
            if (p + 0xA0C != 0) {
                UnkSpCountedBase* pi = *(UnkSpCountedBase**)(p + 0xA0C);
                if (pi != 0) pi->release();
            }
        }
        EnemyOpt_Destruct(p, 0);
        if (f > 0) func_000D6BF0(p);
    }
    return p;
}
