#include "common.h"
class CVector { public: f32 x, y, z; virtual ~CVector() {} };
class UnkVirt_00428D00 { public: virtual void v0(); virtual void v1(); };
struct S { char pad[0x210]; char a[0x20]; UnkVirt_00428D00 o; char pad2[0x270 - 0x234]; char b[0x10]; };
extern "C" CVector func_000DB420(void* a, void* b);
extern "C" void func_00428D00(S* s) {
    s->o.v1();
    func_000DB420(s->a, s->b);
}
