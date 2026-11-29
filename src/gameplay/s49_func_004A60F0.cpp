#include "common.h"
class UnkVirt_004A60F0 { public: virtual void v0(); virtual void v1(); virtual void v2(int); };
extern "C" char* func_000FDA10(char*, int);
extern "C" void func_000DA520(char*, char*, char*);
extern "C" void func_004A60F0(char* self, char* a) {
    func_000FDA10(func_000FDA10(a, 0), 6);
    char* r = func_000FDA10(func_000FDA10(a, 0), 6);
    ((UnkVirt_004A60F0*)(self + 0x840))->v2(*(int*)(r + 0x14));
    func_000DA520(self + 0x4B0, self + 0x840, func_000FDA10(a, 1));
}
