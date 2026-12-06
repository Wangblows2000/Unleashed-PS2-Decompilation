#include "common.h"
extern "C" char D_0087C600[];
extern "C" char D_008988F0[];
extern "C" void* D_00873234;
extern "C" s8 D_00872CEC;
extern "C" char D_008776C0[];
extern "C" void func_002AF3C0(void* p);
extern "C" void func_002AF400(void* p);
extern "C" void func_00539F80(void* o, void* d, void* c);
extern "C" void func_0029F270(void* p, int n);
extern "C" void func_002AFBD0(void* g, s32 n);
extern "C" void func_000E04F0(void* p);
extern "C" void func_000F6230(void* p, int n);
extern "C" void func_000D6BF0(void* p);
static inline void* g3() {
    if (!D_00873234) {
        if (!D_00872CEC) {
            func_002AF3C0(D_0087C600);
            func_00539F80(D_0087C600, (void*)func_002AF400, D_008988F0);
            D_00872CEC = 1;
        }
        D_00873234 = D_0087C600;
    }
    return D_00873234;
}
struct R { char pad[4]; u16 h4; };
class CVector { public: f32 x, y, z; virtual ~CVector() {} };
class D { public: char pad[0x10]; virtual ~D(); };
struct CD_00222E30 { char pad[4]; ~CD_00222E30(); };
struct CD_002E4B50 { char pad[4]; ~CD_002E4B50(); };
struct CD_CVector_94 { char pad[0x70]; ~CD_CVector_94(); };
struct CD_CVector_93 { char pad[0x30]; ~CD_CVector_93(); };
struct CD_CSDLIB_RCPtr_CSDLIB_CTexList { char pad[0x18]; ~CD_CSDLIB_RCPtr_CSDLIB_CTexList(); };
struct CD_DisplayerBase { char pad[0x2C]; ~CD_DisplayerBase(); };
struct It {
    R** p;
    It(R** q) : p(q) {}
    bool operator==(const It& o) const { return p == o.p; }
    bool operator!=(const It& o) const { return !(*this == o); }
    R* operator*() const { return *p; }
    It& operator++() { ++p; return *this; }
};
struct Arr { int cap; int n; R** p; ~Arr() { if (p) func_000D6BF0(p); } It begin() { return It(p); } It end() { return It(p + n); } };
struct Mid { Arr a; ~Mid() {} };
struct Out { Mid m; ~Out() {} };
struct S3B0 { char pad[0x10]; CVector v; };
struct S4C0 { char pad[0x10]; CVector a, b, c; };
static inline void rel(R*& p) {
    if (p) { func_0029F270(p, 0); p->h4 |= 1; p = 0; }
}
static inline void rel2(R*& p) {
    if (p) { p->h4 |= 1; p = 0; }
}
class CD_CVector_95 {
public:
    char p0[0xC];
    CD_002E4B50 m0C;
    R* p10; R* p14;
    Out v18;
    R* p24; char p1[8];
    CD_CVector_94 a30[8];
    S3B0 m3B0; char p2[0x3E0 - 0x3D0];
    CD_CVector_93 a3E0[3]; char p3[0x4A0 - 0x470];
    CVector m4A0; char p4[0x10];
    S4C0 m4C0; char p5[0x530 - 0x500];
    void* p530; char p6[0x694 - 0x534];
    CD_00222E30* p694;
    CD_CSDLIB_RCPtr_CSDLIB_CTexList a698[5];
    CD_DisplayerBase m710, m73C, m768;
    D* p794;
    s32 a798[2];
    char p7[8];
    R* p7A8; R* p7AC;
    ~CD_CVector_95();
    static void operator delete(void* p) { func_000D6BF0(p); }
};
CD_CVector_95::~CD_CVector_95() {
    rel(p10);
    rel(p14);
    for (It it = v18.m.a.begin(); it != v18.m.a.end(); ++it) (*it)->h4 |= 1;
    v18.m.a.n = 0;
    rel(p24);
    for (int i = 0; i < 2; i++) {
        s32* q = &a798[i];
        if (*q != -1) { func_002AFBD0(g3(), *q); *q = -1; }
    }
    if (p794) { delete p794; p794 = 0; }
    if (p694) { delete p694; p694 = 0; }
    rel2(p7AC);
    rel2(p7A8);
    func_000E04F0(D_008776C0);
    func_000F6230(p530, 0x2AAA);
}
