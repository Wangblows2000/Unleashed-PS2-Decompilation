#include "common.h"
class Obj91 { public: virtual ~Obj91(); };
class Cnt91 { public: virtual ~Cnt91(); u16 h4; s16 h6; };
class C_0084A2C0 { public: f32 x, y, z; virtual ~C_0084A2C0() {} };
struct S91 { char pad[0x24]; Cnt91* a; Obj91* b; char pad2[4]; C_0084A2C0 vec; };
extern "C" void* D_00872F48;
extern "C" u8 D_0084A2C0[];
extern "C" void func_001ECFC0(void* g, Obj91* o);
extern "C" void func_000D6BF0(void* p);
extern "C" S91* CVector_Destruct66(S91* self, s16 flag) {
    if (self) {
        if (self->b) {
            func_001ECFC0(D_00872F48, self->b);
            if (self->b) { delete self->b; self->b = 0; }
        }
        Cnt91* c = self->a;
        if (c) {
            if (c->h4) {
                if (--c->h6 == 0) delete c;
            }
            self->a = 0;
        }
        char* v = (char*)self + 0x30;
        if (v) *(void**)((char*)self + 0x3C) = D_0084A2C0;
        if (flag > 0) func_000D6BF0(self);
    }
    return self;
}
/* CVector_Destruct66 was func_0035DA90 (address 0x0035DA90); evidence: analysis/naming/names.csv */
