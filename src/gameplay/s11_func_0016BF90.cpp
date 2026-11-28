#include "common.h"
class UnkVirt_0016BF90 { public: virtual void v0(); virtual void v1(); virtual void v2(s32 a); };
struct S {
    char pad[0x170]; s32 f170;
    char p1[4]; UnkVirt_0016BF90 a; char b1[0x1D0 - 0x178 - sizeof(UnkVirt_0016BF90)];
};
extern "C" void func_00168B10(void* p, s32 a);
extern "C" void func_0016BF90(char* s) {
    ((UnkVirt_0016BF90*)(s + 0x178))->v2(*(s32*)(s + 0x170));
    func_00168B10(s + 0x1D0, *(s32*)(s + 0x170));
    func_00168B10(s + 0x208, *(s32*)(s + 0x170));
    ((UnkVirt_0016BF90*)(s + 0x240))->v2(*(s32*)(s + 0x170));
    ((UnkVirt_0016BF90*)(s + 0x298))->v2(*(s32*)(s + 0x170));
    func_00168B10(s + 0x2F0, *(s32*)(s + 0x170));
    func_00168B10(s + 0x328, *(s32*)(s + 0x170));
}
