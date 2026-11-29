#include "common.h"
extern "C" void func_001F9760(void*, const void*);
class C_0084A2C0 {
public:
    f32 x, y, z;
    C_0084A2C0(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    C_0084A2C0(const C_0084A2C0& o) { func_001F9760(this, &o); }
    virtual ~C_0084A2C0() {}
};
extern "C" char* func_00164070(char*);
extern "C" f32 func_00164080(char*);
extern "C" C_0084A2C0 func_0016DE60(char*);
extern "C" C_0084A2C0 func_000ED2F0(const C_0084A2C0&, const C_0084A2C0&);
extern "C" f32 func_001F93A0(const C_0084A2C0&);
extern "C" C_0084A2C0 func_000DB420(C_0084A2C0*, const C_0084A2C0&);
extern "C" C_0084A2C0 func_001F93C0(const C_0084A2C0&);
extern "C" C_0084A2C0 func_0016F6D0(const C_0084A2C0&, f32);
extern "C" C_0084A2C0 func_0016F6F0(const C_0084A2C0&, f32);
struct S69 { char pad[0x70]; C_0084A2C0 v70; char pad80[0xA0 - 0x80]; f32 xA0, xA4, xA8; f32 padAC; C_0084A2C0 vB0; C_0084A2C0 vC0; char padD0[0xE0 - 0xD0]; u8 bE0; };
extern "C" void func_006955F0(S69* self) {
    C_0084A2C0 pos = func_0016DE60(func_00164070((char*)self));
    C_0084A2C0 tgt(self->v70);
    f32 len = func_001F93A0(func_000ED2F0(C_0084A2C0(pos.x, 0.0f, pos.z), C_0084A2C0(tgt.x, 0.0f, tgt.z)));
    f32 ty = tgt.y;
    f32 py = pos.y;
    f32 h = 16.0f + ((py > ty) ? py : ty);
    f32 d = len / 26.0f;
    f32 sum = (h - py) + (h - ty);
    f32 r = d * (1.0f - (h - ty) / sum);
    func_000DB420(&self->vB0, C_0084A2C0(0.0f, sum / d, 0.0f));
    func_000DB420(&self->vC0, func_0016F6F0(func_0016F6D0(func_001F93C0(func_000ED2F0(C_0084A2C0(tgt.x, 0.0f, tgt.z), C_0084A2C0(pos.x, 0.0f, pos.z))), len), d));
    self->xA8 = r;
    self->xA0 = d;
    self->xA4 = func_00164080((char*)self);
    self->bE0 = 1;
}
