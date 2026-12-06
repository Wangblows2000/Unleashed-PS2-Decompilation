#include "common.h"
extern "C" u8 D_00850EF0[];
extern "C" void TObject_Construct(void* s, int a);
extern "C" void func_00107A30(void* s);
extern "C" void func_000D2930(void* s);
extern "C" void func_00242C80(void* s, void* a, void* b, void* c, u8 d, int e);
extern "C" void func_000E5580(void* s, int a);
extern int D_0087131C;
extern char* D_00872D68;
extern "C" char* func_00242B80(char* s, int a1, int a2, int a3, void* t0, void* t1, u8 t2, int t3) {
    TObject_Construct(s, a2);
    *(void**)(s + 0x1C) = D_00850EF0;
    func_00107A30(s + 0xD0);
    func_000D2930(s + 0x140);
    *(int*)(s + 0x17C) = a1;
    *(int*)s = D_0087131C;
    char* v = *(char**)(D_00872D68 + 0x1C) + 0xD0;
    void* p;
    if (a3 == -1) p = 0;
    else p = *(void**)(*(char**)(v + 8) + a3 * 12 + 8);
    func_00242C80(s, p, t0, t1, t2, t3);
    func_000E5580(s, 5);
    return s;
}
