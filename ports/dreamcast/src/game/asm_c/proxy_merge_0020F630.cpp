/* func_0020F630 (proxy, collector of the start position, collector of the cast): brings the proxy's contact list up to date. Contacts that
 * are still there are refreshed, the nearest new ones and the first of the cast are added, near duplicates go. Test: tests/asm_c/test_charproxy.sh. */
#include "proxy.h"
#define CONTACT(i) (W(self + 0xD0) + (u32)(i) * 48)
static NOI void replace(u32 self, u32 c, u32 l) {
    if (W(l + 0x28) != W(c + 0x28)) { func_00213140(self, c); func_002130D0(self, l); }
    copy_contact(c, l);
}
static NOI void push(u32 self, u32 c) { contact_push(self, c); }
static NOI void drop(u32 self, u32 i) {
    func_00213140(self, CONTACT(i));
    const u32 n = W(self + 0xD4) - 1;
    W(self + 0xD4) = n;
    copy_contact(CONTACT(i), CONTACT(n));
}
extern "C" u32 func_0020F630(u32 self, u32 start, u32 cast) {   /* argmask: 3 0 0 - */
    U8(self + 0xDC) = 1;
    Arr a;
    u32 n = W(start + 0x14);
    arr_get(a, n, 48);
    f32 least = 1000000.0f;
    for (u32 i = 0; (s32)i < (s32)n; i++) {
        copy_contact(a.p + i * 48, W(start + 0x10) + i * 48);
        const f32 d = F(a.p + i * 48 + 0x1C);
        if (d < least) least = d;
    }
    for (s32 i = (s32)W(self + 0xD4) - 1; i >= 0; i--) {
        const u32 c = CONTACT(i);
        s32 best = -1;
        f32 lim = F(0x0087011Cu);
        for (u32 j = 0; (s32)j < (s32)n; j++) { const f32 d = func_0020FDF0(self, a.p + j * 48, c); if (d < lim) { lim = d; best = (s32)j; } }
        if (best < 0) { drop(self, (u32)i); continue; }
        const u32 l = a.p + (u32)best * 48;
        replace(self, c, l);
        n--;
        copy_contact(l, a.p + n * 48);
    }
    for (u32 j = 0; (s32)j < (s32)n; j++) {
        const u32 l = a.p + j * 48;
        if (!(least == F(l + 0x1C))) continue;
        const s32 k = (s32)func_00210010(self, l);
        if (k >= 0) replace(self, CONTACT(k), l); else push(self, l);
    }
    if ((s32)W(cast + 0x14) > 0) {
        const u32 c = W(cast + 0x10);
        if (func_00210010(self, c) == 0xFFFFFFFFu) push(self, c);
    }
    for (s32 i = (s32)W(self + 0xD4) - 1; i > 0; i--)
        for (s32 j = i - 1; j >= 0; j--)
            if (func_0020FDF0(self, CONTACT(i), CONTACT(j)) < F(0x00870078u)) { drop(self, (u32)i); break; }
    arr_drop(a, 48);
    return 0;
}
