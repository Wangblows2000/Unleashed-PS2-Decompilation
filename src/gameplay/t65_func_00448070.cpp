#include "common.h"
extern "C" void func_001F94C0(void* p);
class CVector {
public:
    f32 x, y, z;
    CVector() { func_001F94C0(this); }
    virtual ~CVector() {}
};
class CMessage {
public:
    s32 f0;
    s32 f4;
    s32 f8;
    CMessage() : f0(0) {}
    virtual ~CMessage() {}
};
struct E {};
class Message_MsgForwardAutoRunCamTargetInfo : public CMessage {
public:
    E* e;
    void* p;
    CVector* a;
    CVector* b;
    Message_MsgForwardAutoRunCamTargetInfo(E* e_, void* p_, CVector* a_, CVector* b_) : e(e_), p(p_), a(a_), b(b_) {}
    virtual ~Message_MsgForwardAutoRunCamTargetInfo() {}
};
#define V8(n) virtual void v##n##a(); virtual void v##n##b(); virtual void v##n##c(); virtual void v##n##d(); virtual void v##n##e(); virtual void v##n##f(); virtual void v##n##g(); virtual void v##n##h();
class UnkVirt_00448070 {
public:
    char pad[0x1C];
    V8(0) V8(1) V8(2) V8(3) V8(4) V8(5) V8(6) V8(7) V8(8) V8(9) V8(10) V8(11) V8(12) V8(13) V8(14)
    virtual void w0(); virtual void w1(); virtual void w2();
    virtual void call(CMessage* f);
};
extern void* D_00872F48;
extern "C" UnkVirt_00448070* func_001ED790(void* a, s32 b, s32 c);
extern "C" void func_00448070(void* self, void* p) {
    E e;
    CVector a;
    CVector b;
    UnkVirt_00448070* o = func_001ED790(D_00872F48, 0, 0);
    if (o) {
        Message_MsgForwardAutoRunCamTargetInfo f(&e, p, &a, &b);
        o->call(&f);
    }
}
