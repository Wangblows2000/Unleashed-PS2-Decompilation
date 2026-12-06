#include "common.h"
extern "C" void func_001F94C0(void*);
extern "C" void func_001F9760(void*, const void*);
class CVector {
public:
    f32 x, y, z;
    CVector() { func_001F94C0(this); }
    CVector(const CVector& o) { func_001F9760(this, &o); }
    virtual ~CVector() {}
};
typedef CVector V;
class CMessage { public: s32 a; char pad[8]; CMessage() : a(0) {} virtual ~CMessage() {} };
class Message_MsgGetPosition : public CMessage { public: V* p; Message_MsgGetPosition(V* v) : p(v) {} virtual ~Message_MsgGetPosition() {} };
class UnkVirt_00487EA0 {
public:
    char pad[0x1C];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43(); virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47();
    virtual void v48(); virtual void v49(); virtual void v50(); virtual void v51(); virtual void v52(); virtual void v53(); virtual void v54(); virtual void v55();
    virtual void v56(); virtual void v57(); virtual void v58(); virtual void v59(); virtual void v60(); virtual void v61(); virtual void v62();
    virtual void v63(CMessage*);
};
class Cnt { public: s64 use; s64 weak; virtual void v0(); virtual void dispose(); virtual void destroy(); };
struct SC {
    Cnt* pi;
    SC(const SC& r) : pi(r.pi) { if (pi != 0) pi->use++; }
    ~SC() {
        Cnt* p = pi;
        if (p != 0) {
            if (--p->use == 0) {
                p->dispose();
                if (--p->weak == 0) p->destroy();
            }
        }
    }
};
struct SP { void* px; SC pn; };
struct It { void* p; It(void* q) : p(q) {} It(const It& o) : p(o.p) {} };
struct List;
extern "C" void func_00109CA0(List*);
extern "C" It func_00109B10(List*, It, It);
struct List {
    s32 size; void* head; void* first;
    List() { func_00109CA0(this); }
    ~List() { func_00109B10(this, It(first), It(&head)); }
};
struct O;
typedef void (O::*PM)();
struct O {
    char pad0[0xC0]; char m0c0[0x1A8 - 0xC0]; void* p1a8; char pad1ac[0x1C8 - 0x1AC]; f32 f1c8; f32 f1cc;
    char pad1d0[0x230 - 0x1D0]; u8 state; char pad231[0x240 - 0x231]; char m240[0x20]; V v260; char pad270[0x2A0 - 0x270]; V v2a0; V v2b0;
    void func_004882A0(); void func_00488370(); void func_00488780(); void func_004887D0(); void func_00488610();
    void func_00487EA0();
};
extern "C" s32 func_001F8160(void*);
extern "C" void* func_00109540(O*, s32);
extern "C" void* func_001090D0(O*, s32);
extern "C" void func_001FD0F0(void*, List*, s32);
extern "C" UnkVirt_00487EA0* func_001ED790(void*, s32, s32);
extern "C" s32 func_001ED750(void*, s32, s32);
extern "C" f32 func_001F94F0(V*, V*);
extern "C" SP Message_MsgDead_MakeSharedPtr();
extern "C" void InvokeTargetByIdWithFileLine(void*, const char*, s32, s32, SP);
extern "C" void func_00487440(void*);
extern "C" V func_000DB420(V*, const V*);
extern "C" void func_001FA0A0(void*);
extern "C" void func_001F9D70(void*, V*);
extern "C" void func_002152F0(void*, void*);
extern "C" void func_001FE260(void*, void*);
extern "C" void func_00488930(O*);
extern "C" void* D_00872F48;
extern "C" char D_007FEB80[];
void O::func_00487EA0() {
    if (state < 5) {
        PM tab[5] = { &O::func_004882A0, &O::func_00488370, &O::func_00488780, &O::func_004887D0, &O::func_00488610 };
        (this->*tab[state])();
    }
    if (func_001F8160(p1a8)) {
        List l;
        func_001FD0F0(func_00109540(this, 0), &l, 0);
        if (l.size == 0) {
            V a;
            UnkVirt_00487EA0* p = func_001ED790(D_00872F48, 0, 0);
            if (p) {
                Message_MsgGetPosition cb(&a);
                p->v63(&cb);
                V b(v2a0);
                V c(a);
                f32 h = v2a0.y - f1c8;
                b.y = 0.0f;
                c.y = 0.0f;
                f32 d = func_001F94F0(&b, &c);
                if (!(h <= a.y) && d < f1cc) {
                    SP sp = Message_MsgDead_MakeSharedPtr();
                    InvokeTargetByIdWithFileLine(m0c0 - 0xA0, D_007FEB80, 0x15F, func_001ED750(D_00872F48, 0, 0), sp);
                }
            }
        }
    }
    func_00487440(m240);
    func_000DB420(&v2b0, &v2a0);
    func_000DB420(&v2a0, &v260);
    func_001FA0A0(m0c0);
    func_001F9D70(m0c0, &v2a0);
    func_002152F0(func_001090D0(this, 0), m0c0);
    func_001FE260(func_00109540(this, 0), m0c0);
    func_00488930(this);
}
