#include "common.h"
extern "C" char D_007F1870[], D_007F1880[], D_007F18F0[], D_007F1968[], D_007F1970[];
extern "C" u8 D_0087F7B0[];
extern "C" void* D_00872F48;
extern "C" void func_000DCC90(void* t, void* s);
extern "C" void func_00312420(void* t, s8 c);
extern "C" void func_000D2760(void* t, int f);
extern "C" void func_003B9E40(void*);
extern "C" int func_00217440(void*, void*, void*);
extern "C" int func_00217530(void*, void*, void*);
extern "C" void func_00218350(void*, void*, void*);
extern "C" int func_0010D340(void*);
extern "C" void func_00442CF0(void*);
extern "C" int func_001ED7D0(void*, int, int);
extern "C" void PauseMenu_PlayCloseAnims(void*);
extern "C" void func_00445B30(void*);
extern "C" void* func_001ED9C0(void*);
extern "C" void func_00462940(void*);
extern "C" void func_003B9260(void*);
extern "C" void PauseMenu_UpdateCursorInput(void*);
extern "C" void func_003B83E0(void*);
struct S16 { u32 w0; char c[4]; u32 p; };
#define CSTR(t) ((t.w0 & 1) ? (void*)t.p : (void*)((char*)&t + 1))
extern "C" void func_003B8B50(char* self) {
    if (*(u8*)(self + 0xD2E)) {
        func_003B9E40(self);
        return;
    }
    if ((u8)func_00217440(*(void**)(self + 0x874), D_007F1870, D_007F1880)) {
        S16 t;
        func_000DCC90(&t, D_007F18F0);
        func_00312420(&t, (s8)(*(int*)(self + 0xD1C) + 0x31));
        if (func_00217530(*(void**)(self + 0x874), CSTR(t), D_007F1968)) {
            func_00218350(*(void**)(self + 0x874), CSTR(t), D_007F1970);
            if (*(int*)(self + 0xD1C) == 0) {
                if (func_0010D340(D_0087F7B0)) func_00442CF0(self);
                func_001ED7D0(D_00872F48, 0, 0);
                PauseMenu_PlayCloseAnims(self);
                func_00445B30(self);
                func_00462940(func_001ED9C0(D_00872F48));
            } else {
                func_003B9260(self);
            }
        }
        func_000D2760(&t, -1);
        if (!*(u8*)(self + 0xD2C)) {
            PauseMenu_UpdateCursorInput(self);
            func_003B83E0(self);
        }
    }
}
