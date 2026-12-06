#include "common.h"
extern "C" void func_001F94C0(void* p);
extern "C" void func_001F9760(void* d, const void* s);
class CVector {
public:
    f32 x, y, z;
    CVector() { func_001F94C0(this); }
    CVector(const CVector& s) { func_001F9760(this, &s); }
    virtual ~CVector() {}
};
typedef CVector C;
class CB {
public:
    s64 use;
    s64 weak;
    virtual void v0();
    virtual void dispose();
    virtual void destroy();
    void release() {
        if (--use == 0) {
            dispose();
            if (--weak == 0) destroy();
        }
    }
};
struct SC {
    CB* pi;
    SC(const SC& o) : pi(o.pi) { if (pi) pi->use++; }
    ~SC() { if (pi) pi->release(); }
};
struct SPD { void* px; SC pn; };
struct SP { void* px; SC pn; SP(const SPD& r) : px(r.px), pn(r.pn) {} };
struct Nd { Nd* a; Nd* next; };
struct It { Nd* p; It(Nd* q) : p(q) {} It(const It& o) : p(o.p) {} };
struct Lst;
extern "C" void func_00109CA0(Lst* l);
extern "C" It func_00109B10(Lst* l, It f, It e);
struct Lst {
    s32 n;
    Nd hdr;
    Lst() { func_00109CA0(this); }
    ~Lst() { func_00109B10(this, It(hdr.next), It(&hdr)); }
};
extern "C" {
s32 func_001ED750(void* p, s32 a, s32 b);
SPD Message_MsgGetPosition_MakeSharedPtr(C* v);
SPD Message_MsgSetPosition_MakeSharedPtr(C* v);
C func_001F9D00(void* p);
void InvokeTargetByIdWithFileLine(void* p, const char* s, s32 n, s32 h, SP sp);
void func_00480650(void* s, s32 n);
void* func_00109540(void* s, s32 n);
void func_001FD0F0(void* p, Lst* l, s32 n);
s32 func_003D8530(void* p);
extern void* D_00872F48;
extern char D_007FE480[];
void func_00480210(char* s) {
    Lst l;
    func_00480650(s, 3);
    func_001FD0F0(func_00109540(s, 0), &l, 0);
    if (l.n != 0) {
        C v;
        InvokeTargetByIdWithFileLine(s + 0x20, D_007FE480, 0xE9, func_001ED750(D_00872F48, 0, 0), Message_MsgGetPosition_MakeSharedPtr(&v));
        f32 d = func_001F9D00(s + 0x220).y - func_001F9D00(s + 0x260).y;
        v.y += d;
        InvokeTargetByIdWithFileLine(s + 0x20, D_007FE480, 0xED, func_001ED750(D_00872F48, 0, 0), Message_MsgSetPosition_MakeSharedPtr(&v));
    }
    if (func_003D8530(s + 0x1D8) == 0) {
        *(u8*)(s + 0x210) = 2;
    }
}
}
