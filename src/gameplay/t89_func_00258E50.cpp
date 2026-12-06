#include "common.h"
extern "C" void func_000DCC90(void*, void*);
extern "C" void func_000D2760(void*, s32);
struct CO_000DCC90_000D2760 {
    char b[0xC];
    CO_000DCC90_000D2760(void* s) { func_000DCC90(this, s); }
    ~CO_000DCC90_000D2760() { func_000D2760(this, -1); }
};
struct P5 { u8 b0; u8 b1; char pad2[2]; void* f4; char pad8[0xC]; s32 f14; };
class CC_CObjGrindPath {
public:
    char pad[0x1C];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18();
    virtual void v19(void* a, void* b, void* c, s32 d, u8 e);
    CC_CObjGrindPath(void* a, const CO_000DCC90_000D2760& b, const CO_000DCC90_000D2760& c, void* d, u8 e);
    char rest[0x170 - 0x20];
};
struct S { s32 f0; s32 f4; CC_CObjGrindPath** f8; char padC[0x10]; char f1C[4]; };
extern "C" void func_000D71D0(S*, CC_CObjGrindPath**, s32, CC_CObjGrindPath**);
extern "C" void func_00258E50(S* s, void* a, void* b, void* c, P5* d, void* e) {
    CC_CObjGrindPath* p = new CC_CObjGrindPath(s->f1C, CO_000DCC90_000D2760(b), CO_000DCC90_000D2760(d->f4), e, d->b1);
    p->v19(a, s->f1C, c, d->f14, d->b0);
    func_000D71D0(s, s->f8 + s->f4, 1, &p);
}
