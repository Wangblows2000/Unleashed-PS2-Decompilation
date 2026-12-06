#include "common.h"
struct VecF { u32 cap; u32 size; f32* data; VecF() : cap(0), size(0), data(0) {} };
struct Mtx { f32 m[16]; };
class UnkObj_0022D050 { public: virtual ~UnkObj_0022D050(); };
class UnkSPB_0022D050 {
public:
    s64 use;
    s64 weak;
    virtual void v0();
    virtual void dispose();
    virtual void destroy();
    void add_ref() { use++; }
    void weak_release() { if (--weak == 0) destroy(); }
    void release() { if (--use == 0) { dispose(); weak_release(); } }
};
struct SP { UnkObj_0022D050* px; UnkSPB_0022D050* pn; };
extern "C" u8 D_0084A720[];
extern "C" u8 D_00850800[];
extern "C" u8 D_0084A6B0[];
extern "C" u8 D_0084A6A0[];
extern "C" void func_000D71D0(VecF* v, f32* pos, int n, const f32* x);
extern "C" void* func_000D6BD0(int n);
extern "C" void func_000D6BF0(void* p);
extern "C" void func_001FA490(Mtx* d, void* s);
extern "C" UnkObj_0022D050* CForwardPathControllerSingleOffset_Construct(void* p, void* a, void* b, f32* ad, u32 an, f32* bd, u32 bn, u8 f, Mtx* m, void* s);
extern "C" void func_000D15C0(void* e);
extern "C" void func_000E9D30(void* pn, UnkObj_0022D050* a, UnkObj_0022D050* b);
inline void push(VecF& v, const f32& x) { func_000D71D0(&v, v.data + v.size, 1, &x); }
struct Ex { void* vt; Ex() { vt = D_0084A6B0; } ~Ex() { vt = D_0084A6A0; } };
inline void throwIt(const Ex& e) { func_000D15C0((void*)&e); }
struct SC {
    UnkSPB_0022D050* pi;
    SC(UnkObj_0022D050* x) : pi(0) {
        char* c = (char*)func_000D6BD0(0x20);
        if (c) {
            *(void**)(c + 0x10) = D_0084A720;
            *(s64*)(c + 0) = 1;
            *(s64*)(c + 8) = 1;
            *(void**)(c + 0x10) = D_00850800;
            *(UnkObj_0022D050**)(c + 0x18) = x;
        }
        pi = (UnkSPB_0022D050*)c;
        if (!pi) {
            delete x;
            throwIt(Ex());
        }
    }
    ~SC() { if (pi) pi->release(); }
};
struct SPX {
    UnkObj_0022D050* px;
    SC pn;
    SPX(UnkObj_0022D050* x) : px(x), pn(x) { func_000E9D30(&pn, x, x); }
};
extern "C" int std_exception_Destruct7(SP* out, void* a, void* b, u32 flags, void* mtx, void* s, f32 w) {
    u8 odd;
    f32 h;
    if ((flags & 1) == 1) {
        odd = 1;
        h = w;
    } else {
        odd = 0;
        h = w / 2.0f;
    }
    u32 n = flags >> 1;
    VecF va;
    VecF vb;
    for (u32 i = 1; i <= n; i++) {
        push(va, h + (f32)(i - 1) * w);
        push(vb, h + (f32)(i - 1) * w);
    }
    UnkObj_0022D050* x = (UnkObj_0022D050*)func_000D6BD0(0x20);
    if (x) {
        Mtx m;
        func_001FA490(&m, mtx);
        x = CForwardPathControllerSingleOffset_Construct(x, a, b, va.data, va.size, vb.data, vb.size, odd, &m, s);
    }
    {
        SPX sp(x);
        out->px = sp.px;
        out->pn = sp.pn.pi;
        if (out->pn) out->pn->add_ref();
    }
    if (vb.data) func_000D6BF0(vb.data);
    if (va.data) func_000D6BF0(va.data);
    return 0;
}
/* std_exception_Destruct7 was func_0022D050 (address 0x0022D050); evidence: analysis/naming/names.csv */
