#include "common.h"
extern "C" char D_007F1978[];
extern "C" char D_007F1980[];
extern "C" char D_007F1990[];
extern "C" char D_007F1998[];
extern "C" char D_007F19A0[];
extern "C" char D_007F19A8[];
extern "C" char D_007F19B8[];
extern "C" char D_007F19C8[];
extern "C" char D_007F19D8[];
extern "C" char D_007F19E8[];
extern "C" char D_007F19F8[];
extern "C" char D_007F1A08[];
extern "C" char D_007F1A18[];
extern "C" char D_007F1A28[];
extern "C" char D_007F1A30[];
extern "C" char D_007F1A38[];
extern "C" char D_007F1A40[];
extern "C" char D_007F1A50[];
extern "C" char D_007F1A60[];
extern "C" char D_007F1A70[];
extern "C" char D_007F1A80[];
extern "C" char D_007F1A90[];
extern "C" char D_007F1AA0[];
extern "C" char D_007F1AB0[];
extern "C" char D_007F1AC0[];
extern "C" char D_007F1AD0[];
extern "C" char D_007F1AE0[];
extern "C" void* D_00872F48;
extern "C" int func_001ED7D0(void*, int, int);
extern "C" void func_00218A70(void*, void*, void*, int);
extern "C" void func_003B9100(char* self) {
    int r = func_001ED7D0(D_00872F48, 0, 0);
    char* arr1[3] = { D_007F1978, D_007F1980, 0 };
    int i;
    int f = r != 0;
    i = 0;
    goto t1;
b1:
    func_00218A70(self + 0x3A8, D_007F1AC0, arr1[i], f);
    i++;
t1:
    if (arr1[i]) goto b1;
    char* arr2[12] = { D_007F1990, D_007F1998, D_007F19A0, D_007F19A8, D_007F19B8, D_007F19C8, D_007F19D8, D_007F19E8, D_007F19F8, D_007F1A08, D_007F1A18, 0 };
    i = 0;
    goto t2;
b2:
    func_00218A70(self + 0x3A8, D_007F1AD0, arr2[i], f);
    i++;
t2:
    if (arr2[i]) goto b2;
    char* arr3[12] = { D_007F1A28, D_007F1A30, D_007F1A38, D_007F1A40, D_007F1A50, D_007F1A60, D_007F1A70, D_007F1A80, D_007F1A90, D_007F1AA0, D_007F1AB0, 0 };
    i = 0;
    goto t3;
b3:
    func_00218A70(self + 0x3A8, D_007F1AE0, arr3[i], f);
    i++;
t3:
    if (arr3[i]) goto b3;
}
