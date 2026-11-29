#include "common.h"
class UnkVirt_0040CCE0 { public: char pad[0x1C]; virtual void v0(); virtual f32 v1(); };
extern "C" char D_0084A2C0[];
extern "C" void func_001FA490(void*, void*);
extern "C" void func_001F9E80(void*, void*);
extern "C" void func_001F9C80(void*, void*);
extern "C" void func_001F93C0(void*, void*);
extern "C" void func_000DB420(void*, void*, void*);
extern "C" int func_0040CE00(void*);
extern "C" void func_001F94D0(void*, f32);
extern "C" void func_001F9760(void*, void*);
struct L { char b40[16]; char b50[16]; char b60[16]; char b70[16]; char pad[0x30]; };
extern "C" int func_0040CCE0(char* self, UnkVirt_0040CCE0* o) {
    L l;
    func_001FA490(l.b70, (char*)o + 0xC0);
    func_001F9E80(l.b70, (char*)o + 0x310);
    func_001F9C80(l.b60, l.b70);
    func_001F93C0(l.b50, l.b60);
    func_000DB420(l.b40, l.b60, l.b50);
    *(void**)(l.b40 + 0xC) = D_0084A2C0;
    *(void**)(l.b50 + 0xC) = D_0084A2C0;
    f32 k = 0.5f * o->v1();
    f32 r = k * (f32)func_0040CE00(o);
    func_001F94D0(l.b60, r);
    *(void**)(self + 0xC) = D_0084A2C0;
    func_001F9760(self, l.b60);
    *(void**)(l.b60 + 0xC) = D_0084A2C0;
    return 0;
}
