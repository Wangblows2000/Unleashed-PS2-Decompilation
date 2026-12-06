#include "common.h"
struct O { char pad[0x14]; f32 f14; f32 f18; f32 f1C; };
extern "C" f32 D_00871E90;
extern "C" void* func_00168CE0();
extern "C" f32 func_00168CF0(void*);
extern "C" int func_0016EF10(void*);
extern "C" void func_0016EF00(void*);
extern "C" void func_0016EEF0(void*);
extern "C" int func_001856C0(void*, int);
extern "C" int CPlayerSpeedStatePluginInvincible_vfunc02(O* p) {
  void* s0 = func_00168CE0();
  if (p->f1C + D_00871E90 < func_00168CF0(p)) {
    if (func_0016EF10(s0)) func_0016EF00(s0);
    else func_0016EEF0(s0);
    p->f1C = func_00168CF0(p);
  }
  if (!(p->f18 < 0.0f)) {
    f32 e = p->f14 + p->f18;
    if (e < func_00168CF0(p)) return 0;
  }
  if (func_001856C0(s0, 0x13)) return 0;
  return 1;
}
/* CPlayerSpeedStatePluginInvincible_vfunc02 was func_003CE990 (address 0x003CE990); evidence: analysis/naming/names.csv */
