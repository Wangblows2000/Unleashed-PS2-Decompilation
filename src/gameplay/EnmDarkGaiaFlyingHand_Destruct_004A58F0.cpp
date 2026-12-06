#include "common.h"
struct Mgr { u32 d[4]; };
struct W { u32 d[4]; };
extern Mgr D_0087C600;
extern W D_00898330;
extern Mgr* D_00873234;
extern s8 D_00872CEC;
extern "C" s32 D_008738A4;
extern "C" s8 D_008738A0;
extern "C" char D_00898310[];
extern "C" u8 D_0085B860[], D_0085B890[], D_0084A2C0[], D_0085B910[];
class UnkVirt_004A58F0 { public: virtual void v0(int f); u16 n4; s16 n6; };
extern "C" void func_0023AF60(char* s, void* p);
extern "C" void func_002AF3C0(Mgr* m);
extern "C" void func_002AF400();
extern "C" void func_00539F80(Mgr* m, void (*d)(), W* b);
extern "C" void func_002AFBD0(Mgr* m, u32 id);
extern "C" void func_000FAF80(char* p);
extern "C" void CStateMachineBase_Destruct(char* p, int f);
extern "C" void EnemyOpt_Destruct(char* p, int f);
extern "C" void func_000D6BF0(void* p);
static inline Mgr* inst() {
    if (!D_00873234) {
        if (!D_00872CEC) {
            func_002AF3C0(&D_0087C600);
            func_00539F80(&D_0087C600, func_002AF400, &D_00898330);
            D_00872CEC = 1;
        }
        D_00873234 = &D_0087C600;
    }
    return D_00873234;
}
static inline void rel(UnkVirt_004A58F0* p) {
    if (p) {
        if (p->n4 != 0 && --p->n6 == 0 && p) p->v0(1);
    }
}
extern "C" char* EnmDarkGaiaFlyingHand_Destruct(char* self, s16 flag) {
    if (self) {
        *(void**)(self + 0x1C) = D_0085B860;
        *(void**)(self + 0x48) = D_0085B890;
        func_0023AF60(self, *(void**)(self + 0xA80));
        func_0023AF60(self, *(void**)(self + 0xA84));
        if (*(s32*)(self + 0xA90) != -1) {
            func_002AFBD0(inst(), *(s32*)(self + 0xA90));
            func_002AFBD0(inst(), *(s32*)(self + 0xA94));
            func_002AFBD0(inst(), *(s32*)(self + 0xA98));
        }
        rel(*(UnkVirt_004A58F0**)(self + 0xA88));
        rel(*(UnkVirt_004A58F0**)(self + 0xA8C));
        if (*(u8*)(self + 0x990) && D_008738A4 > 0) {
            if (--D_008738A4 == 0) {
                func_000FAF80(D_00898310);
                D_008738A0 = 0;
            }
            *(u8*)(self + 0x990) = 0;
        }
        if (self + 0xAA0) *(void**)(self + 0xAAC) = D_0084A2C0;
        if (self + 0xA24) {
            *(void**)(self + 0xA24) = D_0085B910;
            CStateMachineBase_Destruct(self + 0xA24, 0);
        }
        EnemyOpt_Destruct(self, 0);
        if (flag > 0) func_000D6BF0(self);
    }
    return self;
}
/* EnmDarkGaiaFlyingHand_Destruct was func_004A58F0 (address 0x004A58F0); evidence: analysis/naming/names.csv */
