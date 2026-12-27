/* every access the console traps (address error) and this core has to report: 2, 4 and 8 bytes, load and store; the good_* ones must stay silent */
#include <kos.h>
static unsigned char b[64] __attribute__((aligned(32)));
#define F __attribute__((noinline)) 
F unsigned bad_load2(const unsigned char *p) { return *(const volatile unsigned short *)p; }
F unsigned bad_load4(const unsigned char *p) { return *(const volatile unsigned *)p; }
F void bad_store2(unsigned char *p) { *(volatile unsigned short *)p = 1; }
F void bad_store4(unsigned char *p) { *(volatile unsigned *)p = 1; }
F unsigned good_load4(const unsigned char *p) { return *(const volatile unsigned *)p; }
F void good_store4(unsigned char *p) { *(volatile unsigned *)p = 1; }
void bad_load8(void *p); void bad_store8(void *p); void good_load8(void *p); void good_store8(void *p); void bad_mode(void); void bad_const(void);
__asm__(".text\n.align 2\n_bad_load8: fschg\n fmov @r4,dr0\n rts\n fschg\n_good_load8: fschg\n fmov @r4,dr0\n rts\n fschg\n"
        "_bad_store8: fschg\n fmov dr0,@r4\n rts\n fschg\n_good_store8: fschg\n fmov dr0,@r4\n rts\n fschg\n_bad_mode: fschg\n rts\n nop\n"
        ".align 2\n_bad_const: mov.l 1f,r1\n mov.l @r1,r0\n rts\n nop\n.align 2\n1: .long 0x8c200002\n");
int main(void) {
    *(volatile unsigned *)0xFF000010 = 5;       /* MMU on, as in the game: only then the recompiler takes the path with the check */
    for (int i = 0; i < 1500; i++) {
        bad_load2(b + 1); bad_load4(b + 2); bad_store2(b + 3); bad_store4(b + 6); bad_load8(b + 4); bad_store8(b + 12);
        good_load4(b + 4); good_store4(b + 8); good_load8(b + 8); good_store8(b + 16);
    }
    for (int i = 0; i < 3; i++) bad_const();   /* a constant address */
    bad_mode(); __asm__ volatile("fschg");
    printf("SELF done\n");
    for (;;) thd_sleep(100);
}
