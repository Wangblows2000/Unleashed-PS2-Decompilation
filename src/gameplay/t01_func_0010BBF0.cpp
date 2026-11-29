#include "common.h"
class UnkVirt_0010BBF0 { public: char pad[0x28]; virtual void v0(); virtual int v1(); };
extern "C" UnkVirt_0010BBF0* func_0010A090(void*, int);
extern "C" int func_0010BBF0(char* self, int a, int b, int key, int** out) {
    UnkVirt_0010BBF0* o = func_0010A090(*(void**)(self + 0xC), key);
    if (o) {
        int* p = *out;
        if (p) {
            p[0] = *(int*)(self + 8);
            p[1] = a;
            p[2] = b;
            return o->v1();
        }
    }
    return 0;
}
