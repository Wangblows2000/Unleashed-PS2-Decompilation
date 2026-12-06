#include "common.h"
class Sub { public: virtual void a0(); virtual void a1(); virtual void a2(); virtual void a3(); virtual void a4(); virtual void a5(); virtual void a6(); virtual void a7(); virtual void a8(); virtual void a9(); virtual void a10(); virtual void a11(); virtual void a12(); virtual void a13(); virtual void a14(); virtual void a15(); virtual void a16(); virtual void a17(); virtual void a18(); virtual void a19(); virtual void a20(); virtual void a21(); };
class B { public: char pad[0x1C]; virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38(); char pad2[0x114 - 0x20]; Sub* f114; void* f118; char pad3[0x360 - 0x11C]; void* f360; };
extern "C" {
void* func_000D6BD0(unsigned n);
void* CSonicAnimation_Construct(void* p);
void* CLCube_ConstructByKind(void* p, int a, int b);
void* func_002F3960(void* p);
void func_0016AE90(void* o, void* a);
void func_0016AE60(void* o, void* a);
void func_0016A4D0(void* o, int f);
void func_002F39C0(void* p);
void func_0016AD80(B* t) {
    if (!t->f114) {
        void* p = func_000D6BD0(0x270);
        if (p) p = CSonicAnimation_Construct(p);
        t->f114 = (Sub*)p;
        t->f114->a21();
    }
    if (!t->f118) {
        void* p = func_000D6BD0(8);
        if (p) p = CLCube_ConstructByKind(p, 0, 0);
        t->f118 = p;
    }
    void* q = func_000D6BD0(1);
    if (q) q = func_002F3960(q);
    char o[8];
    func_0016AE90(o, q);
    func_0016AE60(o, &t->f360);
    func_0016A4D0(o, -1);
    func_002F39C0(t->f360);
    t->v38();
}
}
