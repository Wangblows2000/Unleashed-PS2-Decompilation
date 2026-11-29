#include "common.h"
// Expression parser, additive level (TENTATIVE): parses a term (func_00132DE0); multiplicative operators
// left over are folded by func_001234F0; then each '+'/'-' reads the next token, parses the right side
// (func_00123FC0) and emits a binary-op record (kind 0x11) via func_00138220.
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
struct O {
    s32 state; Lex* lex; char pad[8]; char sub[1];
    void func_00132DE0();
    void func_00123FC0();
};
extern "C" s32 func_0013C050(void* p);
extern "C" void func_001234F0(O* o, u8 b, PM pm, s32 e);
inline void binop(O* o, u8 b, PM pm, u8 e) {
    o->state = func_0013C050(o->sub);
    (o->*pm)();
    s32 a = func_00137050(o->lex);
    s32 d = func_00137050(o->lex);
    o->lex->add(a, b, func_00136F20(o->lex, -1), d, e);
}
extern "C" void func_00123E90(O* o) {
    o->func_00132DE0();
    for (;;) {
        switch (o->state) {
        case '*':
        case '/':
        case '%':
            func_001234F0(o, 0x11, &O::func_00132DE0, o->state);
            continue;
        }
        break;
    }
    for (;;) {
        s32 t = o->state;
        switch (t) {
        case '+':
        case '-':
            break;
        default:
            return;
        }
        binop(o, 0x11, &O::func_00123FC0, t);
    }
}
