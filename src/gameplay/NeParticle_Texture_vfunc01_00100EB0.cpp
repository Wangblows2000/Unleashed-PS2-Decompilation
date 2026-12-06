#include "common.h"
// Allocates and clears a work buffer, then registers a descriptor whose name is a sanitised copy of name (TENTATIVE).
class CD_000D2760 {
public:
    u8 f : 1;
    u8 sz : 7;
    u8 p1[3];
    u32 n;
    char* data;
    CD_000D2760();
    ~CD_000D2760();
    u32 length() const { return (*(u32*)this & 1) ? n : sz; }
    const char* c_str() const { return (*(u32*)this & 1) ? data : (const char*)this + 1; }
};
struct T102Desc {
    u32 a; const char* name; u16 c; u16 d; u32 e; u32 f;
    T102Desc(const T102Desc& o) : a(o.a), name(o.name), c(o.c), d(o.d), e(o.e), f(o.f) {}
};
struct T102Buf { int v; void* p; };
struct T102S { char pad[0xC]; T102Buf* buf; int v10; int v14; };
extern "C" T102Desc D_00759E90;
extern "C" char D_007A8EF0[];
extern "C" char D_007A8EF8[];
extern "C" char D_007A8F00[];
extern "C" void BasicString_AssignCStr();
extern "C" u32 func_0051ED40(int a);
extern "C" T102Buf* func_00108500(u32 n);
extern "C" void func_0067ECC8(void* p, int c, u32 n);
extern "C" CD_000D2760 func_000DCC90(const char* s);
extern "C" void func_000DCD50(CD_000D2760* s, u32 pos, u32 n, const char* r);
extern "C" int func_000DCDC0(CD_000D2760* s, const char* f, int pos);
extern "C" void func_00108520(void* p, T102Desc* d);
extern "C" void NeParticle_Texture_vfunc01(T102S* self, const char* name) {
    BasicString_AssignCStr();
    u32 n = func_0051ED40(1);
    self->buf = func_00108500(n);
    func_0067ECC8(self->buf, 0, n);
    T102Buf* bb = self->buf;
    bb->v = 1;
    void* q = (char*)bb + 8;
    self->buf->p = q;
    {
    CD_000D2760 a = func_000DCC90(name);
    CD_000D2760 b = func_000DCC90(name);
    T102Desc d = D_00759E90;
    func_000DCD50(&b, a.length() - 3, 3, D_007A8EF0);
    for (int pos = func_000DCDC0(&b, D_007A8EF8, 0); pos != -1; pos = func_000DCDC0(&b, D_007A8EF8, pos))
        func_000DCD50(&b, pos, 1, D_007A8F00);
    d.name = b.c_str();
    func_00108520(q, &d);
    }
    self->v10 = 1;
    self->v14 = 1;
}
/* NeParticle_Texture_vfunc01 was func_00100EB0 (address 0x00100EB0); evidence: analysis/naming/names.csv */
