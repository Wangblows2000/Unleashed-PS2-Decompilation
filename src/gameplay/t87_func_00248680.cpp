#include "common.h"
struct P { char pad[0x10]; f32 f10; char pad2[0xC]; f32 a[4]; f32 b[4]; };
inline void setA(P* p, f32 y) { p->a[0] = 0.0f; p->a[1] = y; p->a[2] = 0.0f; p->a[3] = 0.0f; p->a[3] = p->f10; }
inline void setB(P* p, f32 y) { p->b[0] = 0.0f; p->b[1] = y; p->b[2] = 0.0f; p->b[3] = 0.0f; p->b[3] = p->f10; }
extern "C" void func_00248680(char* s, int mode) {
    if (*(int*)(s + 0x55C) && *(P**)(s + 0x374)) {
        switch (mode) {
        default:
            setA(*(P**)(s + 0x374), 0.3f);
            setB(*(P**)(s + 0x374), 0.7f);
            (*(P**)(s + 0x374))->f10 = 0.3f;
            break;
        case 1:
            setB(*(P**)(s + 0x374), 0.7f);
            break;
        case 2:
            setA(*(P**)(s + 0x374), 0.5f);
            setB(*(P**)(s + 0x374), 0.7f);
            (*(P**)(s + 0x374))->f10 = 0.3f;
            break;
        case 3:
            setA(*(P**)(s + 0x374), 0.35f);
            setB(*(P**)(s + 0x374), 0.4f);
            (*(P**)(s + 0x374))->f10 = 0.35f;
            break;
        }
    }
    *(int*)(s + 0x41C) = mode;
}
