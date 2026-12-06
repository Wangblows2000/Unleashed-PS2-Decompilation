#include "common.h"
extern "C" {
void* func_000D6BD0(unsigned);
void func_000D15C0(void*);
void func_00985540(void*, void*, void*);
}
void* operator new(unsigned n) { return func_000D6BD0(n); }
class CC_00163E30 { public: CC_00163E30(); virtual void v0(); virtual void v1(); virtual void v2(); virtual ~CC_00163E30() {} char pad[0x74]; };
class CStateMachine_BossDarkGaiaSecond_CState : public CC_00163E30 { public: virtual ~CStateMachine_BossDarkGaiaSecond_CState() {} };
class BossDarkGaiaSecond_CStateAtk8 : public CStateMachine_BossDarkGaiaSecond_CState { public: int a; char pad2[0x88 - 0x7C]; BossDarkGaiaSecond_CStateAtk8() { a = -1; } virtual ~BossDarkGaiaSecond_CStateAtk8() {} };
class boost_detail_sp_counted_base_GAIA_2ND { public: long use; long weak; boost_detail_sp_counted_base_GAIA_2ND() { use = 1; weak = 1; } virtual ~boost_detail_sp_counted_base_GAIA_2ND() {} };
class C_0086F1B0 : public boost_detail_sp_counted_base_GAIA_2ND { public: BossDarkGaiaSecond_CStateAtk8* p; C_0086F1B0(BossDarkGaiaSecond_CStateAtk8* q) { p = q; } virtual ~C_0086F1B0() {} };
class std_exception_GAIA_2ND { public: virtual ~std_exception_GAIA_2ND() {} };
class std_bad_alloc_GAIA_2ND : public std_exception_GAIA_2ND { public: virtual ~std_bad_alloc_GAIA_2ND() { func_000D15C0(this); } };
struct SP { BossDarkGaiaSecond_CStateAtk8* p; boost_detail_sp_counted_base_GAIA_2ND* c; };
extern "C" void func_00993D00(SP* s) {
  BossDarkGaiaSecond_CStateAtk8* p = new BossDarkGaiaSecond_CStateAtk8;
  s->p = p;
  s->c = 0;
  s->c = new C_0086F1B0(p);
  if (!s->c) {
    delete p;
    std_bad_alloc_GAIA_2ND e;
  }
  func_00985540(&s->c, p, p);
}
