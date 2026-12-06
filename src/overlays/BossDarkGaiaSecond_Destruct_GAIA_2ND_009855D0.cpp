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
extern "C" {
extern u8 D_0086F100[];
extern u8 D_0086F130[];
extern u8 D_0086F090[];
extern u8 D_0086F4A0[];
extern u8 D_0086EFD0[];
extern s32 D_00874450;
extern s8 D_0087444C;
extern u8 D_009A0010[];
void* func_0042D1F0();
void func_0042D710(void* p);
void func_00985CD0(void* p, s32 a, s32 b);
void func_00986130(void* p);
void func_00987D60(void* p);
void func_00995480(void* p);
void NNOptMotionObject_Destruct(void* p, s32 a);
void func_005396D0(void* p, void* dtor, s32 size, s32 n);
void CVector_Destruct2_GAIA_2ND(void* p, s32 a);
void func_002A34F0(void* p, s32 a);
void func_0098A7F0(void* p, s32 a);
void func_009850C0(void* p, s32 a);
void CVector_Destruct_GAIA_2ND(void* p, s32 a);
void func_0020EE00(void* p, s32 a);
void EnemyOpt_Destruct(void* p, s32 a);
void func_000D6BF0(void* p);
}
extern "C" u8* BossDarkGaiaSecond_Destruct_GAIA_2ND(u8* self, s16 flag) {
    if (self) {
        *(void**)(self + 0x1C) = D_0086F100;
        *(void**)(self + 0x48) = D_0086F130;
        func_0042D710(func_0042D1F0());
        if (*(s32*)(self + 0x5B9C) != -1) {
            func_00985CD0(self, *(s32*)(self + 0x5B9C), 0xC);
            *(s32*)(self + 0x5B9C) = -1;
        }
        func_00986130(self);
        func_00987D60(self);
        if (self[0x990]) {
            if (D_00874450 > 0) {
                if (--D_00874450 == 0) {
                    func_00995480(D_009A0010);
                    D_0087444C = 0;
                }
                self[0x990] = 0;
            }
        }
        NNOptMotionObject_Destruct(self + 0x5A40, -1);
        if (self + 0x59F0) *(void**)(self + 0x59FC) = D_0086F090;
        if (self + 0x1040) {
            *(void**)(self + 0x1048) = D_0086F4A0;
            func_005396D0(self + 0x13E0, (void*)CVector_Destruct2_GAIA_2ND, 0x50, 0xE0);
            if (self + 0x1070) *(void**)(self + 0x107C) = D_0086F090;
            func_002A34F0(self + 0x1040, 0);
        }
        func_005396D0(self + 0xD30, (void*)func_0098A7F0, 0x6C, 7);
        if (self + 0xAD8) {
            *(void**)(self + 0xAD8) = D_0086EFD0;
            func_009850C0(self + 0xAD8, 0);
        }
        if (self + 0xA90) {
            if (self + 0xA94) {
                Cnt* c = *(Cnt**)(self + 0xA94);
                if (c) c->release();
            }
        }
        if (self + 0x9F0) {
            CVector_Destruct_GAIA_2ND(self + 0xA70, -1);
            CVector_Destruct_GAIA_2ND(self + 0xA60, -1);
            CVector_Destruct_GAIA_2ND(self + 0xA50, -1);
            CVector_Destruct_GAIA_2ND(self + 0xA40, -1);
            CVector_Destruct_GAIA_2ND(self + 0xA30, -1);
            CVector_Destruct_GAIA_2ND(self + 0xA20, -1);
            CVector_Destruct_GAIA_2ND(self + 0xA10, -1);
            CVector_Destruct_GAIA_2ND(self + 0xA00, -1);
        }
        if (self + 0x9E0) *(void**)(self + 0x9EC) = D_0086F090;
        func_0020EE00(self + 0x994, -1);
        EnemyOpt_Destruct(self, 0);
        if (flag > 0) func_000D6BF0(self);
    }
    return self;
}
