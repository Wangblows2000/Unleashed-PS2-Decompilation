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
extern "C" void func_001234F0(O* o, u8 b, PM pm, u8 e) {
    o->state = func_0013C050(o->sub);
    (o->*pm)();
    s32 a = func_00137050(o->lex);
    s32 d = func_00137050(o->lex);
    o->lex->add(a, b, func_00136F20(o->lex, -1), d, e);
}
