#include "common.h"
extern "C" void HeapStack_Push(int);
extern "C" void HeapStack_Pop();
extern "C" void* func_000D6BD0(unsigned int);
extern "C" void func_000D15C0(void*);
extern "C" void func_000E9D30(void*, void*, void*);
extern "C" void func_001F9760(void*, void*);
void* operator new(unsigned int n) { return func_000D6BD0(n); }
struct Q4 { f32 x, y, z, w; };
class CMessage { public: s32 a; char pad[8]; CMessage() : a(0) {} virtual ~CMessage() {} };
class CMessageTypeSet : public CMessage { public: virtual ~CMessageTypeSet() {} };
class CVector { public: char pad[0xC]; virtual ~CVector() {} CVector(void* s) { func_001F9760(this, s); } };
class Message_MsgSetRestartInfo : public CMessageTypeSet {
public:
    s32 b;
    char pad1[0xC];
    CVector m20;
    Q4 q;
    Message_MsgSetRestartInfo(s32 x, void* s1, const Q4& qq) : b(x), m20(s1) { q = qq; }
    virtual ~Message_MsgSetRestartInfo() {}
};
class boost_detail_sp_counted_base { public: s64 use, weak; virtual ~boost_detail_sp_counted_base() {} boost_detail_sp_counted_base() : use(1), weak(1) {} };
class boost_detail_sp_counted_impl_p_Message_MsgSetRestartInfo : public boost_detail_sp_counted_base { public: Message_MsgSetRestartInfo* p; boost_detail_sp_counted_impl_p_Message_MsgSetRestartInfo(Message_MsgSetRestartInfo* q) : p(q) {} virtual ~boost_detail_sp_counted_impl_p_Message_MsgSetRestartInfo() {} };
class std_exception { public: virtual ~std_exception() {} };
class std_bad_alloc : public std_exception { public: virtual ~std_bad_alloc() {} };
struct SP { Message_MsgSetRestartInfo* px; boost_detail_sp_counted_impl_p_Message_MsgSetRestartInfo* pn; };
extern "C" void Message_MsgSetRestartInfo_MakeSharedPtr(SP* out, s32* a, void* s1, const Q4* q) {
    HeapStack_Push(2);
    Message_MsgSetRestartInfo* p = new Message_MsgSetRestartInfo(*a, s1, *q);
    HeapStack_Pop();
    out->px = p;
    out->pn = 0;
    out->pn = new boost_detail_sp_counted_impl_p_Message_MsgSetRestartInfo(p);
    if (!out->pn) {
        delete p;
        std_bad_alloc e;
        func_000D15C0(&e);
    }
    func_000E9D30(&out->pn, p, p);
}
/* Message_MsgSetRestartInfo_MakeSharedPtr was func_00392B60 (address 0x00392B60); evidence: analysis/naming/names.csv */
