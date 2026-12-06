#include "common.h"
struct Str { unsigned int f; int pad; char* p; };
extern "C" void func_000DCC90(Str*);
extern "C" void func_00232C20(Str*, void*);
extern "C" int func_000FE040(int, char*);
extern "C" void BasicString_AssignCStr(void*, void*);
extern "C" void func_000D2760(Str*, int);
extern "C" char D_007F6AF8[];
extern "C" void func_00407190(char* self, void* a, char b) {
    Str s;
    func_000DCC90(&s);
    func_00232C20(&s, D_007F6AF8);
    int i = 0;
    goto test;
body:
    {
        char* c = (s.f & 1) ? s.p : (char*)&s + 1;
        int v = func_000FE040(*(int*)self, c);
        if (v == *(int*)(*(char**)(self + 8) + (i << 3) + 4)) {
            *(int*)(self + 0x10) = i;
            *(int*)(self + 0x14) = 0;
            BasicString_AssignCStr(self + 0x18, a);
            *(char*)(self + 0x24) = b;
            func_000D2760(&s, -1);
            return;
        }
        i++;
    }
test:
    if (i < *(int*)(self + 0xC)) goto body;
    func_000D2760(&s, -1);
}
