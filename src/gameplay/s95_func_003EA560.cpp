#include "common.h"
class CVector { public: char pad[0xC]; virtual ~CVector() {} };
struct W { char b[0x40]; };
extern "C" void func_001FA490(W* w);
extern "C" CVector func_001F9D00(void* p);
extern "C" CVector func_001F9CF0(void* p);
extern "C" CVector func_0016F6D0(const CVector& a, f32 f);
extern "C" CVector func_000ED300(const CVector& a, const CVector& b);
extern "C" void func_001F9D70(W* w, const CVector& a);
extern "C" void* func_001090D0(void* self, int i);
extern "C" void func_002152F0(void* a, void* b);
extern "C" void func_003EA560(char* self, void* p) {
    W w;
    func_001FA490(&w);
    func_001F9D70(&w, func_000ED300(func_001F9D00(p), func_0016F6D0(func_001F9CF0(p), *(f32*)(self + 0x268))));
    func_002152F0(func_001090D0(self, 0), &w);
    func_002152F0(func_001090D0(self, 1), self + 0xC0);
    func_002152F0(func_001090D0(self, 2), self + 0xC0);
}
