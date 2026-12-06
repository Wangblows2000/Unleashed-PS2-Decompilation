#include "common.h"
extern "C" void* func_000D6BD0(u32);
extern "C" void HeapStack_Push(s32);
extern "C" void HeapStack_Pop(void);
class CMessage_LANCER {
public:
    s32 m0; s32 m4; s32 m8;
    static void* operator new(u32 n) { return func_000D6BD0(n); }
    CMessage_LANCER() : m0(0) {}
    virtual ~CMessage_LANCER();
};
class CMessageTypeSet_LANCER : public CMessage_LANCER {
public:
    CMessageTypeSet_LANCER() {}
    virtual ~CMessageTypeSet_LANCER();
};
class Message_MsgForwardAutoRunMode_LANCER : public CMessageTypeSet_LANCER {
public:
    s32 m10; u8 m14; u8 m15;
    Message_MsgForwardAutoRunMode_LANCER(s32 a) : m10(a), m14(1), m15(1) {}
    virtual ~Message_MsgForwardAutoRunMode_LANCER();
};
class boost_detail_sp_counted_base_LANCER {
public:
    long use; long weak;
    static void* operator new(u32 n) { return func_000D6BD0(n); }
    boost_detail_sp_counted_base_LANCER() : use(1), weak(1) {}
    virtual ~boost_detail_sp_counted_base_LANCER();
};
class boost_detail_sp_counted_impl_p_Message_MsgForwardAutoRunMode_LANCER : public boost_detail_sp_counted_base_LANCER {
public:
    Message_MsgForwardAutoRunMode_LANCER* px;
    boost_detail_sp_counted_impl_p_Message_MsgForwardAutoRunMode_LANCER(Message_MsgForwardAutoRunMode_LANCER* p) : px(p) {}
    virtual ~boost_detail_sp_counted_impl_p_Message_MsgForwardAutoRunMode_LANCER();
};
class C_0086DFD0 { public: virtual ~C_0086DFD0() {} };
class std_bad_alloc_LANCER : public C_0086DFD0 { public: virtual ~std_bad_alloc_LANCER() {} };
extern "C" void func_000D15C0(const std_bad_alloc_LANCER&);
extern "C" void func_00993E30(boost_detail_sp_counted_base_LANCER**, Message_MsgForwardAutoRunMode_LANCER*, Message_MsgForwardAutoRunMode_LANCER*);
extern "C" u8 D_0086DB50[];
extern "C" u8 D_0086DB10[];
extern "C" u8 D_0086DF78[];
struct Raw { s32 m0; s32 m4; s32 m8; void* vt; s32 m10; u8 m14; u8 m15; };
struct SP { Message_MsgForwardAutoRunMode_LANCER* px; boost_detail_sp_counted_base_LANCER* pn; };
extern "C" void func_00994060(SP* s, s32 a) {
    HeapStack_Push(2);
    Raw* r;
    if ((r = (Raw*)func_000D6BD0(0x18)) != 0) {
        r->vt = D_0086DB50;
        r->m0 = 0;
        r->vt = D_0086DB10;
        r->vt = D_0086DF78;
        r->m10 = a;
        r->m14 = 1;
        r->m15 = 1;
    }
    Message_MsgForwardAutoRunMode_LANCER* p = (Message_MsgForwardAutoRunMode_LANCER*)r;
    HeapStack_Pop();
    s->px = p;
    s->pn = 0;
    boost_detail_sp_counted_base_LANCER* q = new boost_detail_sp_counted_impl_p_Message_MsgForwardAutoRunMode_LANCER(p);
    s->pn = q;
    if (q == 0) {
        delete p;
        func_000D15C0(std_bad_alloc_LANCER());
    }
    func_00993E30(&s->pn, p, p);
}
