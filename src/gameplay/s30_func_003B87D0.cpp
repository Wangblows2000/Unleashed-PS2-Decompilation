#include "common.h"
extern "C" char D_0087F7B0[];
extern "C" char* D_00872F48;
extern "C" int func_0010D340(void*);
extern "C" void func_00442CF0(void*);
extern "C" int func_001ED7D0(void*, int, int);
extern "C" void PauseMenu_PlayCloseAnims(void*);
extern "C" void func_00445B30(void*);
extern "C" void* func_001ED9C0(void*);
extern "C" void func_00462940(void*);
extern "C" void func_003B87D0(void* s) {
    if (func_0010D340(D_0087F7B0)) func_00442CF0(s);
    func_001ED7D0(D_00872F48, 0, 0);
    PauseMenu_PlayCloseAnims(s);
    func_00445B30(s);
    func_00462940(func_001ED9C0(D_00872F48));
}
