#include "common.h"
struct V4 { f32 x; f32 y; f32 z; f32 w; };
struct P { u8 p0[0x10]; f32 unk10; u8 p1[0xC]; V4 unk20; V4 unk30; };
struct T { u8 p0[0x1D4]; P* unk1D4; };
extern "C" void func_0099A8C0(T* s, f32 v) {
    P* p = s->unk1D4;
    p->unk20.x = 0.0f;
    p->unk20.y = v;
    p->unk20.z = 0.0f;
    p->unk20.w = 0.0f;
    p->unk20.w = p->unk10;
    p = s->unk1D4;
    p->unk30.x = 0.0f;
    p->unk30.y = 2.0f * v;
    p->unk30.z = 0.0f;
    p->unk30.w = 0.0f;
    p->unk30.w = p->unk10;
    s->unk1D4->unk10 = 1.3f * v;
}
