#include "common.h"
extern "C" void func_001F9760(void* d, const void* s);
extern "C" void func_001F94C0(void* d);
extern "C" void func_001FA490(void* d, const void* s);
class CVector_ENM_NIGH {
public:
    f32 x, y, z;
    CVector_ENM_NIGH() { func_001F94C0(this); }
    CVector_ENM_NIGH(f32 a, f32 b, f32 c) { x = a; y = b; z = c; }
    CVector_ENM_NIGH(const CVector_ENM_NIGH& o) { func_001F9760(this, &o); }
    virtual ~CVector_ENM_NIGH() {}
};
struct Mtx {
    char b[0x40];
    Mtx() {}
    Mtx(const void* s) { func_001FA490(this, s); }
    Mtx(const Mtx& o) { func_001FA490(this, &o); }
    Mtx& operator=(const Mtx& o) { func_001FA490(this, &o); return *this; }
};
struct Q4 { f32 x, y, z, w; Q4() {} Q4(const Q4& o) : x(o.x), y(o.y), z(o.z), w(o.w) {} };
struct TP { f32 t; s32 n; TP() : t(0), n(0) {} };
class UnkVirt_00911500 {
public:
    char pad[0x1C];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual Mtx& v24();
};
class P594 {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(f32 f);
    char pad4[0x138 - 4];
    s32 i138;
};
struct Elem { s32 h; };
struct Node { char pad0[4]; Node* next; Elem v; };
struct It {
    Node* p;
    It(Node* n) : p(n) {}
    It(const It& o) : p(o.p) {}
    It& operator++() { p = p->next; return *this; }
    Elem& operator*() const { return p->v; }
    bool operator==(const It& o) const { return p == o.p; }
    bool operator!=(const It& o) const { return p != o.p; }
};
struct List {
    char pad0[4];
    Node* first;
    It begin() { return It(first); }
    It end() { return It((Node*)this); }
};
struct D00 { s32 f0; };
struct O : public UnkVirt_00911500 {
    char pad20[0xD0 - 0x20];
    s32 iD0;
    char padD4[0xD8 - 0xD4];
    void* pD8;
    char padDC[0x520 - 0xDC];
    CVector_ENM_NIGH v520;
    char v530[0x594 - 0x530];
    P594* p594;
    char pad598[0xA0C - 0x598];
    char mA0C[0xA64 - 0xA0C];
    char mA64[0xA78 - 0xA64];
    char* pA78;
    char padA7C[0xAB0 - 0xA7C];
    char mAB0[4][0x90];
    char padCF0[0xCFC - 0xCF0];
    s32 iCFC;
    D00* pD00;
    char padD04[0xD68 - 0xD04];
    void* pD68;
    char padD6C[0xEE0 - 0xD6C];
    Mtx mEE0;
    char mF20[0xFB0 - 0xF20];
    s32 iFB0;
    char padFB4[0x1030 - 0xFB4];
    char m1030[0x1090 - 0x1030];
    f32 f1090;
    f32 f1094;
    f32 f1098;
    char pad109C[0x10A4 - 0x109C];
    f32 f10A4;
    char pad10A8[0x1100 - 0x10A8];
    u8 b1100;
    char pad1101[3];
    s32 i1104;
    char pad1108[0x1110 - 0x1108];
    s32 i1110;
    char pad1114[0x1118 - 0x1114];
    u32 i1118;
    List list;
    char pad1124[0x1128 - 0x1124];
    f32 f1128;
    f32 f112C;
    char pad1130[0x1140 - 0x1130];
    s32 i1140;
    char pad1144[0x114C - 0x1144];
    s32 i114C;
    s32 i1150;
    s32 i1154;
    char pad1158[0x1168 - 0x1158];
    s32 i1168;
    s32 i116C[4];
};
struct G168 { char pad[0x168]; f32 f168; };
extern "C" {
extern G168* D_00872F48;
extern f32 D_008709B4;
extern void* D_00873234;
extern s8 D_00874144;
extern u8 D_00983290[];
extern u8 D_00983710[];
extern char D_00978FB8[];
extern char D_00978FF0[];
extern char D_00979028[];
extern char D_00979038[];
extern char D_00979048[];
extern u8 D_007C2DE0[];
void func_002AF3C0(void* p);
void func_002AF400(void* p, s32 f);
void func_00539F80(void* obj, void* dtor, void* chain);
s32 func_002AF860(void* m, s32 h);
void func_002AFA30(void* m, s32 h, Mtx* mtx);
s32 func_00681890(char* a, char* b);
void func_009122B0(O* o, char* n);
void func_00912820(O* o, f32 dt);
void func_00161D50(void* p, TP* t);
void func_00912610(O* o, CVector_ENM_NIGH* v, s32 a);
void func_0039CCF0(void* p, void* name, Mtx* out, Mtx* in);
void func_001F94D0(CVector_ENM_NIGH* v, f32 k);
s32 func_0039CC40(void* p);
void func_00912950(O* o, f32 dt);
void func_00279180(O* o);
void func_002AEAF0(void* p, const CVector_ENM_NIGH& v);
void func_002AEB30(void* p, void* q);
void func_002AEB60(void* p);
void func_00912B60(O* o);
void func_001F9D70(Mtx* m, const CVector_ENM_NIGH& v);
void func_001FA090(Mtx* m, f32 x, f32 y, f32 z);
void func_0023B010(O* o, Mtx& m);
void func_009140B0(O* o);
void func_002F72F0(void* p, s32 a, O* o);
void func_002F74B0(void* p, s32 a, Mtx* m, O* o);
void func_002F7670(void* p, void* q, Mtx& m, O* o);
s32 func_00278A50(O* o);
void func_00214DA0(s32 a, Mtx* m);
void func_00913810(O* o);
void func_00388EA0(void* p, const CVector_ENM_NIGH& v);
}
extern "C" CVector_ENM_NIGH func_00912800(O* o);
extern "C" CVector_ENM_NIGH func_008E5780(void* p);
extern "C" CVector_ENM_NIGH func_001FA620(const void* m, const CVector_ENM_NIGH& v);
extern "C" CVector_ENM_NIGH func_008D0250(CVector_ENM_NIGH& d, const CVector_ENM_NIGH& s);
extern "C" CVector_ENM_NIGH func_001F9D00(const Mtx& m);
extern "C" CVector_ENM_NIGH func_001F9CF0(const Mtx& m);
extern "C" CVector_ENM_NIGH func_001F9C80(const Mtx& m);
extern "C" CVector_ENM_NIGH func_001F9C90(const Mtx& m);
extern "C" CVector_ENM_NIGH func_001F9CA0(const Mtx& m);
extern "C" CVector_ENM_NIGH func_008D29B0(const CVector_ENM_NIGH& v, f32 f);
extern "C" CVector_ENM_NIGH func_008D1D10(const CVector_ENM_NIGH& a, const CVector_ENM_NIGH& b);
extern "C" Mtx func_001FA410(const CVector_ENM_NIGH& v);
extern "C" Q4 func_001F8B90(const Mtx& m);
extern "C" Mtx func_001FA300(f32 f);
inline void* GetMgr() {
    if (!D_00873234) {
        if (!D_00874144) {
            func_002AF3C0(D_00983290);
            func_00539F80(D_00983290, (void*)func_002AF400, D_00983710);
            D_00874144 = 1;
        }
        D_00873234 = D_00983290;
    }
    return D_00873234;
}
extern "C" void func_00911500(O* o, f32 dt) {
    if (o->v520.y < D_00872F48->f168) {
        if (func_00681890(o->pA78, D_00978FB8)) func_009122B0(o, D_00978FB8);
    }
    o->i1104 = (s32)((f32)o->i1104 + dt);
    o->f112C = o->f112C + 0.016666668f * dt;
    func_00912820(o, dt);
    TP tp;
    tp.t = dt;
    tp.n = o->i1104;
    func_00161D50(o->mA0C, &tp);
    if (o->b1100 == 1) {
        CVector_ENM_NIGH v = func_00912800(o);
        o->b1100 = 1;
        func_00912610(o, &v, o->pD00->f0);
    }
    if (o->i1110 != -1) {
        if (func_002AF860(GetMgr(), o->i1110)) {
            Mtx m;
            func_0039CCF0(o->pD68, D_00979048, &m, &o->mEE0);
            func_002AFA30(GetMgr(), o->i1110, &m);
        }
    }
    if (o->i1150 != 0) {
        if (o->i1154 != 0) {
            o->f1094 = o->f10A4 * D_008709B4;
        } else {
            o->f1094 = o->f1094 + o->f10A4 * D_008709B4;
        }
    }
    if (o->i1168 == 0) {
        CVector_ENM_NIGH r(func_008E5780((char*)o->p594 + 0x20).x, func_008E5780((char*)o->p594 + 0x20).y,
                     func_008E5780((char*)o->p594 + 0x20).z);
        CVector_ENM_NIGH w;
        func_001F94D0(&r, -0.5f);
        r.z = r.y;
        r.y = 0.0f;
        s32 t = o->p594->i138;
        if (t == 3) {
            func_0039CC40(o->p594);
            r.x = r.x * -1.0f;
            func_008D0250(w, func_001FA620(o->m1030, r));
            o->f1090 = w.x;
            o->f1098 = w.z;
        } else if (t == 2) {
            func_008D0250(w, func_001FA620(o->m1030, r));
            o->f1090 = w.x;
            o->f1098 = w.z;
        }
        if (o->f1090 > 15.0f || o->f1090 < -15.0f) o->f1090 = 0.0f;
        if (o->f1098 > 15.0f || o->f1098 < -15.0f) o->f1098 = 0.0f;
    }
    if (o->i114C != 0) func_00912950(o, dt);
    if (o->i1140 != 0) {
        func_00279180(o);
        o->p594->v13(dt * o->f1128);
        if (o->pD8 != 0) {
            func_002AEAF0(o->pD8, o->v520);
            func_002AEB30(o->pD8, o->v530);
            func_002AEB60(o->pD8);
        }
        func_00912B60(o);
        if (o->i1118 != 0) {
            char* names[2] = {D_00979028, D_00979038};
            s32 i = 0;
            Node* e = (Node*)&o->list;
            for (It it = o->list.begin(); it.p != e; ++it) {
                if ((*it).h != -1) {
                    Mtx n;
                    Mtx m(o->v24());
                    s32 idx = ((u32)i < o->i1118 >> 1) ^ 1;
                    if (i % 2 == 0) {
                        func_0039CCF0(o->p594, names[idx], &n, &m);
                        func_001F9D70(&n, func_008D1D10(func_008D1D10(func_001F9D00(n), func_008D29B0(func_001F9C90(n), 1.0f)),
                                                        func_008D29B0(func_001F9CF0(n), 0.5f)));
                    } else {
                        func_0039CCF0(o->p594, names[idx], &n, &m);
                        func_001F9D70(&n, func_008D1D10(func_008D1D10(func_001F9D00(n), func_008D29B0(func_001F9CA0(n), 1.0f)),
                                                        func_008D29B0(func_001F9CF0(n), 0.5f)));
                    }
                    func_001FA090(&n, 2.5f, 3.0f, 2.5f);
                    Elem& el = *it;
                    func_002AFA30(GetMgr(), el.h, &n);
                    i++;
                }
            }
        }
    }
    func_0023B010(o, o->v24());
    func_009140B0(o);
    for (s32 i = 0; i < 4; i++) {
        if (o->i116C[i] != 0) {
            void* e = o->mAB0[i];
            func_002F72F0(e, 1, o);
            if (i != 2) {
                if (i == 1) {
                    Mtx m1(D_007C2DE0);
                    Mtx m2(D_007C2DE0);
                    Mtx m3(o->v24());
                    func_0039CCF0(o->p594, D_00978FF0, &m1, &m3);
                    m2 = func_001FA410(func_001F9D00(m1));
                    Q4 q = func_001F8B90(m1);
                    func_001FA300(q.y);
                    func_002F74B0(e, 0, &m2, o);
                } else {
                    func_002F7670(e, o->p594, o->v24(), o);
                }
            } else {
                Mtx m(o->v24());
                if (o->iCFC == 4) {
                    CVector_ENM_NIGH a = func_001F9C80(m);
                    CVector_ENM_NIGH b = func_001F9D00(m);
                    func_001F9D70(&m, func_008D1D10(b, func_008D29B0(a, 5.0f)));
                }
                func_002F74B0(e, 0, &m, o);
            }
        } else {
            func_002F72F0(o->mAB0[i], 0, o);
        }
    }
    Mtx m;
    if (func_00278A50(o)) {
        m = o->v24();
        func_0039CCF0(o->p594, D_00978FF0, &o->mEE0, &m);
    } else {
        if (o->iD0 != 0) {
            func_00214DA0(o->iD0, &m);
            func_001F9D70(&m, func_008D1D10(func_001F9D00(m), func_008D29B0(func_001F9CF0(m), -2.0f)));
            func_001FA490(&o->mEE0, &m);
        }
        if (o->iFB0 == 0) {
            func_002F72F0(o->mF20, 1, o);
            func_002F74B0(o->mF20, 0, &o->mEE0, o);
        } else {
            func_002F72F0(o->mF20, 0, o);
        }
    }
    func_00913810(o);
    func_00388EA0(o->mA64, o->v520);
}
