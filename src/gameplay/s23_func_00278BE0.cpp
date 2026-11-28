#include "common.h"
extern "C" f32 D_0087046C;
extern "C" void func_00278BE0(int self, f32* p, f32 a, f32 b, f32 c, f32 d) {
    if (a > 0.0f) {
        if (a > d) {
            f32 t = *p + c;
            *p = t;
            if (t > b) *p = b;
        } else {
            *p = D_0087046C * a;
        }
    } else if (a < 0.0f) {
        if (a < -d) {
            f32 t = *p - c;
            *p = t;
            if (t < -b) *p = -b;
        } else {
            *p = D_0087046C * a;
        }
    } else {
        *p = 0.0f;
    }
}
