#include "common.h"
extern "C" void* __register_global_object(void* obj, void* dtor, void* node);
struct UnkMgr_0099FFC0;
extern "C" UnkMgr_0099FFC0* D_00873234;
extern "C" void func_002AF3C0(void* self);
extern "C" void func_002AF400(void* self, s32 flags);
extern "C" u8 D_009A6450[];
extern "C" s8 D_00874350;
extern "C" u8 D_009A6910[];
inline UnkMgr_0099FFC0* get_mgr() {
    if (!D_00873234) {
        if (!D_00874350) {
            func_002AF3C0(D_009A6450);
            __register_global_object(D_009A6450, (void*)func_002AF400, D_009A6910);
            D_00874350 = 1;
        }
        D_00873234 = (UnkMgr_0099FFC0*)D_009A6450;
    }
    return D_00873234;
}
class UnkVirtB_0099FFC0 { public: virtual ~UnkVirtB_0099FFC0(); };
class UnkVirt_0099FFC0 : public UnkVirtB_0099FFC0 { public: u16 h4; s16 h6; };
extern "C" u8 D_0086D330[];
extern "C" u8 D_0086D360[];
extern "C" u8 D_0086CAC8[];
extern "C" char D_009A68F0[];
extern "C" s32 D_0087439C;
extern "C" u8 D_00874398;
extern "C" void func_002AFBD0(UnkMgr_0099FFC0* m, s32 id);
extern "C" void func_0023AF60(char* self, s32 id);
extern "C" void func_009926C0(char* s);
extern "C" void DisplayerBase_Destruct(char* p, s32 f);
extern "C" void Enemy_Destruct(char* p, s32 f);
extern "C" void func_000D6BF0(char* p);
inline void dv(char* p) { if (p) *(void**)(p + 0xC) = D_0086CAC8; }
extern "C" char* BossResetAttack_Destruct_MORAY(char* self, s16 flag) {
    if (self) {
        *(void**)(self + 0x1C) = D_0086D330;
        *(void**)(self + 0x48) = D_0086D360;
        func_002AFBD0(get_mgr(), *(s32*)(self + 0x5E8));
        func_0023AF60(self, *(s32*)(self + 0x5F0));
        func_0023AF60(self, *(s32*)(self + 0x5EC));
        UnkVirt_0099FFC0* p = *(UnkVirt_0099FFC0**)(self + 0x5C0);
        if (p) {
            if (p->h4) {
                if (--p->h6 == 0) delete p;
            }
            *(UnkVirt_0099FFC0**)(self + 0x5C0) = 0;
        }
        if (*(u8*)(self + 0x590)) {
            if (D_0087439C > 0) {
                if (--D_0087439C == 0) {
                    func_009926C0(D_009A68F0);
                    D_00874398 = 0;
                }
                self[0x590] = 0;
            }
        }
        dv(self + 0x5D0);
        DisplayerBase_Destruct(self + 0x594, -1);
        Enemy_Destruct(self, 0);
        if (flag > 0) func_000D6BF0(self);
    }
    return self;
}
