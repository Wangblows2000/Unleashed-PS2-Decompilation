#include "common.h"
class UnkVirt_001E60D0 { public: virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39(); virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43(); virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47(); virtual void v48(); };
extern "C" int func_001E6A50(void* p);
struct V7 { f32 a, b, c, d, e, f, g; };
struct S : public UnkVirt_001E60D0 { char pad[0x1150 - 4]; V7 v; };
extern "C" void func_001E60D0(S* s, V7* p) {
    if (func_001E6A50(s)) {
        s->v.a = p->a; s->v.b = p->b; s->v.c = p->c; s->v.d = p->d;
        s->v.e = p->e; s->v.f = p->f; s->v.g = p->g;
        s->v48();
    }
}
