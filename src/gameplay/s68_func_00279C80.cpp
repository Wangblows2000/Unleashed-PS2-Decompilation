#include "common.h"
struct M { f32 f[12]; };
extern "C" M* func_00545650(int, int);
extern "C" void func_00279C80(char* self, char* b) {
    if (*(int*)(self + 0xC) != 0) {
        *(int*)(self + 0xC) = 1;
        int s1 = *(int*)(b + 0x30);
        int i = 0;
        goto test;
    body:
        {
            char* e = *(char**)self + (i << 6);
            M* s3 = (M*)(e + 0x10);
            M* r = func_00545650(s1, *(int*)e);
            r->f[0] = s3->f[0]; r->f[1] = s3->f[1]; r->f[2] = s3->f[2]; r->f[3] = s3->f[3];
            r->f[4] = s3->f[4]; r->f[5] = s3->f[5]; r->f[6] = s3->f[6]; r->f[7] = s3->f[7];
            r->f[8] = s3->f[8]; r->f[9] = s3->f[9]; r->f[10] = s3->f[10]; r->f[11] = s3->f[11];
            i++;
        }
    test:
        if (i < *(int*)(self + 0x10)) goto body;
    }
}
