// Family template: dest <- func(); a 4-float struct returned in memory, stored field by field at four offsets. Names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
struct W19Q_@SELF@ { f32 x, y, z, w; };
struct W19D_@SELF@ {
    void set(const W19Q_@SELF@& q) {
        u8* s = (u8*)this;
        *(f32*)(s + @N0@) = q.x; *(f32*)(s + @N1@) = q.y; *(f32*)(s + @N2@) = q.z; *(f32*)(s + @N3@) = q.w;
    }
};
extern "C" W19Q_@SELF@ func_@A0@();
extern "C" void func_@SELF@(W19D_@SELF@* self) {
    self->set(func_@A0@());
}
