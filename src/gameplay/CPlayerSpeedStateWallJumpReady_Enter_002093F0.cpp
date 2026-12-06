#include "common.h"
class CVector { public: char pad[0xC]; virtual ~CVector() {} };
class P { public: virtual void v0(); };
class Q {
public:
  virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
  virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
  virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
  virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
  virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35(void* s);
};
struct Str { Str(void* s); char pad[16]; };
extern "C" char D_007C2DD0[]; extern "C" char D_007C4610[];
extern "C" Q* func_00164070();
extern "C" void func_0016E2C0(Q*, int);
extern "C" void func_001832D0(Q*, char*);
extern "C" void func_001871A0(Q*, float);
extern "C" CVector func_00185EE0(Q*);
extern "C" CVector func_0016FF70(CVector*);
extern "C" void func_001859B0(Q*, CVector*);
extern "C" void func_000DCC90(void*, char*);
extern "C" void func_000D2760(void*, int);
struct Bs { char pad[16]; };
extern "C" void CPlayerSpeedStateWallJumpReady_Enter() {
  Bs s;
  Q* q = func_00164070();
  func_0016E2C0(q, 0x3E);
  func_001832D0(q, D_007C2DD0);
  func_001871A0(q, -1.0f);
  { CVector a = func_00185EE0(q);
  CVector b = func_0016FF70(&a);
  func_001859B0(q, &b); }
  func_000DCC90(&s, D_007C4610);
  q->v35(&s);
  func_000D2760(&s, -1);
}
/* CPlayerSpeedStateWallJumpReady_Enter was func_002093F0 (address 0x002093F0); evidence: analysis/naming/names.csv */
