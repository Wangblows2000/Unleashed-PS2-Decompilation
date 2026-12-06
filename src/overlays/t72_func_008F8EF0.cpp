#include "common.h"
extern "C" void func_001FA490(void* d, const void* s);
struct M40 {
    f32 m[16];
    M40() {}
    M40(const M40& o) { func_001FA490(this, &o); }
};
struct Mtx { f32 m[16]; };
struct Q2 { f32 x, y, z, w; };
class CVector_ENM_NIGH {
public:
    f32 x, y, z;
    virtual ~CVector_ENM_NIGH() {}
};
typedef CVector_ENM_NIGH V;
struct It { void* p; It(void* q) : p(q) {} It(const It& o) : p(o.p) {} };
struct Node { Node* prev; Node* next; s32 val; };
struct LIt {
    Node* p;
    LIt(Node* q) : p(q) {}
    bool operator==(const LIt& o) const { return p == o.p; }
    bool operator!=(const LIt& o) const { return !(*this == o); }
    s32& operator*() const { return p->val; }
    LIt& operator++() { p = p->next; return *this; }
};
class UnkVirt_008F8EF0 {
public:
    u8 pad0[0x1C];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
    virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual const M40& v24();
};
extern "C" {
extern void* D_00873234;
extern s8 D_00874144;
extern u8 D_00983290[];
extern u8 D_009835D0[];
extern u8 D_00880F30[];
extern u8 D_00880F90[];
extern u8 D_009764F8[];
void func_002AF3C0(void* p);
void func_002AF400(void* p, s32 f);
void func_00539F80(void* obj, void* dtor, void* chain);
s32 func_002AF780(void* mgr, s32 a, M40* m, s32 b, s32 c);
void func_002AFBD0(void* mgr, s32 id);
u8* func_00164070(void* s);
f32* func_00164090(void* s);
u8* func_002EE230();
It func_008F49E0(void* l, It a, It b);
s32 func_008F1A90(u8* o);
void func_008F1960(u8* o, s32 a, s32 b, s32 c, f32 f);
void func_00405E10(M40* m);
void func_001FA0A0(M40* m);
void func_001F9D70(M40* m, void* v);
void func_0041B9C0(s32 a, void* b, s32 c, s32 d, s8 e);
void func_008F1B80(u8* o, s32 a);
void func_002F9530(void* p);
void func_008EFBB0(void* p);
void func_008F16E0(void* p, s32 a);
void func_008F1CF0(void* p);
void func_008F1AA0(void* p, s32 a);
void func_00278B20(void* p, void* q);
void func_00278B80(void* p, void* q);
Mtx func_001F8A30(void* p);
V func_008D0240(const Mtx& m, void* v);
V func_008D0250(void* a, const void* b);
s32 func_008F0C30(void* p, void* q);
Q2 func_001F8AC0(void* axis, s32 a);
void func_00278BB0(void* self, const Q2& q);
void func_00279180(void* p);
void func_008F0970(u8* o, void* p);
}
inline void* GetMgr() {
    if (!D_00873234) {
        if (!D_00874144) {
            func_002AF3C0(D_00983290);
            func_00539F80(D_00983290, (void*)func_002AF400, D_009835D0);
            D_00874144 = 1;
        }
        D_00873234 = D_00983290;
    }
    return D_00873234;
}
#define CLEARFX(o) \
    if (*(s32*)(o + 0xB14) != 0) { \
        Node* e = (Node*)(o + 0xB18); \
        for (LIt it(*(Node**)(o + 0xB1C)); it.p != e; ++it) { \
            if (*it != -1) func_002AFBD0(GetMgr(), *it); \
        } \
    } \
    func_008F49E0(o + 0xB14, It(*(void**)(o + 0xB1C)), It(o + 0xB18));
extern "C" void EnmKillerBee_CStateDeath_vfunc05_ENM_NIGH(u8* self) {
    u8* o = func_00164070(self);
    f32 dt = 0.016666668f * *func_00164090(self);
    if (*(s32*)(o + 0xA18) != 0) {
        *(f32*)(o + 0xA90) *= 0.92f;
        *(f32*)(o + 0xA98) *= 0.92f;
    }
    *(f32*)(self + 0x64) += dt;
    if (*(f32*)(self + 0x64) > *(f32*)(func_002EE230() + 0x40) && *(s32*)(self + 0x5C) != 3) {
        CLEARFX(o)
        *(s32*)(self + 0x5C) = 2;
    }
    if (!func_008F1A90(o)) return;
    s32 st = *(s32*)(self + 0x5C);
    if (st == 0) {
        if (*(s32*)(o + 0xA18) != 0) {
            CLEARFX(o)
            func_008F1960(o, 9, 1, 0, 0.2f);
            *(s32*)(self + 0x5C) = 1;
        }
    } else if (st == 1) {
        *(f32*)(self + 0x60) += dt;
        if (*(f32*)(self + 0x60) > 2.0f) *(s32*)(self + 0x5C) = 2;
    } else if (st == 2) {
        if (*(s32*)(o + 0xA04) == 1) {
            M40 m = ((UnkVirt_008F8EF0*)o)->v24();
            func_00405E10(&m);
        }
        M40 b;
        func_001FA0A0(&b);
        func_001F9D70(&b, o + 0x520);
        func_002AF780(GetMgr(), 0x2A, &b, 0, 1);
        if (*(s32*)(o + 0xA00) == 0) {
            func_0041B9C0(7, o + 0x520, *(s32*)(o + 0x9D8), 0, *(s8*)(o + 0xC66));
        } else {
            func_0041B9C0(8, o + 0x520, *(s32*)(o + 0x9D8), 0, *(s8*)(o + 0xC66));
        }
        func_008F1B80(o, 0x11CAE);
        *(s32*)(self + 0x5C) = 3;
    } else if (st == 3) {
        *(s32*)(o + 0xA28) = 0;
        if (*(s32*)(o + 0xB08) == 0) {
            if (*(s32*)(o + 0x9E4) != 0) func_002F9530(o);
            func_008EFBB0(o);
            *(u16*)(o + 4) |= 1;
            return;
        }
        if (*(s32*)(o + 0xB08) > 0) *(s32*)(o + 0xB08) -= 1;
        func_008F16E0(o, 0);
        func_008EFBB0(o);
        func_008F1CF0(o);
        func_008F1AA0(o, 0);
        *(s32*)(o + 0xA14) = 1;
        *(s32*)(o + 0xA50) = 0;
        *(s32*)(o + 0xA54) = 0;
        func_00278B20(o, o + 0x99C);
        func_00278B80(o, o + 0x9A8);
        func_008D0250(o + 0xA70, &func_008D0240(func_001F8A30(o + 0x530), D_00880F30));
        *(s32*)(o + 0xA60) = func_008F0C30(o, o + 0xA70);
        func_00278BB0(o, func_001F8AC0(D_00880F90, *(s32*)(o + 0xA60)));
        func_00279180(o);
        if (*(s32*)(o + 0xC4) != 0) *(u8*)(o + 0xB00) = 1;
        func_008F0970(o, D_009764F8);
    }
}
