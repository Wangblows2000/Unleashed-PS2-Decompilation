#include "common.h"
class boost_detail_sp_counted_base_LANCER {
public:
    long use; long weak;
    virtual ~boost_detail_sp_counted_base_LANCER();
    virtual void dispose();
    virtual void destroy();
    void release() {
        if (--use == 0) {
            dispose();
            if (--weak == 0) destroy();
        }
    }
};
struct SP {
    void* px;
    boost_detail_sp_counted_base_LANCER* pn;
    SP& operator=(const SP& r) {
        px = r.px;
        boost_detail_sp_counted_base_LANCER* t = r.pn;
        if (t != pn) {
            if (t != 0) t->use++;
            if (pn != 0) pn->release();
            pn = t;
        }
        return *this;
    }
    ~SP() { if (pn != 0) pn->release(); }
};
struct CO_00999A10_009993F0 { u32 a, b; CO_00999A10_009993F0(void* p); ~CO_00999A10_009993F0(); };
extern "C" void* func_000D6BD0(u32);
class CC_002F3960 {
public:
    char b;
    static void* operator new(u32 n) { return func_000D6BD0(n); }
    CC_002F3960();
};
struct H { s32 id; s32 cue; s32 kind; };
struct S { u8 p0[0x594]; SP u594; u8 p1[0x678 - 0x59C]; H h[3]; void* u69C; u8 p2[0x6A4 - 0x6A0]; u8 u6A4[4]; };
extern void* D_00872F48;
extern "C" u8 D_0099CEE8[];
extern "C" void func_001F7BD0(S*, s32, s32);
extern "C" SP func_001EDAF0(void*, s32);
extern "C" void func_0099A4F0(S*);
extern "C" void func_0099A870(S*, s32);
extern "C" void func_000D2990(void*, S*, s32, void*, s32);
extern "C" void func_009999E0(CO_00999A10_009993F0*, void*);
extern "C" void func_002F39C0(void*);
extern "C" void func_002F3A00(void*, f32);
extern "C" void func_0099AA40(S*, H*, s32, s32);
static inline void reset(void** d) {
    CO_00999A10_009993F0 l(new CC_002F3960());
    func_009999E0(&l, d);
}
extern "C" void func_009997E0(S* s) {
    func_001F7BD0(s, 2, 0x10003E8);
    s->u594 = func_001EDAF0(D_00872F48, 1);
    func_0099A4F0(s);
    func_0099A870(s, 0);
    func_000D2990(s->u6A4, s, 4, D_0099CEE8, 0);
    reset(&s->u69C);
    func_002F39C0(s->u69C);
    func_002F3A00(s->u69C, 2.0f);
    s->h[0].id = -1; s->h[0].cue = 0x323AE; s->h[0].kind = 1;
    s->h[1].id = -1; s->h[1].cue = 0x523AE; s->h[1].kind = 1;
    s->h[2].id = -1; s->h[2].cue = 0x623AE; s->h[2].kind = 1;
    func_0099AA40(s, s->h, 0, 1);
}
