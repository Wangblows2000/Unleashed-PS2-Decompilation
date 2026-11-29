#include "common.h"

extern "C" s32* D_00872D68;
extern "C" s32 D_00873234;
extern "C" s8 D_00872CEC;
extern "C" u8 D_0087C600[];
extern "C" u8 D_002AF400[];
extern "C" u8 D_00898770[];
struct R { char pad[4]; s32 f4; };
extern "C" void func_000FCCB0(s32);
extern "C" void func_004D59D0(s32);
extern "C" void func_002AF3C0(void*);
extern "C" void func_00539F80(void*, void*, void*);
extern "C" R* func_002AFD00(s32, s32);
extern "C" void func_000DE390();
extern "C" void func_002430A0(s32);
extern "C" void func_000DE2A0();
extern "C" void func_004D5800(s32);
extern "C" void func_000DE2F0();
extern "C" void func_004D5890(s32);
extern "C" void func_000DE340();
extern "C" void func_004D5920(s32);
extern "C" void func_004D5DC0(s32);
extern "C" void func_004D6FE0(char* s) {
    if (*(u8*)(s + 0x4C) == 0) return;
    func_000FCCB0(*D_00872D68);
    func_004D59D0(*(s32*)(s + 0x50));
    if (*(s32*)(s + 0x58) != -1) {
        if (D_00873234 == 0) {
            if (D_00872CEC == 0) {
                func_002AF3C0(D_0087C600);
                func_00539F80(D_0087C600, D_002AF400, D_00898770);
                D_00872CEC = 1;
            }
            D_00873234 = (s32)D_0087C600;
        }
        s32 v = func_002AFD00(D_00873234, *(s32*)(s + 0x58))->f4;
        func_000DE390();
        func_002430A0(v);
    }
    func_000DE2A0();
    func_004D5800(*(s32*)(s + 0x50));
    func_000DE2F0();
    func_004D5890(*(s32*)(s + 0x50));
    func_000DE340();
    func_004D5920(*(s32*)(s + 0x50));
    func_004D5DC0(*(s32*)(s + 0x50));
}
