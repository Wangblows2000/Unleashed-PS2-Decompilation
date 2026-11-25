// Plays sound id with the per-entry value of table D_0099D200[i] through the lazily created sound singleton
// (see src/templates/w11_snd_singleton_play.cpp). Names TENTATIVE.
#include "common.h"
extern "C" void* __register_global_object(void* obj, void* dtor, void* node);
struct UnkSnd_00985CD0 {
    u8 unk0;
    u8 p1[3];
    void* unk4;
};
extern "C" UnkSnd_00985CD0* D_00873264;
extern "C" void func_002C2510(void* self);
extern "C" void func_002C2570(void* self, s32 flags);
extern "C" u8 D_009A0070[];
extern "C" s8 D_00874458;
extern "C" u8 D_009A0058[];
extern "C" void func_002C5000(void* h, s32 id, u32 a, s32 b);
inline UnkSnd_00985CD0* w11_get_snd_00985CD0() {
    if (!D_00873264) {
        if (!D_00874458) {
            func_002C2510(D_009A0070);
            __register_global_object(D_009A0070, (void*)func_002C2570, D_009A0058);
            D_00874458 = 1;
        }
        D_00873264 = (UnkSnd_00985CD0*)D_009A0070;
    }
    return D_00873264;
}
struct UnkE_00985CD0 { u32 id; u8 flag; u8 pad[11]; };
extern "C" UnkE_00985CD0 D_0099D200[];
extern "C" void func_00985CD0(void* s, s32 id, s32 i) {
    if (id < 0) return;
    u32 v = D_0099D200[i].id;
    UnkSnd_00985CD0* p = w11_get_snd_00985CD0();
    if (p && p->unk0 && p->unk4) func_002C5000(p->unk4, id, v, -1);
}
