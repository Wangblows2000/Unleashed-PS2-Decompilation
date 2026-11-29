#include "common.h"
extern "C" {
void func_000D0230(void* p);
void func_000D02D0();
void func_00539F80(void* p, void* a, void* b);
int func_001ED7D0(void*, int, int);
void func_003ACD40(void*);
void func_003B0F00(void*, float);
void func_003B2510(void*, float);
void func_004446F0(void*);
void func_003AAAF0(void*);
void func_004680F0(void*);
}
extern u8 D_00874500[]; extern u8 D_00890FB0[];
extern char* volatile D_00872C08;
extern s8 D_00872C04;
extern void* D_00872F48;
extern "C" int func_003B3DF0(char* self, float x) {
    if (!D_00872C08) {
        if (!D_00872C04) {
            func_000D0230(D_00874500);
            func_00539F80(D_00874500, (void*)func_000D02D0, D_00890FB0);
            D_00872C04 = 1;
        }
        D_00872C08 = (char*)D_00874500;
    }
    int is4 = *(int*)(D_00872C08 + 0x28) == 4;
    if (is4) {
        if (!*(u8*)(self + 0xBFC)) {
            func_003ACD40(self);
            return 0;
        }
        if (!func_001ED7D0(D_00872F48, 0, 0)) func_003B0F00(self, x);
        else func_003B2510(self, x);
        func_004446F0(self);
        func_003AAAF0(self);
        return 0;
    }
    func_004680F0(self);
    return 0;
}
