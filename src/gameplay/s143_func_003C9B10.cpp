#include "common.h"
extern "C" int D_0087F7B0[];
extern "C" char D_007F29D8[], D_007F29E0[];
extern void* D_00872F48;
extern void* D_00871D68;
extern "C" int func_0010D300(int*);
extern "C" int func_00217530(int, char*, char*);
extern "C" int func_001ED7D0(void*, int, int);
extern "C" void func_000D9530(void*);
extern "C" int func_0051EE30(int, void*);
extern "C" void func_003CA9B0(void*);
extern "C" void func_003CAA20(void*, void*);
extern "C" void func_00525760(int, int);
extern "C" void func_00525A30(int, void*, int, f32);
extern "C" void func_003CA9F0(void*);
extern "C" void func_003C9B10(char* t) {
    if (func_0010D300(D_0087F7B0)) {
        if (D_0087F7B0[0] == 0x2E) {
            if (D_0087F7B0[3] != 0) return;
            if (func_00217530(*(int*)(t + 0x87C), D_007F29D8, D_007F29E0)) return;
        }
        if (*(u8*)(t + 0xBFC)) {
            if (!func_001ED7D0(D_00872F48, 0, 0)) func_000D9530(t + 0xD58);
            else func_000D9530(t + 0xD40);
            int ok = func_0051EE30(0, D_00871D68) >= 0;
            if (ok) {
                func_003CA9B0(t);
                func_003CAA20(t, D_00871D68);
                func_00525760(2, 1);
                func_00525A30(1, t + 0x1040, 4, -1.0f);
                func_001ED7D0(D_00872F48, 0, 0);
                func_00525A30(1, t + 0xD70, 4, -1.0f);
                func_00525A30(1, t + 0xDC0, 4, -1.0f);
                func_00525A30(1, t + 0xE10, 4, -1.0f);
                func_00525A30(1, t + 0xE60, 4, -1.0f);
                func_00525A30(1, t + 0xEB0, 4, -1.0f);
                func_003CA9F0(t);
            }
        }
    }
}
