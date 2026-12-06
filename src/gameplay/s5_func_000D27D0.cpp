#include "common.h"
struct V3 { f32 x, y, z; };
class CC_Displayer { public: char pad[0x18]; virtual void v0() {} CC_Displayer(void* p, int b, int c); };
class DisplayerBase : public CC_Displayer {
public:
  f32 x, y, z; int q;
  virtual void v0() {}
  DisplayerBase(int q_, void* p, V3 v);
};
DisplayerBase::DisplayerBase(int q_, void* p, V3 v) : CC_Displayer(p, 0, 1000) {
  q = q_; x = v.x; y = v.y; z = v.z;
}
