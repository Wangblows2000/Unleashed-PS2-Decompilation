#include "common.h"
extern "C" void func_001F94C0(void*);
class CVector { public: f32 x, y, z; CVector() { func_001F94C0(this); } virtual ~CVector() {} };
struct R { void* a; u8 b; };
extern "C" int func_001F1AA0();
extern "C" void func_001F13B0(void*, void*);
extern "C" R func_001F1AE0(void*, void*);
struct Arr { char* data; int n; };
extern "C" void func_001F12E0(void* s, Arr* arr) {
    func_001F1AA0();
    int n = arr->n;
    int i = 0;
    goto test;
body:
    {
        char* e = arr->data + i * 48;
        struct P { CVector a; CVector b; char pad[0x18]; } p;
        func_001F13B0(&p.a, e);
        func_001F1AE0(s, &p.a);
    }
    i++;
test:
    if (i < n) goto body;
}
