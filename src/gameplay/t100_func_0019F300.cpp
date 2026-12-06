#include "common.h"
extern "C" void* func_000D6BD0(u32 n);
extern "C" void HeapStack_Push(s32 n);
extern "C" void HeapStack_Pop();
extern "C" void func_001F9760(void* d, const void* s);
class CVector {
public:
    f32 x, y, z;
    CVector(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    CVector(const CVector& o) { func_001F9760(this, &o); }
    virtual ~CVector() {}
};
class CMessage {
public:
    s32 f0;
    char pad4[8];
    CMessage() : f0(0) {}
    virtual ~CMessage();
};
class CMessageTypeSet : public CMessage {
public:
    CMessageTypeSet() {}
    virtual ~CMessageTypeSet();
};
class Message_MsgShakeCamera : public CMessageTypeSet {
public:
    f32 f10;
    f32 f14;
    s32 f18;
    s32 pad1C;
    CVector v;
    s32 f30;
    char pad34[0xC];
    Message_MsgShakeCamera(f32 a, f32 b, s32 c, const CVector& vv) : f10(a), f14(b), f18(c), v(vv), f30(0) {}
    virtual ~Message_MsgShakeCamera();
};
class boost_detail_sp_counted_base {
public:
    long use;
    long weak;
    boost_detail_sp_counted_base() : use(1), weak(1) {}
    virtual ~boost_detail_sp_counted_base();
};
class boost_detail_sp_counted_impl_p_Message_MsgShakeCamera : public boost_detail_sp_counted_base {
public:
    Message_MsgShakeCamera* p;
    boost_detail_sp_counted_impl_p_Message_MsgShakeCamera(Message_MsgShakeCamera* q) : p(q) {}
    virtual ~boost_detail_sp_counted_impl_p_Message_MsgShakeCamera();
};
class std_exception { public: std_exception() {} virtual ~std_exception() {} };
class std_bad_alloc : public std_exception { public: std_bad_alloc() {} virtual ~std_bad_alloc() {} };
extern "C" void func_000D15C0(const std_bad_alloc& e);
struct SCT {
    boost_detail_sp_counted_base* pi;
    SCT(Message_MsgShakeCamera* p) : pi(0) {
        pi = new boost_detail_sp_counted_impl_p_Message_MsgShakeCamera(p);
        if (pi == 0) {
            delete p;
            func_000D15C0(std_bad_alloc());
        }
    }
};
extern "C" void func_000E9D30(SCT* c, Message_MsgShakeCamera* a, Message_MsgShakeCamera* b);
struct SPT {
    Message_MsgShakeCamera* px;
    SCT pn;
    SPT(Message_MsgShakeCamera* p) : px(p), pn(p) { func_000E9D30(&pn, p, p); }
};
extern "C" SPT func_0019F300(const f32& a, const f32& b, const s32& c) {
    HeapStack_Push(2);
    Message_MsgShakeCamera* p = new Message_MsgShakeCamera(a, b, c, CVector(0.0f, 1.0f, 0.0f));
    HeapStack_Pop();
    return SPT(p);
}
