#include "common.h"
extern "C" void* D_00872F48;
extern "C" char* D_00872CE8;
extern "C" int func_003F09E0(void*);
extern "C" void* func_000D6BD0(unsigned int);
extern "C" char* TItemGet_Construct(void*, void*);
extern "C" int func_000FDA10(int, int);
extern "C" void func_004506B0(char*, int);
extern "C" void func_00450720(char*, int);
extern "C" int func_00420340();
extern "C" int func_00420540(int);
extern "C" void func_001EE180(void*, int);
extern "C" int func_001EE080(void*);
extern "C" void func_00450540(char*, int);
extern "C" u16* func_001EE090(void*, int);
extern "C" void func_004505F0(char*, int, int, int);
extern "C" void func_00450750(char*, int, int);
extern "C" void func_001EE170(void*);
extern "C" void func_00324900(int);
extern "C" int func_001ED970(void*);
extern "C" void func_003A8D80(int, int);
extern "C" void func_003F07A0(char* t) {
    int s2 = func_003F09E0(t);
    int tab[11] = {2, 3, 4, 5, 6, 7, 5, 5, 5, 5, 5};
    char* p = (char*)func_000D6BD0(0x114);
    if (p) p = TItemGet_Construct(p, t);
    *(char**)(t + 0x174) = p;
    p[0x110] = 1;
    func_004506B0(*(char**)(t + 0x174), func_000FDA10(s2, 0));
    func_00450720(*(char**)(t + 0x174), func_000FDA10(s2, 1));
    void* g = D_00872F48;
    func_001EE180(g, func_00420540(func_00420340()));
    int n = func_001EE080(D_00872F48);
    func_00450540(*(char**)(t + 0x174), n);
    int i = 0;
    goto test;
body:
    {
        u16* e = func_001EE090(D_00872F48, i);
        func_004505F0(*(char**)(t + 0x174), i, e[0], e[1]);
        func_00450750(*(char**)(t + 0x174), i, func_000FDA10(s2, tab[e[0]]));
        i++;
    }
test:
    if (i < n) goto body;
    func_001EE170(D_00872F48);
    func_00324900(3);
    D_00872CE8[0x6C] = 1;
    func_003A8D80(func_001ED970(D_00872F48), 1);
    ((u8*)t)[0x170]++;
}
