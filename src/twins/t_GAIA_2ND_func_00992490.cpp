#include "common.h"
extern "C" {
void HeapStack_Push(int);
void HeapStack_Pop();
void* func_000D6BD0(unsigned);
void func_000D15C0(void*);
void func_00985540(void*, void*, void*);
}
void* operator new(unsigned n) { return func_000D6BD0(n); }
class CMessage_GAIA_2ND { public: int a; char pad[8]; CMessage_GAIA_2ND() { a = 0; } virtual ~CMessage_GAIA_2ND() {} };
class CMessageTypeSet_GAIA_2ND : public CMessage_GAIA_2ND { public: virtual ~CMessageTypeSet_GAIA_2ND() {} };
class Message_MsgSetDeadHeight : public CMessageTypeSet_GAIA_2ND { public: f32 b; Message_MsgSetDeadHeight(f32 v) { b = v; } virtual ~Message_MsgSetDeadHeight() {} };
class boost_detail_sp_counted_base_GAIA_2ND { public: long use; long weak; boost_detail_sp_counted_base_GAIA_2ND() { use = 1; weak = 1; } virtual ~boost_detail_sp_counted_base_GAIA_2ND() {} };
class boost_detail_sp_counted_impl_p_Message_MsgSetDeadHeight : public boost_detail_sp_counted_base_GAIA_2ND { public: Message_MsgSetDeadHeight* p; boost_detail_sp_counted_impl_p_Message_MsgSetDeadHeight(Message_MsgSetDeadHeight* q) { p = q; } virtual ~boost_detail_sp_counted_impl_p_Message_MsgSetDeadHeight() {} };
class std_exception_GAIA_2ND { public: virtual ~std_exception_GAIA_2ND() {} };
class std_bad_alloc_GAIA_2ND : public std_exception_GAIA_2ND { public: virtual ~std_bad_alloc_GAIA_2ND() { func_000D15C0(this); } };
struct SP { Message_MsgSetDeadHeight* p; boost_detail_sp_counted_base_GAIA_2ND* c; };
extern "C" void func_00992490(SP* s, f32* f) {
  HeapStack_Push(2);
  Message_MsgSetDeadHeight* p = new Message_MsgSetDeadHeight(*f);
  HeapStack_Pop();
  s->p = p;
  s->c = 0;
  s->c = new boost_detail_sp_counted_impl_p_Message_MsgSetDeadHeight(p);
  if (!s->c) {
    delete p;
    std_bad_alloc_GAIA_2ND e;
  }
  func_00985540(&s->c, p, p);
}
