#include "common.h"
class RC { public: virtual void v0(); virtual void v1(); s32 ref; };
struct H {
    u32 flags;
    RC* p;
    ~H() { if (flags & 0x8000000) { if (--p->ref == 0) p->v1(); } }
};
struct E4 { s32 x; H a; H b; };
struct E5 { H h; char pad[0xC]; };
class T {
public:
    virtual ~T();
    char pad[0x20];
    s32 n24; E5* a28; s32 n2C; s32 n30;
    s32 n34; H* a38; s32 n3C; H* a40; s32 n44; H* a48; s32 n4C; E4* a50; s32 n54;
};
extern "C" void __dla__FPv_thunk(T*, s32);
extern "C" void SQFunctionProto_vfunc01(T* self) {
    s32 i;
    for (i = 0; i < self->n34; i++) self->a38[i].~H();
    for (i = 0; i < self->n3C; i++) self->a40[i].~H();
    for (i = 0; i < self->n44; i++) self->a48[i].~H();
    for (i = 0; i < self->n4C; i++) self->a50[i].~E4();
    for (i = 0; i < self->n24; i++) self->a28[i].~E5();
    s32 sz = (self->n24 + self->n4C) * 0x14;
    sz += self->n34 * 8;
    sz += 0x60;
    sz += (self->n54 - 1) * 8;
    sz += self->n3C * 8;
    sz += self->n44 * 8;
    sz += self->n2C * 8;
    self->~T();
    __dla__FPv_thunk(self, sz);
}
/* SQFunctionProto_vfunc01 was func_00139890 (address 0x00139890); evidence: analysis/naming/names.csv */
