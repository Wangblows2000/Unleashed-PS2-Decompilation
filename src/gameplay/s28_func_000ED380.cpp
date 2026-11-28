#include "common.h"
struct V16 { char b[16]; };
struct R { char pad[0x32]; u16 h; };
extern char D_0087F7B0[];
extern "C" s32 func_000ED370();
extern "C" void func_002F6220(V16* p);
extern "C" s32 func_0010D340(void* p);
extern "C" R* func_000EA5E0(void* p);
extern "C" void func_000EBD50(V16* p);
extern "C" s32 func_000E77C0(void* p);
extern "C" void func_002F6330(s32 a, s32 b, V16* c, s32 d, s32 e);
extern "C" void func_000ED360(s32 a, f32 x, f32 y, f32 z);
extern "C" void func_000ED380(s32 a0, s32 a1) {
    if (func_000ED370()) {
        V16 v50;
        V16 v40;
        func_002F6220(&v50);
        s32 s1 = 0;
        if (func_0010D340(D_0087F7B0)) {
            s1 = func_000EA5E0(D_0087F7B0)->h;
        }
        func_000EBD50(&v40);
        s32 s0 = func_000ED370();
        func_002F6330(s0, a1, &v40, func_000E77C0(D_0087F7B0), s1);
    } else {
        func_000ED360(a1, 0.0f, 3.0f, 0.0f);
    }
}
