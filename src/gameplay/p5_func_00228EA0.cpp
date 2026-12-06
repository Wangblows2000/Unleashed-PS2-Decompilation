#include "common.h"
extern "C" u8 D_008504F8[];
extern "C" u8 D_008504E0[];
extern "C" u8 D_0084A720[];
extern "C" u8 D_0084A6B0[];
extern "C" u8 D_0084A6A0[];
extern "C" void* func_000D6BD0(u32 n);
extern "C" void func_00229370(void* p);
extern "C" void func_000D15C0(void* e);
extern "C" void func_000E9D30(void* pn, void* a, void* b);
class UnkVirt_00228EA0 {
public:
    virtual void v0(s32 flag);
};
struct Cnt_00228EA0 {
    s64 use;
    s64 weak;
    void* vt;
    u32 pad;
    void* px;
};
struct SP_00228EA0 {
    UnkVirt_00228EA0* px;
    Cnt_00228EA0* pn;
};
struct Exc_00228EA0 {
    void* vt;
};
extern "C" void KeyframedPathManager_MakeSharedPtr(SP_00228EA0* out) {
    UnkVirt_00228EA0* p;
    Cnt_00228EA0* c;
    if ((p = (UnkVirt_00228EA0*)func_000D6BD0(0x10)) != 0) {
        *(void**)p = D_008504F8;
        func_00229370((char*)p + 4);
    }
    out->px = p;
    out->pn = 0;
    c = (Cnt_00228EA0*)func_000D6BD0(0x20);
    if (c) {
        c->vt = D_0084A720;
        c->use = 1;
        c->weak = 1;
        c->vt = D_008504E0;
        c->px = p;
    }
    out->pn = c;
    if (c == 0) {
        if (p) p->v0(1);
        Exc_00228EA0 e;
        e.vt = D_0084A6B0;
        func_000D15C0(&e);
        e.vt = D_0084A6A0;
    }
    func_000E9D30(&out->pn, p, p);
}
/* KeyframedPathManager_MakeSharedPtr was func_00228EA0 (address 0x00228EA0); evidence: analysis/naming/names.csv */
