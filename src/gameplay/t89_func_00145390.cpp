#include "common.h"
class RC { public: virtual void v0(); virtual void destroy(); s32 rc; };
union H { f32 f; RC* r; };
struct Item {
    u32 fl; H h;
    ~Item() { if (fl & 0x8000000) { if (--h.r->rc == 0) h.r->destroy(); } }
};
struct Obj { char pad[0x18]; Item m18; Item* data; u32 n; };
extern Item D_00872DC0;
extern "C" void SQGenerator_vfunc03(Obj* o) {
    H oh;
    {
        Item def;
        def.fl = 0x1000001;
        def.h.r = 0;
        for (u32 i = 0; i < o->n; i++) {
            Item* it = &o->data[i];
            it->~Item();
        }
        o->n = 0;
    }
    oh = o->m18.h;
    u32 ofl = o->m18.fl;
    o->m18.h = D_00872DC0.h;
    o->m18.fl = D_00872DC0.fl;
    if (o->m18.fl & 0x8000000) o->m18.h.r->rc++;
    if (ofl & 0x8000000) { if (--oh.r->rc == 0) oh.r->destroy(); }
}
/* SQGenerator_vfunc03 was func_00145390 (address 0x00145390); evidence: analysis/naming/names.csv */
