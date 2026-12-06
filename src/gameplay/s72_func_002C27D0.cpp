#include "common.h"
struct E { int a, b, c; int d; int e; };
class CC_002C24A0 { public: int mode; char pad[4]; virtual void v0() {} char pad2[0x14 - 0xC]; E e[2]; CC_002C24A0(); };
class ADXPlayer : public CC_002C24A0 {
public:
  virtual void v0() {}
  ADXPlayer(int m);
};
ADXPlayer::ADXPlayer(int m) : CC_002C24A0() {
  e[1].d = 0;
  mode = m;
  if (m == 1) { for (int i = 0; i < 2; i++) { e[i].b = 0; e[i].c = 0; e[i].a = 6; } }
  else if (m == 2) { for (int i = 0; i < 2; i++) { e[i].b = 0; e[i].c = 0; e[i].a = 6; } }
}
