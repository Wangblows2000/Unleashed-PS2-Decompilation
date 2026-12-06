#include "common.h"
class X_2862A0 {
public:
    virtual void v0();
    virtual ~X_2862A0();
};
class B_2862A0 {
public:
    void* p;
    virtual ~B_2862A0();
    virtual void v1(void*);
};
class O_2862A0 : public B_2862A0 {
public:
    s32 n;
    union {
        X_2862A0* x;
        void (*fn)(void*);
    };
    s32 type;
};
extern "C" void func_0028DF20(void*);
extern "C" void func_0027F690(const char*);
extern "C" char D_007CB6A0[];
extern "C" void func_002862A0(O_2862A0* o) {
    if (--o->n == 0) {
        void* p = o->p;
        if (p) {
            switch (o->type) {
            case 0:
                if (p) {
                    func_0028DF20(p);
                    o->p = 0;
                }
                break;
            case 1:
                o->v1(p);
                break;
            case 2:
                break;
            case 3:
                o->fn(p);
                o->fn = 0;
                break;
            case 4:
                if (o->x) o->x->v0();
                if (o->x) {
                    delete o->x;
                    o->x = 0;
                }
                break;
            default:
                func_0027F690(D_007CB6A0);
                break;
            }
        }
        delete o;
    }
}
