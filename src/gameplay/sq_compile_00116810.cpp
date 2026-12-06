#include "common.h"
class RC { public: virtual void v0(); virtual void v1(); int rc; };
struct H {
    u32 flags; RC* p;
    ~H() { if (flags & 0x8000000) { if (--p->rc == 0) p->v1(); } }
};
struct S { char pad[0xA0]; u8 bA0; };
struct T { char pad[0x80]; S* p80; };
extern "C" s32 SQCompiler_Compile(T*, s32, s32, s32, H*, s32, u8);
extern "C" RC* func_0013EAD0(s32);
extern "C" void* func_0010B540(s32, RC*);
extern "C" void SQClosure_Construct(void*, S*, RC*);
extern "C" void SQVM_Push(T*, H*);
extern "C" s32 sq_compile(T* t, s32 a, s32 b, s32 c, s32 d) {
    H r;
    r.p = 0;
    r.flags = 0x1000001;
    if (SQCompiler_Compile(t, a, b, c, &r, d != 0, t->p80->bA0)) {
        S* s;
        RC* rp;
        rp = r.p;
        s = t->p80;
        RC* o = func_0013EAD0(0x34);
        void* m = func_0010B540(0x34, o);
        if (m) SQClosure_Construct(m, s, rp);
        H h;
        h.p = o;
        h.flags = 0x8000100;
        if (h.flags & 0x8000000) o->rc++;
        SQVM_Push(t, &h);
        return 0;
    }
    return -1;
}
/* sq_compile was func_00116810 (address 0x00116810); evidence: analysis/naming/names.csv */
