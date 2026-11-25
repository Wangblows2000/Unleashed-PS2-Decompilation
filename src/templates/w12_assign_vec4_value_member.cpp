// Family template: member-wise assignment of a {vec4 @+0, C_@A0@ @+0x10, D @+0x20} record from `src` into
// `this + 0x10`: four float copies, the out-of-line C assignment func_@A1@(dst, src) (returns C by value; the
// temporary is destroyed at once), then the out-of-line D assignment func_@A2@(dst, src). C_@A0@ is the small
// polymorphic value class of w12_return_value_from_init. Names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_W12_RVALNC_@A0@
#define DEF_W12_RVALNC_@A0@
class C_@A0@ {
public:
    u32 unk0;
    u32 unk4;
    u32 unk8;
    C_@A0@() { unk0 = unk4 = unk8 = 0; }
    virtual ~C_@A0@() {}
    virtual void unk_key();
};
#endif
#ifndef DEF_W12_V4REC
#define DEF_W12_V4REC
struct W12V4f { f32 x, y, z, w; };
#endif
extern "C" C_@A0@ func_@A1@(void* dst, const void* src);
extern "C" void func_@A2@(void* dst, const void* src);
extern "C" void func_@SELF@(u8* self, const u8* src) {
    W12V4f* d = (W12V4f*)(self + 0x10);
    const W12V4f* s = (const W12V4f*)src;
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
    d->w = s->w;
    func_@A1@(self + 0x20, src + 0x10);
    func_@A2@(self + 0x30, src + 0x20);
}
