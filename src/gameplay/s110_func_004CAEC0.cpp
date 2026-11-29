#include "common.h"
extern "C" void* D_0087276C;
extern "C" char* func_00164070();
extern "C" void func_0049E3D0(void*);
extern "C" void func_0049F9F0(void*);
extern "C" void func_000DCC90(void*, void*);
extern "C" void func_0016E760(void*, void*);
extern "C" void func_000D2760(void*, int);
extern "C" void func_0020ADD0(void*);
extern "C" void func_00185AB0(void*, f32);
extern "C" void func_0020A4C0(void*, int);
extern "C" void func_0016E2C0(void*, int);
extern "C" void func_004CAEC0(char* self) {
    char* h = func_00164070();
    *(s32*)(self + 0x78) = -1;
    func_0049E3D0(h);
    if (*(u8*)(h + 0x1418)) func_0049F9F0(h);
    if (*(u8*)(h + 0x12C1)) {
        char obj[0x10];
        func_000DCC90(obj, D_0087276C);
        func_0016E760(h, obj);
        func_000D2760(obj, -1);
    } else if (*(u8*)(h + 0x12C0) == 0) {
        func_0020ADD0(self);
    } else {
        func_00185AB0(h, -1.0f);
        func_0020A4C0(self, 0);
        func_0016E2C0(h, 10);
    }
}
