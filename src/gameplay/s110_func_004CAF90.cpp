#include "common.h"
extern "C" f32 D_00873930;
extern "C" void* D_00872768;
extern "C" char* func_00164070();
extern "C" s32 func_0049C900(void*, int, f32);
extern "C" void func_0020AEC0(void*);
extern "C" s32 func_0016E260(void*);
extern "C" s32 func_00167510(void*, void*, void*, int);
extern "C" f32 func_00167660(s32);
extern "C" void func_0018FDB0(void*, f32);
extern "C" void func_000DCC90(void*, void*);
extern "C" void func_0016E760(void*, void*);
extern "C" void func_000D2760(void*, int);
extern "C" void func_004CAF90(char* self) {
    char* h = func_00164070();
    u32 obj[3];
    if (*(s32*)(self + 0x78) == -1) {
        *(s32*)(self + 0x78) = func_0049C900(h, 4, 1.0f);
    }
    if (*(u8*)(h + 0x12C0) == 0) {
        func_0020AEC0(self);
    } else if (func_0016E260(h)) {
        s32 a;
        f32 b;
        f32 t;
        if (func_00167510(*(void**)(h + 0x14D8), &a, &b, 0x15B)) {
            t = b * func_00167660(a);
        } else {
            t = D_00873930;
        }
        func_0018FDB0(h, t);
        func_000DCC90(obj, D_00872768);
        func_0016E760(h, obj);
        func_000D2760(obj, -1);
    }
}
