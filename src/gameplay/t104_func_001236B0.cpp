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
extern "C" void func_00123C70(O* o);
extern "C" void func_001234F0(O* o, u8 b, PM pm, u8 e);
extern "C" PM D_0075A830;
extern "C" PM D_0075A840;
extern "C" PM D_0075A850;
extern "C" PM D_0075A860;
extern "C" PM D_0075A870;
extern "C" PM D_0075A880;
extern "C" PM D_0075A890;
static inline void emit(O* o, u8 b, PM pm, u8 e) {
    o->state = func_0013C050(o->sub);
    (o->*pm)();
    s32 a = func_00137050(o->lex);
    s32 d = func_00137050(o->lex);
    o->lex->add(a, b, func_00136F20(o->lex, -1), d, e);
}
extern "C" void func_001236B0(O* o) {
    func_00123C70(o);
    for (;;) {
        switch (o->state) {
        case 0x108: func_001234F0(o, 0xF, D_0075A830, 0); continue;
        case '>': func_001234F0(o, 0x28, D_0075A840, 0); continue;
        case '<': func_001234F0(o, 0x28, D_0075A850, 3); continue;
        case 0x10B: func_001234F0(o, 0x28, D_0075A860, 2); continue;
        case 0x10A: func_001234F0(o, 0x28, D_0075A870, 4); continue;
        case 0x109: func_001234F0(o, 0x10, D_0075A880, 0); continue;
        }
        break;
    }
    for (;;) {
        if (o->state != 0x26) break;
        emit(o, 0x12, D_0075A890, 0);
    }
}
