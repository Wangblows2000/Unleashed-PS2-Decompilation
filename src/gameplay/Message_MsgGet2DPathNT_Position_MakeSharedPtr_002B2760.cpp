#include "common.h"
extern "C" void HeapStack_Push(int);
extern "C" void HeapStack_Pop();
extern "C" void* func_000D6BD0(unsigned int);
extern "C" void func_000D15C0(void*);
extern "C" void func_000E9D30(void*, void*, void*);
void* operator new(unsigned int n) { return func_000D6BD0(n); }
class CMessage { public: s32 a; char pad[8]; CMessage() : a(0) {} virtual ~CMessage() {} };
class CMessageTypeGet : public CMessage { public: virtual ~CMessageTypeGet() {} };
class Message_MsgGet2DPathNT_Position : public CMessageTypeGet {
public:
    f32 f; void* p; void* q; void* r;
    Message_MsgGet2DPathNT_Position(f32 a, void* b, void* c, void* d) : f(a), p(b), q(c), r(d) {}
    virtual ~Message_MsgGet2DPathNT_Position() {}
};
class boost_detail_sp_counted_base { public: s64 use, weak; virtual ~boost_detail_sp_counted_base() {} boost_detail_sp_counted_base() : use(1), weak(1) {} };
class boost_detail_sp_counted_impl_p_Message_MsgGet2DPathNT_Position : public boost_detail_sp_counted_base { public: Message_MsgGet2DPathNT_Position* p; boost_detail_sp_counted_impl_p_Message_MsgGet2DPathNT_Position(Message_MsgGet2DPathNT_Position* q) : p(q) {} virtual ~boost_detail_sp_counted_impl_p_Message_MsgGet2DPathNT_Position() {} };
class std_exception { public: virtual ~std_exception() {} };
class std_bad_alloc : public std_exception { public: virtual ~std_bad_alloc() {} };
struct SP { Message_MsgGet2DPathNT_Position* px; boost_detail_sp_counted_impl_p_Message_MsgGet2DPathNT_Position* pn; };
extern "C" void Message_MsgGet2DPathNT_Position_MakeSharedPtr(SP* out, f32* pf, void* b, void* c, void* d) {
    HeapStack_Push(2);
    Message_MsgGet2DPathNT_Position* p = new Message_MsgGet2DPathNT_Position(*pf, b, c, d);
    HeapStack_Pop();
    out->px = p;
    out->pn = 0;
    out->pn = new boost_detail_sp_counted_impl_p_Message_MsgGet2DPathNT_Position(p);
    if (!out->pn) {
        delete p;
        std_bad_alloc e;
        func_000D15C0(&e);
    }
    func_000E9D30(&out->pn, p, p);
}
/* Message_MsgGet2DPathNT_Position_MakeSharedPtr was func_002B2760 (address 0x002B2760); evidence: analysis/naming/names.csv */
