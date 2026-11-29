#include "common.h"
class CC_002F69A0 {
public:
    s32 r, g, b;
    f32 f0C, f10, f14, f18;
    s32 i1C;
    CC_002F69A0();
};
struct Col { u8 r, g, b, a; };
struct Inner { void* o; };
struct Holder { Inner* in; };
struct Arg { s32 id; s16 i4; s16 i6; };
extern "C" Holder* D_00872D68;
extern "C" u8 D_00870A58;
extern "C" s32 D_00872DA4;
extern "C" f32 func_00363390(char* p, s32 id);
extern "C" f32 func_00111D50(f32 a, f32 b, f32 t);
extern "C" void func_000F62A0(void* o, const Col* c, s32 n, f32 a, f32 b, f32 d, f32 e);
extern "C" void func_000F6260(void* o);
extern "C" void func_00111890(char* self, Arg* a) {
    f32 t = func_00363390(self + 0x84C, a->id);
    if (*(s32*)(self + 0x2E8) == 0) return;
    CC_002F69A0 p;
    CC_002F69A0* A = a->i4 >= 0 ? &(*(CC_002F69A0**)(self + 0x30C))[a->i4] : (CC_002F69A0*)(self + 0x2EC);
    CC_002F69A0* B = a->i6 >= 0 ? &(*(CC_002F69A0**)(self + 0x30C))[a->i6] : (CC_002F69A0*)(self + 0x2EC);
    p.r = (s32)func_00111D50((f32)A->r, (f32)B->r, t);
    p.g = (s32)func_00111D50((f32)A->g, (f32)B->g, t);
    p.b = (s32)func_00111D50((f32)A->b, (f32)B->b, t);
    p.f0C = func_00111D50(A->f0C, B->f0C, t);
    p.f10 = func_00111D50(A->f10, B->f10, t);
    p.f14 = func_00111D50(A->f14, B->f14, t);
    p.f18 = func_00111D50(A->f18, B->f18, t);
    Inner* in = D_00872D68->in;
    void* o = in ? in->o : 0;
    Col c;
    c.r = p.r; c.g = p.g; c.b = p.b; c.a = D_00870A58;
    func_000F62A0(o, &c, p.i1C, p.f14, p.f18, p.f0C, p.f10);
    func_000F6260(o);
    D_00872DA4 = 1;
}
