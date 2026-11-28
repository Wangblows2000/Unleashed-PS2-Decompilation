#include "common.h"
struct V3 { f32 v[3]; };
extern "C" V3 func_001F97A0(void* p);
extern "C" s32 func_001161F0(void* e, V3 p, f32 m);
struct L116020 { char pad[8]; s32 n; };
struct H116020 { char pad[4]; L116020* l; char* arr; };
extern "C" s32 func_00116020(char* t, s32 key, void* p, f32 m) {
    char* e = *(char**)(t + 8);
    for (s32 i = 0; i < (*(L116020**)(t + 4))->n; i++, e += 0xA0) {
        if (*(s16*)(e + 0x5C) == key) {
            V3 v; v = func_001F97A0(p);
            if (func_001161F0(e, v, m)) return 1;
        }
    }
    return 0;
}
