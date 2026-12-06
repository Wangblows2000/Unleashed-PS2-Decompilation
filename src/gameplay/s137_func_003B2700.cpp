#include "common.h"
extern "C" char D_007EFF08[], D_007EFF18[], D_007F0A98[], D_007F0AA8[], D_007F0B80[], D_007F04A8[];
extern "C" void func_00681230(void*, char*);
extern "C" int func_00217440(void*, void*, void*);
extern "C" int func_00217530(void*, void*, void*);
extern "C" void func_00217920(void*, void*);
extern "C" void func_00218350(void*, void*, void*);
extern "C" void func_00216E70(void*);
extern "C" void* func_00364F90();
extern "C" void func_00365370(void*, int);
extern "C" void func_00365470(void*, int);
extern "C" void func_000E1FE0(int);
struct CD_00286430 { virtual ~CD_00286430(); unsigned unk4; };
struct CSDLIB_RCPtr_CSDLIB_CScene : CD_00286430 { ~CSDLIB_RCPtr_CSDLIB_CScene() {} };
extern "C" CSDLIB_RCPtr_CSDLIB_CScene func_002194A0(void* s, void* a, void* b, int n);
struct Fl { char pad[0xA34]; u8 b0 : 1; u8 b1 : 1; u8 b2 : 1; u8 b3 : 1; };
extern "C" void func_003B2700(char* self) {
    Fl* fl = (Fl*)self;
    if (!fl->b1) {
        char b50[0x20];
        char b30[0x20];
        func_00681230(b50, D_007EFF08);
        func_00681230(b30, D_007EFF18);
        char* arr[3] = {D_007F0A98, D_007F0AA8, 0};
        if (func_00217440(self + 0x5E4, b50, 0)) {
            for (int i = 0; arr[i]; i++) {
                if (func_00217530(self + 0x628, arr[i], D_007F0B80)) {
                    func_002194A0(self + 0x5E4, b50, b30, 1);
                    func_00217920(self + 0x5E4, b50);
                }
            }
        } else if (func_00217530(self + 0x5E4, b50, b30)) {
            func_00218350(self + 0x5E4, b50, D_007F04A8);
            func_00216E70(self + 0x628);
            func_00216E70(self + 0x5E4);
            *(int*)(self + 0xBF0) = 0;
            fl->b1 = 1;
            if (fl->b2) {
                func_00365370(func_00364F90(), 0);
                func_00365470(func_00364F90(), 1);
            } else if (fl->b3) {
                func_00365370(func_00364F90(), 0);
                func_00365470(func_00364F90(), 4);
            }
            func_000E1FE0(0);
        }
    }
}
