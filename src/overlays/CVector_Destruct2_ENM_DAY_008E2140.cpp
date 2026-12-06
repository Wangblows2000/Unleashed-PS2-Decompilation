#include "common.h"
extern "C" u8 D_00862DA0[];
extern "C" u8 D_00862DD0[];
extern "C" u8 D_008621F8[];
extern "C" u8 D_00862E50[];
extern "C" u8 D_00948600[];
extern "C" s32 D_00873FE4;
extern "C" s8 D_00873FE0;
class UnkVirt_008E2140_B {
public:
    virtual ~UnkVirt_008E2140_B();
};
class UnkVirt_008E2140 : public UnkVirt_008E2140_B {
public:
    u16 unk4;
    s16 unk6;
};
class UnkVirt_008E2140_M {
public:
    virtual void v0();
    virtual void v1();
};
extern "C" void func_008E2E80(u8* self, s32 a);
extern "C" void func_008D4320(void* p);
extern "C" void func_00388DD0(void* p, s32 a);
extern "C" void func_008CFB60(void* p, s32 a);
extern "C" void EnemyOpt_Destruct(void* p, s32 a);
extern "C" void func_000D6BF0(void* p);
extern "C" u8* CVector_Destruct2_ENM_DAY(u8* self, s16 flag) {
    if (self) {
        *(void**)(self + 0x1C) = D_00862DA0;
        *(void**)(self + 0x48) = D_00862DD0;
        UnkVirt_008E2140* p = *(UnkVirt_008E2140**)(self + 0xA84);
        if (p) {
            if (p->unk4 != 0) {
                if (--p->unk6 == 0) {
                    delete p;
                }
            }
            *(UnkVirt_008E2140**)(self + 0xA84) = 0;
        }
        ((UnkVirt_008E2140_M*)(self + 0x5A0))->v1();
        ((UnkVirt_008E2140_M*)(self + 0x6F0))->v1();
        ((UnkVirt_008E2140_M*)(self + 0x840))->v1();
        func_008E2E80(self, 0);
        if (self[0x990]) {
            if (D_00873FE4 > 0) {
                if (--D_00873FE4 == 0) {
                    func_008D4320(D_00948600);
                    D_00873FE0 = 0;
                }
                self[0x990] = 0;
            }
        }
        func_00388DD0(self + 0xB0C, -1);
        if (self + 0xAF0) *(void**)(self + 0xAFC) = D_008621F8;
        if (self + 0xAE0) *(void**)(self + 0xAEC) = D_008621F8;
        if (self + 0xAD0) *(void**)(self + 0xADC) = D_008621F8;
        if (self + 0xAC0) *(void**)(self + 0xACC) = D_008621F8;
        if (self + 0xAB0) *(void**)(self + 0xABC) = D_008621F8;
        if (self + 0xA24) {
            *(void**)(self + 0xA24) = D_00862E50;
            func_008CFB60(self + 0xA24, 0);
        }
        EnemyOpt_Destruct(self, 0);
        if (flag > 0) func_000D6BF0(self);
    }
    return self;
}
