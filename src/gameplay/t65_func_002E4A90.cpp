#include "common.h"
struct CO_000DCC90_000D2760 {
    u32 unk0;
    u32 unk4;
    char* unk8;
    CO_000DCC90_000D2760(u32 a);
    ~CO_000DCC90_000D2760();
    const char* c_str() const { return (unk0 & 1) ? unk8 : (const char*)this + 1; }
};
struct S { char pad[4]; void* p4; char pad8[0x14 - 8]; void* p14; };
extern "C" s32 func_00119AD0(void* p);
extern "C" s32 func_0030A710(u32* id, void* p, s32 k);
extern "C" s32 func_000FE040(void* a, const char* s);
extern "C" void func_00116CB0(void* p, s32 v);
extern "C" int func_002E4A90(S** self, void* p) {
    u32 id;
    if (func_00119AD0(p) == 2 && func_0030A710(&id, p, 2)) {
        CO_000DCC90_000D2760 s(id);
        const char* str = s.c_str();
        S* o = *self;
        void* a = o->p14 ? o->p14 : o->p4;
        func_00116CB0(p, func_000FE040(a, str));
        return 1;
    }
    func_00116CB0(p, -1);
    return 1;
}
