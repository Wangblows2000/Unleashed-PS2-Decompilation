#include "common.h"
class Obj {
public:
    virtual ~Obj();
    virtual void v1(); virtual void v2(); virtual void set(void* q); virtual void v4(); virtual void* find(void* k);
    virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual Obj* get();
    u16 h4; s16 h6;
};
class Log { public: virtual void v0(); virtual void v1(); virtual void v2(); virtual void out(int a, int b, char* s, char* f, int line); };
struct L;
extern "C" void hkErrStream_Construct2(L* l, char* b, int n);
extern "C" void func_00555C20(L* l, char* s);
extern "C" void hkBaseObject_Construct36(L* l, int f);
extern "C" u8 D_0084F1E0[];
struct L { void* vt; char pad[0xC]; L(char* b, int n) { hkErrStream_Construct2(this, b, n); } ~L() { *(void**)this = D_0084F1E0; hkBaseObject_Construct36(this, 0); } };
struct SS { char buf[0x200]; L l; SS() : l(buf, 0x200) {} };
struct R { void* a; Obj* p; char pad[0xB8]; };
extern "C" void func_005D16F0(R* r);
extern "C" void func_005D0B90(void* s, R* r);
extern "C" void* D_00872F58;
extern "C" void* D_00872F60;
extern "C" Log* D_00872F5C;
extern "C" char D_007BE9B0[], D_007BE9D8[], D_0082B1E0[], D_00828E40[];
extern "C" void* func_00552A30(void* p, int a, int b);
extern "C" Obj* hkBinaryPackfileReader_Construct(void* p);
extern "C" Obj* hkMemoryStreamReader_Construct(void* p, void* a, void* b, int n);
extern "C" int func_00657D30(Obj* p, void* k);
extern "C" void* func_00553B80(char* s);
extern "C" char* func_00654FF0(void* a, void* b, int c);
static inline void rel(Obj* o) { if (o->h4) { if (--o->h6 == 0) delete o; } }
extern "C" Obj* func_001F0E10(void* a, void* b, Obj** out) {
    Obj* p = (Obj*)func_00552A30(D_00872F58, 0x88, 6);
    p->h4 = 0x88;
    if (p) p = hkBinaryPackfileReader_Construct(p);
    Obj* q = (Obj*)func_00552A30(D_00872F58, 0x1C, 0x19);
    q->h4 = 0x1C;
    if (q) q = hkMemoryStreamReader_Construct(q, a, b, 2);
    p->set(q);
    if (func_00657D30(p, D_00872F60)) {
        SS ss;
        func_00555C20(&ss.l, D_007BE9B0);
        D_00872F5C->out(1, 0, ss.buf, D_007BE9D8, 0xC6);
    }
    Obj* r = p->get();
    *out = r;
    if (r->h4) r->h6++;
    char* s = func_00654FF0(p->find(func_00553B80(D_0082B1E0)), func_00553B80(D_00828E40), 0);
    rel(q);
    rel(p);
    void* t = *(void**)(*(char**)(**(char***)(s + 0xC) + 8));
    R rr;
    func_005D16F0(&rr);
    func_005D0B90(t, &rr);
    rel(rr.p);
    return rr.p;
}
