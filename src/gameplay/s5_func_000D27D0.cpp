#include "common.h"
struct V3 { f32 x, y, z; };
class CC_000D29F0 { public: char pad[0x18]; virtual void v0() {} CC_000D29F0(void* p, int b, int c); };
class C_0084A1A0 : public CC_000D29F0 {
public:
  f32 x, y, z; int q;
  virtual void v0() {}
  C_0084A1A0(int q_, void* p, V3 v);
};
C_0084A1A0::C_0084A1A0(int q_, void* p, V3 v) : CC_000D29F0(p, 0, 1000) {
  q = q_; x = v.x; y = v.y; z = v.z;
}
