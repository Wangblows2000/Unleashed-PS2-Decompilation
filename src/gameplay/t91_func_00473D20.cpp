#include "common.h"
extern "C" u8 D_0085A3C0[];
extern "C" u8 D_0085A3F0[];
extern "C" u8 D_0084A2C0[];
extern "C" u8 D_0085A460[];
extern "C" char D_00897F20[];
extern "C" s32 D_008737EC;
extern "C" u8 D_008737E8;
extern "C" void func_004CC890(void* p, s32 f);
extern "C" void func_004CB7C0(void* p, s32 f);
extern "C" void func_00474590(char* p);
extern "C" void func_00473FF0(char* p);
extern "C" void func_000FAF80(char* p);
extern "C" void func_00488FF0(char* p, s32 f);
extern "C" void func_004CC700(char* p, s32 f);
extern "C" void func_000D2850(char* p, s32 f);
extern "C" void func_000F4F80(char* p, s32 f);
extern "C" void func_004E1FE0(char* p, s32 f);
extern "C" void func_000D6BF0(void* p);
extern "C" char* func_00473D20(char* p, s16 flag) {
    if (p) {
        *(void**)(p + 0x1C) = D_0085A3C0;
        *(void**)(p + 0x48) = D_0085A3F0;
        func_004CC890(*(void**)(p + 0x664), 1);
        func_004CB7C0(*(void**)(p + 0x5A8), 1);
        func_00474590(p);
        func_00473FF0(p);
        if (*(u8*)(p + 0x4D0)) {
            if (D_008737EC > 0) {
                if (--D_008737EC == 0) {
                    func_000FAF80(D_00897F20);
                    D_008737E8 = 0;
                }
                *(u8*)(p + 0x4D0) = 0;
            }
        }
        func_00488FF0(p + 0x680, -1);
        func_004CC700(p + 0x650, -1);
        if (p + 0x630) *(void**)(p + 0x63C) = D_0084A2C0;
        if (p + 0x5C0) {
            if (p + 0x5E0) *(void**)(p + 0x5EC) = D_0084A2C0;
        }
        func_000D2850(p + 0x57C, -1);
        char* b = p + 0x504;
        if (b) {
            *(void**)(p + 0x504) = D_0085A460;
            func_000F4F80(b, 0);
        }
        func_004E1FE0(p, 0);
        if (flag > 0) func_000D6BF0(p);
    }
    return p;
}
