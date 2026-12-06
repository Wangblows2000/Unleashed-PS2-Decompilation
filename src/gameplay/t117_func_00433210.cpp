#include "common.h"
class CVector;
extern "C" void func_001F9760(CVector*, const void*);
class CVector {
public:
    f32 x, y, z;
    CVector(const void* o) { func_001F9760(this, o); }
    CVector(const CVector& o) { func_001F9760(this, &o); }
    virtual ~CVector() {}
};
struct Node { Node* prev; Node* next; };
struct It {
    Node* n;
    It(Node* p) : n(p) {}
    It(const It& o) : n(o.n) {}
};
class CC_00109CA0;
extern "C" It func_00109B10(CC_00109CA0*, It, It);
class CC_00109CA0 {
public:
    s32 size;
    Node head;
    CC_00109CA0();
    It begin() { return It(head.next); }
    It end() { return It(&head); }
    ~CC_00109CA0() { func_00109B10(this, begin(), end()); }
};
class CMessage {
public:
    s32 m0;
    s32 m4;
    s32 m8;
    CMessage() : m0(0) {}
    virtual ~CMessage() {}
};
class Message_MsgGetSonicGearType : public CMessage {
public:
    s32* pcnt;
    Message_MsgGetSonicGearType(s32* p) : pcnt(p) {}
    virtual ~Message_MsgGetSonicGearType() {}
};
class UnkVirt_00433210 {
public:
    char pad[0x1C];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43();
    virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47();
    virtual void v48(CMessage*);
};
struct M { char b[0x40]; };
extern "C" char* D_00872F48;
extern "C" void* func_00109540(void*, s32);
extern "C" void func_001FD0F0(void*, CC_00109CA0*, s32);
extern "C" UnkVirt_00433210* func_001ED790(char*, s32, s32);
extern "C" M func_001F9E20(void*);
extern "C" CVector func_001DA790(const M&, const CVector&);
extern "C" CVector func_000DB420(const CVector&, const CVector&);
struct S { char pad0[0xC0]; char mC0[0x228 - 0xC0]; f32 m228; char pad22C[0x240 - 0x22C]; u8 m240; };
extern "C" s32 func_00433210(S* self) {
    {
        CC_00109CA0 l;
        func_001FD0F0(func_00109540(self, 0), &l, 0);
        if (l.size == 0) {
            if (self->m240) {
                self->m240 = 0;
                goto cont;
            }
            return 0;
        }
        self->m240 = 1;
    }
cont:
    UnkVirt_00433210* w = func_001ED790(D_00872F48, 0, 0);
    s32 cnt = 0;
    {
        Message_MsgGetSonicGearType v(&cnt);
        w->v48(&v);
        if (cnt < 2) return 0;
    }
    CVector a(D_00872F48 + 0xE0);
    CVector b(D_00872F48 + 0xD0);
    func_000DB420(a, func_001DA790(func_001F9E20(self->mC0), a));
    func_000DB420(b, func_001DA790(func_001F9E20(self->mC0), b));
    if (a.z < self->m228) return 0;
    if (b.z > self->m228) return 0;
    return 1;
}
