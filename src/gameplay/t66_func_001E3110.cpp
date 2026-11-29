#include "common.h"
extern "C" s32 func_001856C0(void* s, s32 n);
extern "C" s32 func_00184920(void* s);
extern "C" s32 func_00182E50(void* s);
extern "C" void func_001856E0(void* s, s32 n);
extern "C" void func_001E31E0(void* s);
extern "C" s32 func_001E33B0(void* s);
extern "C" void func_001E32D0(void* s);
extern "C" void func_001E3110(void* s) {
    if (func_001856C0(s, 0x33)) {
        if (func_00184920(s)) {
            if (func_00182E50(s)) {
                func_001856E0(s, 0x33);
                func_001E31E0(s);
            }
        } else if (func_001E33B0(s)) {
            func_001E32D0(s);
        }
    }
    if (!func_00184920(s)) {
        if (func_001856C0(s, 0x34)) {
            if (func_001E33B0(s)) {
                func_001E32D0(s);
            }
        }
    }
}
