#include "common.h"
struct Str { int b[3]; };
struct TN { const char* p; TN() {} TN(const char* q) : p(q) {} };
struct Desc { char a; char name[0x10F]; };
struct Ty { int a; int type; int pad[4]; };
struct Rec { int v; int type; int z; void* get; u16 k; s16 o; const char* tn; };
extern "C" char D_007C77A0[], D_007C7790[], D_007C7788[], D_007C7780[], D_007C7778[], D_007C7770[], D_007C7768[];
extern "C" char D_007F7340[];
extern "C" void func_0040EC00();
extern "C" void func_001F3F50();
extern "C" void func_001F3FD0();
extern "C" int func_001F4F10(void* c, char* n, Rec** r, int z);
extern "C" void func_001F4E40(void* c, char* n, int sz, int z);
extern "C" void* func_001F5C00();
extern "C" void func_001F5340(Str* s, void* a, char* b);
extern "C" int func_001F4B40(Str* s);
extern "C" void func_001F5B10(Str* s);
extern "C" void SquirrelObject_OperatorAssign(Str* s, Str* t);
extern "C" void SquirrelObject_Destruct(Str* s, int f);
extern "C" void SquirrelObject_CopyConstruct(Str* s, void* a);
extern "C" void SqObject_RawSetStringObject(Str* s, char* a, Str* b);
extern "C" void func_001F4BE0(Str* s, void (*f)(), TN t);
extern "C" void func_001F4A20(Str* s, void* c);
extern "C" int func_001F5230(Str* s, char* a);
extern "C" void CreateFunction_InObject(Str* r, Str* s, void (*f)(), char* a, char* b);
extern "C" void func_001F4940(void* c, Str* s);
extern "C" void SqPlus_RegisterInstanceVar_CMainSeqManager(void* ctx, int v, const char* src, int o) {
    TN tn;
    Rec* r;
    Str m, t1, t2, t3, s, t5, t6;
    Ty ty;
    Desc d;
    char* n = d.name;
    r = 0;
    d.a = 0;
    n[0] = 0;
    n[0] = '_';
    n[1] = 'v';
    int i;
    for (i = 0; (bool)src[i] && i < 0xFF; i++) n[i + 2] = src[i];
    n[i + 2] = 0;
    if (!func_001F4F10(ctx, n, &r, 0)) {
        func_001F4E40(ctx, n, 0x18, 0);
        func_001F4F10(ctx, n, &r, 0);
    }
    Rec* q = r;
    s16 off = o;
    tn.p = D_007F7340;
    void (*get)() = func_0040EC00;
    int* pt = &ty.type;
    *pt = 7;
    func_001F5340(&s, func_001F5C00(), D_007C77A0);
    if (func_001F4B40(&s)) {
        func_001F5B10(&t6);
        SquirrelObject_OperatorAssign(&s, &t6);
        SquirrelObject_Destruct(&t6, -1);
        SquirrelObject_CopyConstruct(&t5, func_001F5C00());
        SqObject_RawSetStringObject(&t5, D_007C7790, &s);
        SquirrelObject_Destruct(&t5, -1);
    }
    func_001F4BE0(&s, get, tn);
    SquirrelObject_Destruct(&s, -1);
    q->v = v;
    q->type = *pt;
    q->z = 0;
    q->get = (void*)get;
    q->k = 0x60;
    q->o = off;
    q->tn = tn.p;
    func_001F4A20(&m, ctx);
    if (!func_001F5230(&m, D_007C7788)) {
        func_001F5B10(&t1);
        SquirrelObject_OperatorAssign(&m, &t1);
        SquirrelObject_Destruct(&t1, -1);
        CreateFunction_InObject(&t2, &m, func_001F3F50, D_007C7780, D_007C7778);
        SquirrelObject_Destruct(&t2, -1);
        CreateFunction_InObject(&t3, &m, func_001F3FD0, D_007C7770, D_007C7768);
        SquirrelObject_Destruct(&t3, -1);
        func_001F4940(ctx, &m);
    }
    SquirrelObject_Destruct(&m, -1);
}
/* SqPlus_RegisterInstanceVar_CMainSeqManager was func_00410710 (address 0x00410710); evidence: analysis/naming/names.csv */
