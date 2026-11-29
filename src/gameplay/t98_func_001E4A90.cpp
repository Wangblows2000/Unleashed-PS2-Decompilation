#include "common.h"
struct CO_000DCC90_000D2760 { u32 unk0, unk4, unk8; CO_000DCC90_000D2760(u32 a); ~CO_000DCC90_000D2760(); };
extern "C" u32 D_0087110C;
extern "C" u32 D_00871104;
extern "C" void func_0018FE20(void*);
extern "C" s32 func_001856C0(void*, s32);
extern "C" void func_001856E0(void*, s32);
extern "C" void func_001E3810(void*);
extern "C" s32 func_001E6A50(void*);
extern "C" void func_001E5D20(void*, f32);
extern "C" void func_0016E570(void*, const CO_000DCC90_000D2760&);
extern "C" void func_001E4610(void*);
extern "C" void func_001E32D0(void*);
inline bool either(void* s) {
    if (func_001856C0(s, 0x33) || func_001856C0(s, 0x34)) return true;
    return false;
}
extern "C" void func_001E4A90(void* s) {
    func_0018FE20(s);
    if (func_001856C0(s, 0x2B)) func_001E3810(s);
    if (func_001E6A50(s)) func_001E5D20(s, 0.0f);
    if (func_001856C0(s, 0x57)) {
        if (func_001856C0(s, 0x57)) {
            func_0016E570(s, CO_000DCC90_000D2760(D_0087110C));
            func_001856E0(s, 0x57);
        }
    }
    if (func_001856C0(s, 0x36)) func_001E4610(s);
    if (either(s) && either(s)) func_001E32D0(s);
    func_001856E0(s, 0x3C);
    if (func_001856C0(s, 0x14)) func_0016E570(s, CO_000DCC90_000D2760(D_00871104));
}
