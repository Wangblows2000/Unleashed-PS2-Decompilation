#include "common.h"
class RC { public: virtual void v0(); virtual void v1(); int rc; };
union UV { RC* p; f32 f; };
struct OP {
    u32 type; UV v;
    OP() { type = 0x1000001; v.p = 0; }
    OP(RC* s) { v.p = s; type = 0x8000010; if (type & 0x8000000) v.p->rc++; }
    ~OP() { if (type & 0x8000000) { if (--v.p->rc == 0) v.p->v1(); } }
    OP& operator=(const OP& o) {
        f32 of = v.f;
        f32 nf = o.v.f;
        u32 old = type;
        v.f = nf;
        u32 nt = o.type;
        type = nt;
        if (nt & 0x8000000) v.p->rc++;
        if (old & 0x8000000) { RC* q = *(RC**)&of; if (--q->rc == 0) q->v1(); }
        return *this;
    }
};
struct VM { char pad[0x80]; void* ss; };
extern "C" void func_0014D9D0(VM*, const OP*, OP*);
extern "C" char* func_00149EE0(void*, int);
extern "C" void* func_0067EB10(void*, const void*, int);
extern "C" RC* func_0013EB80(void*, char*, int);
extern "C" bool func_0014DCF0(VM* self, const OP* str, const OP* obj, OP* dest) {
    OP a, b;
    func_0014D9D0(self, str, &a);
    func_0014D9D0(self, obj, &b);
    int l = *(int*)((char*)a.v.p + 0x14);
    int ol = *(int*)((char*)b.v.p + 0x14);
    char* s = func_00149EE0(self->ss, l + ol + 1);
    func_0067EB10(s, (char*)a.v.p + 0x1C, l);
    func_0067EB10(s + l, (char*)b.v.p + 0x1C, ol);
    *dest = OP(func_0013EB80(self->ss, func_00149EE0(self->ss, -1), l + ol));
    return true;
}
