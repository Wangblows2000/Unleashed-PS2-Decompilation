#include "common.h"
extern "C" void func_001F94C0(void*);
class CVector { public: f32 x, y, z; CVector() { func_001F94C0(this); } virtual ~CVector() {} };
struct X { f32 m[16]; };
class SCB {
public:
    long use; long weak;
    virtual void v0(); virtual void dispose(); virtual void destroy();
    void add_ref() { use++; }
    void release() { if (--use == 0) { dispose(); if (--weak == 0) destroy(); } }
};
struct SC {
    SCB* pi;
    SC(const SC& r) : pi(r.pi) { if (pi != 0) pi->add_ref(); }
    ~SC() { if (pi != 0) pi->release(); }
};
struct SP { void* px; SC pn; };
struct SPB { void* px; SC pn; SPB(const SP& r) : px(r.px), pn(r.pn) {} };
struct Node { Node* prev; Node* next; void* val; };
struct It {
    Node* p;
    It(Node* n) : p(n) {}
    It(const It& o) : p(o.p) {}
    bool operator==(const It& o) const { return p == o.p; }
    bool operator!=(const It& o) const { return p != o.p; }
    It& operator++() { p = p->next; return *this; }
};
struct List;
extern "C" void func_00109CA0(List*);
extern "C" It func_00109B10(List*, It, It);
struct List {
    u32 size; Node* prev; Node* next;
    List() { func_00109CA0(this); }
    ~List() { func_00109B10(this, begin(), end()); }
    It begin() { return It(next); }
    It end() { return It((Node*)&prev); }
};
struct G;
extern "C" void func_001F9E20(X*, void*);
extern "C" void* func_00109540(void*, s32);
extern "C" void func_001FD0F0(void*, List*, s32);
extern "C" void* func_00201C00(void*);
extern "C" void* func_0010BB70(void*);
extern "C" SP Message_MsgGetCenterPosition_MakeSharedPtr(const CVector&);
extern "C" SP Message_MsgGetPosition_MakeSharedPtr(const CVector&);
extern "C" SP Message_MsgAddExternalForceReserve_MakeSharedPtr(const CVector&, void*);
extern "C" bool InvokeTargetByIdWithFileLine(void*, const char*, s32, void*, SPB);
extern "C" void func_0010BD30(void*, const char*, s32, void*, SPB, f32);
extern "C" CVector func_001F9C80(void*);
extern "C" CVector func_001F9D00(void*);
extern "C" CVector func_000DB420(CVector*, const CVector&);
extern "C" CVector func_000ED2F0(const CVector&, const CVector&);
extern "C" CVector func_0016FF70(const CVector&);
extern "C" CVector func_001DA790(const void*, const CVector&);
extern "C" f32 func_001F96E0(const CVector&, const CVector&);
extern "C" double func_00688688(f32);
extern "C" s32 func_005395E0(double, long);
extern "C" void func_001F94D0(CVector*, f32);
extern "C" void func_001FA490(X*, void*);
extern "C" void func_001F9D70(X*, const CVector&);
extern "C" void func_002AF3C0(void*);
extern "C" void func_002AF400(void*);
extern "C" void func_00539F80(void*, void (*)(void*), void*);
extern "C" void* func_003C6090(void*);
extern "C" void func_002AF780(G*, void*, X*, s32, s32);
extern "C" G* D_00873234;
extern "C" s8 D_00872CEC;
extern "C" u8 D_0087C600[];
extern "C" u8 D_00891100[];
extern "C" const char D_007F2570[];
static inline G* inst() {
    if (!D_00873234) {
        if (!D_00872CEC) {
            func_002AF3C0(D_0087C600);
            func_00539F80(D_0087C600, func_002AF400, D_00891100);
            D_00872CEC = 1;
        }
        D_00873234 = (G*)D_0087C600;
    }
    return D_00873234;
}
extern "C" void GimEvilFieldWall_PushContactedObjects(char* s) {
    X inv;
    func_001F9E20(&inv, s + 0xC0);
    List l;
    func_001FD0F0(func_00109540(s, 0), &l, 0);
    if (l.size) {
        It e = l.end();
        for (It it = l.begin(); it != e; ++it) {
            void* o = func_0010BB70(func_00201C00(it.p->val));
            CVector a;
            CVector b;
            CVector c;
            CVector d;
            bool ok = InvokeTargetByIdWithFileLine(s + 0x20, D_007F2570, 0x1DB, o, Message_MsgGetCenterPosition_MakeSharedPtr(a));
            if (!ok) InvokeTargetByIdWithFileLine(s + 0x20, D_007F2570, 0x1DC, o, Message_MsgGetPosition_MakeSharedPtr(a));
            func_000DB420(&b, func_001F9C80(s + 0xC0));
            func_000DB420(&c, func_000ED2F0(a, func_001F9D00(s + 0xC0)));
            if (func_005395E0(func_00688688(func_001F96E0(b, c)), 0)) {
                func_000DB420(&d, func_001F9C80(s + 0xC0));
            } else {
                func_000DB420(&d, func_0016FF70(func_001F9C80(s + 0xC0)));
            }
            func_001F94D0(&d, 10.0f);
            func_0010BD30(s + 0x20, D_007F2570, 0x1EE, o, Message_MsgAddExternalForceReserve_MakeSharedPtr(d, s + 0x174), 0.0f);
            func_000DB420(&a, func_001DA790(&inv, a));
            a.z = 0.0f;
            func_000DB420(&a, func_001DA790(s + 0xC0, a));
            X m;
            func_001FA490(&m, s + 0xC0);
            func_001F9D70(&m, a);
            G* g = inst();
            func_002AF780(g, func_003C6090(s), &m, 0, 1);
        }
    }
}
/* GimEvilFieldWall_PushContactedObjects was func_003C5A40 (address 0x003C5A40); evidence: analysis/naming/names.csv */
