#include "common.h"
struct O;
typedef void (O::*PM)();
struct Tok { s32 a; u8 b; u8 c; u8 d; u8 e; };
struct Lex;
extern "C" s32 func_00137050(Lex* p);
extern "C" u8 func_00136F20(Lex* p, s32 n);
extern "C" void func_00138220(Lex* p, Tok* t);
struct Lex {
    void add(s32 a, u8 b, u8 c, u8 d, u8 e) {
        Tok t;
        t.c = c; t.b = b; t.a = a; t.d = d; t.e = e;
        func_00138220(this, &t);
    }
};
struct O { s32 state; Lex* lex; char pad[8]; char sub[1]; };
extern "C" s32 func_0013C050(void* p);
extern "C" void func_001236B0(O* o);
extern "C" void func_001234F0(O* o, u8 b, PM pm, u8 e);
extern "C" PM D_0075A8A0;
extern "C" PM D_0075A8B0;
static inline void emit(O* o, u8 b, PM pm, u8 e) {
    o->state = func_0013C050(o->sub);
    (o->*pm)();
    s32 a = func_00137050(o->lex);
    s32 d = func_00137050(o->lex);
    o->lex->add(a, b, func_00136F20(o->lex, -1), d, e);
}
extern "C" void func_001233F0(O* o) {
    func_001236B0(o);
    for (;;) {
        if (o->state != 0x5E) break;
        func_001234F0(o, 0x12, D_0075A8A0, 3);
    }
    for (;;) {
        if (o->state != 0x7C) break;
        emit(o, 0x12, D_0075A8B0, 2);
    }
}
