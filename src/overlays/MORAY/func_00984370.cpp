#include "common.h"
struct CVector_MORAY {
    f32 x;
    f32 y;
    f32 z;
    CVector_MORAY(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    virtual void v0();
    ~CVector_MORAY() {}
};
struct T { u8 p0[0xB64]; void* unkB64; u8 p1[8]; u8 unkB70[4]; };
extern "C" void func_001F9D70(void* a, const CVector_MORAY* b);
extern "C" void func_001FE260(void* a, void* b);
extern "C" void func_00984370(T* s) {
    CVector_MORAY t(0.0f, 7.0f, 0.0f);
    func_001F9D70(s->unkB70, &t);
    func_001FE260(s->unkB64, s->unkB70);
}
