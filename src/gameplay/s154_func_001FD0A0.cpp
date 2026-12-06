#include "common.h"
class CC_001FA840 { public: virtual void v0() {} char pad[0x38]; CC_001FA840(int a, int b, int c); };
class CShapeCollision : public CC_001FA840 {
public:
  f32 x, y;
  virtual void v0() {}
  CShapeCollision(int b, int c);
};
CShapeCollision::CShapeCollision(int b, int c) : CC_001FA840(0, b, c) {
  x = 0.05000000074505806f; y = 0.10000000149011612f;
}
