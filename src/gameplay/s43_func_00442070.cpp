#include "common.h"
class CVector { public: f32 x, y, z; virtual ~CVector() {} };
struct P { f32 x, y, z, w; char pad[0x30]; };
extern "C" void func_001FA490(void*, void*);
extern "C" CVector func_001F9D00(void*);
extern "C" void func_001F9D70(void*, void*);
extern "C" int func_00442070(char* t, char* s) {
    P buf;
    func_001FA490(&buf, t + 0xC0);
    { CVector v = func_001F9D00(t + 0x250);
    func_001F9D70(&buf, &v); }
    func_001FA490(*(void**)(s + 0x10), &buf);
    return 1;
}
