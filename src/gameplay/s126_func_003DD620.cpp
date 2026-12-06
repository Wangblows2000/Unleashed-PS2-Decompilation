#include "common.h"
extern "C" void HeapStack_Push(int);
extern "C" void HeapStack_Pop();
extern "C" void LoadNcpFilesFromArchive(int, int);
extern "C" int func_00222FE0(int, void*);
extern "C" void func_00216E00(void*, int);
extern "C" void func_00216F00(void*);
extern "C" void func_00217140(void*);
extern "C" void func_00217220(void*);
extern "C" void func_002178B0(void*, void*);
extern "C" void func_00681230(void*, void*, int, int);
extern "C" void func_00218350(void*, void*, int);
extern "C" u8 D_007F48A0[];
extern "C" u8 D_007F48B0[];
extern "C" u8 D_007F48C0[];
extern "C" u8 D_007F48D0[];
extern "C" u8 D_007F48E0[];
extern "C" u8 D_007F48F0[];
extern "C" u8 D_007F48F8[];
extern "C" u8 D_007F4908[];
extern "C" void func_003DD620(char* t, int a) {
    HeapStack_Push(6);
    LoadNcpFilesFromArchive(*(int*)(t + 0x514), a);
    HeapStack_Pop();
    int x = func_00222FE0(*(int*)(t + 0x514), D_007F48D0);
    func_00216E00(t + 0x4FC, x);
    func_00216F00(t + 0x4FC);
    func_00217140(t + 0x4FC);
    func_00217220(t + 0x4FC);
    func_002178B0(t + 0x4FC, D_007F48E0);
    u8* arr[4] = { D_007F48A0, D_007F48B0, D_007F48C0, 0 };
    char buf[0x20];
    a = 0;
    do {
        int j = 0;
        goto test;
    body:
        func_00681230(buf, D_007F48F0, (int)arr[j], a + 5);
        func_00218350(t + 0x4FC, buf, 0);
        func_002178B0(t + 0x4FC, buf);
        j++;
    test:
        if ((int)arr[j]) goto body;
        a++;
    } while (a < 4u);
    func_002178B0(t + 0x4FC, D_007F48F8);
    func_002178B0(t + 0x4FC, D_007F4908);
    func_00218350(t + 0x4FC, D_007F48F8, 0);
    func_00218350(t + 0x4FC, D_007F4908, 0);
}
