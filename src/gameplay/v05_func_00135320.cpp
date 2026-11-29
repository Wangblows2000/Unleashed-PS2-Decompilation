#include "common.h"
struct Obj { s32 t; void* v; };
class CO_00118E10_001162C0 { public: Obj o; CO_00118E10_001162C0(); ~CO_00118E10_001162C0(); };
class CO_00118DB0_001162C0 { public: Obj o; CO_00118DB0_001162C0(void* p); ~CO_00118DB0_001162C0(); };
struct Ins { s32 arg1; u8 op; u8 arg0; u8 arg2; u8 arg3;
    void set(int o, int a0, int a1, int a2, int a3) { op = o; arg0 = a0; arg1 = a1; arg2 = a2; arg3 = a3; } };
struct SS { char pad[0x80]; void* ss; };
struct FS { char pad[0x20]; u8 varparams; char pad2[0x3C - 0x21]; char functions[4]; s32 nfunctions; char pad3[0x88 - 0x44]; Obj name; char sourcename[8]; };
struct C { s32 tok; FS* fs; char sourcename[8]; char lex[8]; s32 prevtoken; s32 currentline; s32 lasttokenline; char pad[0x58 - 0x24]; u8 lineinfo; char pad2[0x150 - 0x59]; SS* vm; };
extern "C" s32 func_0013C050(void* lex);
extern "C" void func_00126960(C* c, const char* m, ...);
extern "C" void func_00126AE0(C* c);
extern "C" FS* func_00139110(FS* fs, void* ss);
extern "C" void func_0011A890(void* d, void* s);
extern "C" Obj D_00872DC0;
extern "C" Obj func_001386C0(FS* fs, const char* s, int n);
extern "C" void func_00138000(FS* fs, Obj* o);
extern "C" void func_00118C60(void* d, void* s);
extern "C" Obj func_00126540(C* c, int tok);
extern "C" void func_0012D7A0(Obj* d, Obj* s);
extern "C" void func_001377F0(FS* fs, Obj* o);
extern "C" void func_0012B1A0(C* c);
extern "C" void func_00138130(FS* fs, s32 line, u8 li, int f);
extern "C" void func_00126930(FS* fs, int op, int a0, int a1, int a2, int a3);
extern "C" void func_00137210(FS* fs, int n);
extern "C" void* func_001387D0(FS* fs);
extern "C" void func_0012B0E0(void* v, CO_00118DB0_001162C0* o);
extern "C" void func_001391D0(FS* fs);
extern "C" s32 func_00136F20(FS* fs, int n);
extern "C" void func_00138220(FS* fs, Ins* i);
extern "C" char D_007AB3E0[], D_007AB748[], D_007AB738[], D_007AB720[], D_007AB700[];
static inline Obj Expect(C* c, int tok) {
    if (c->tok != tok) func_00126960(c, D_007AB3E0, tok);
    CO_00118E10_001162C0 ret;
    func_00126AE0(c);
    return ret.o;
}
static inline void CreateFunction(C* c, Obj* name) {
    FS* fs = func_00139110(c->fs, c->vm->ss);
    func_0011A890(&fs->name, name);
    Obj paramname;
    func_00138000(fs, &func_001386C0(c->fs, D_007AB748, -1));
    func_00118C60(fs->sourcename, c->sourcename);
    while (c->tok != ')') {
        if (c->tok == 0x138) {
            fs->varparams = 1;
            func_00126AE0(c);
            if (c->tok != ')') func_00126960(c, D_007AB738);
            break;
        } else {
            func_0012D7A0(&paramname, &func_00126540(c, 0x102));
            func_00138000(fs, &paramname);
            if (c->tok == ',') func_00126AE0(c);
            else if (c->tok != ')') func_00126960(c, D_007AB720);
        }
    }
    func_00126540(c, ')');
    if (c->tok == ':') {
        func_00126AE0(c);
        func_00126540(c, '(');
        while (c->tok != ')') {
            func_0012D7A0(&paramname, &func_00126540(c, 0x102));
            func_001377F0(fs, &paramname);
            if (c->tok == ',') func_00126AE0(c);
            else if (c->tok != ')') func_00126960(c, D_007AB700);
        }
        func_00126AE0(c);
    }
    FS* cur = c->fs;
    c->fs = fs;
    func_0012B1A0(c);
    func_00138130(fs, c->prevtoken == '\n' ? c->lasttokenline : c->currentline, c->lineinfo, 1);
    func_00126930(fs, 0x13, -1, 0, 0, 0);
    func_00137210(fs, 0);
    void* f = func_001387D0(fs);
    c->fs = cur;
    func_0012B0E0(c->fs->functions, &CO_00118DB0_001162C0(f));
    func_001391D0(c->fs);
}
extern "C" void func_00135320(C* c, int ftype) {
    Ins i;
    c->tok = func_0013C050(c->lex);
    Expect(c, '(');
    CreateFunction(c, &D_00872DC0);
    s32 n = c->fs->nfunctions;
    s32 t = func_00136F20(c->fs, -1);
    FS* f = c->fs;
    i.set(0x30, t, n - 1, ftype == 0x11D ? 0 : 1, 0);
    func_00138220(f, &i);
}
