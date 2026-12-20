/* Cutscene skip on Start (ld --wrap, Makefile GAME_WRAPS; docs/COMPATIBILITY.md "Cutscene skip"). Both wraps answer
 * the original scripts' own questions, so a skipped scene leaves through the script's own end path and the next state
 * is the one the scene reaches when it is watched. Start is the game's own PRESS edge of the menu pad layer
 * (CPadAttach layer 0 state {ON, OFF, PRESS, RELEASE, REPEAT}, logical bit 4 = Start, table 0x007540B0): a Start
 * held across a scene change gives no edge. Plain C, no KOS headers.
 *
 * 1. SFD movies. The original skip is CMainSeqManager::CheckSkipMovie (script method -> func_00410380 ->
 *    func_0040E680(this, movie_no)), asked every frame by movie.nut PlayMovie and attract.nut MovieOP; a 1 makes the
 *    script leave its play loop: g_MovieManager.Stop / Finalize, SetMovieFlg, subtitle and key-navi teardown (the
 *    Sofdec shim's mwPlyStop keys the movie audio off). The original answers 1 for a Start press only when
 *    - no system error / pause is up (func_0040E830) and the pad check flag this+0x5C is set, and
 *    - movie_no is outside 1..59 (logos, attract opening), or the movie was watched before (save flag, func_0036CB90),
 *      or the session flag this+0x20+movie_no is set (script SetMovieSkipFlg, after a movie was played once).
 *    So a story movie cannot be skipped on its first viewing. Added here: the first viewing takes the same path. The
 *    original function is asked again with the session flag set for the call (flag restored), so every other
 *    condition, the pad read and the Start edge stay the original's.
 *
 * 2. Talk scenes (talk.nut CTalk::SetBalloonTalk: the story "2D event" dialogues and NPC talk; text advanced by
 *    pad_.IsOn("PRESS", "OK"), script method -> func_0031C470 = CPadInfo_SqDispatch0031C860 -> func_0031B790). The original has no
 *    skip. Added: a Start press while a text box polls for OK arms a fast-forward: until the scene ends, every such
 *    poll from SetBalloonTalk is answered 1, so the script completes and advances each box by itself and runs every
 *    statement it runs when the player presses the button (flags, sounds, the scene's own close). It stops at
 *    - any pad_ poll from another script function (SetBalloonSelect*: a choice is the player's; menus, world map),
 *    - a change of the game mode word, or 90 game updates without a text poll (scene over).
 *    Polls from any other caller, and every other IsOn query, go to the original unchanged. */
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#define CS_ARGS uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t t0, uint32_t t1, uint32_t t2, uint32_t t3, \
    float f12, float f13, float f14, float f15, float f16, float f17, float f18, float f19
#define CS_PASS a0, a1, a2, a3, t0, t1, t2, t3, f12, f13, f14, f15, f16, f17, f18, f19
#define CS_F8   0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f

uint32_t __real_func_0040E680(CS_ARGS);
uint32_t __real_CPadInfo_SqDispatch0031C860(CS_ARGS);     /* 0x0031C470; func_0031C470 is a link-script alias of it (build/game/syms.ld) and must not be wrapped too */
uint32_t func_00135A20(CS_ARGS);    /* sq_stackinfos(v, level, {funcname, source, line}) */
uint32_t sq_getstring(CS_ARGS);     /* (v, idx, const char **) */
uint32_t func_001F42F0(CS_ARGS);    /* SqPlus push of a bool result (v, value) */

#define CS_MODE      0x0087099Cu    /* game mode id */
#define CS_UPDATES   0x00874524u    /* game update counter (+1 per mode update) */
#define CS_PADCTL    0x00874C40u    /* CPadControl; +0x2C0 -> layer table, [0] = layer 0 state */
#define CS_PADCTL_P  0x00872CC0u    /* its lazy-init pointer (0 until constructed) */
#define CS_START     4u
#define CS_TALK_GAP  90u

static uint32_t rd(uint32_t a) { return *(volatile uint32_t *)(uintptr_t)a; }

/* layer 0 pad state, or 0 before the pad object exists */
static const volatile uint32_t *cs_pad(void)
{
    uint32_t tab;
    if (!rd(CS_PADCTL_P)) return 0;
    tab = rd(CS_PADCTL + 0x2C0);
    return tab ? (const volatile uint32_t *)(uintptr_t)rd(tab) : 0;
}

uint32_t __wrap_func_0040E680(CS_ARGS)
{
    volatile uint8_t *flag;
    uint32_t r = __real_func_0040E680(CS_PASS);
    int no = (int)a1;
    if ((r & 0xFF) || !a0 || no <= 0 || no >= 0x3C) return r;
    flag = (volatile uint8_t *)(uintptr_t)(a0 + 0x20 + (uint32_t)no);
    if (*flag) return r;                       /* the original already had every permission: no Start press */
    *flag = 1;
    r = __real_func_0040E680(CS_PASS);
    *flag = 0;
    if (r & 0xFF) printf("CUTSKIP: movie %d (first viewing)\n", no);
    return r;
}

static int cs_armed;
static uint32_t cs_mode, cs_last;

static void cs_disarm(const char *why)
{
    if (!cs_armed) return;
    cs_armed = 0;
    printf("CUTSKIP: talk off (%s)\n", why);
}

uint32_t __wrap_CPadInfo_SqDispatch0031C860(CS_ARGS)
{
    struct { const char *fn, *src; int32_t line; } si;
    const char *kind = 0, *btn = 0;
    const volatile uint32_t *pad;
    uint32_t now = rd(CS_UPDATES), mode = rd(CS_MODE);
    int lv, talk = 0;

    if (cs_armed && (mode != cs_mode || now - cs_last > CS_TALK_GAP)) cs_disarm("scene over");
    /* the calling script function: level 0 is this native method, level 1 its caller */
    for (lv = 0; lv < 2 && !talk; lv++) {
        memset(&si, 0, sizeof si);
        if ((int32_t)func_00135A20(a0, (uint32_t)lv, (uint32_t)(uintptr_t)&si, 0, 0, 0, 0, 0, CS_F8) < 0) break;
        talk = si.fn && si.src && !strcmp(si.fn, "SetBalloonTalk") && !strcmp(si.src, "talk.nut");
    }
    if (!talk) {
        cs_disarm("other pad reader");
        return __real_CPadInfo_SqDispatch0031C860(CS_PASS);
    }
    if ((int32_t)sq_getstring(a0, 2, (uint32_t)(uintptr_t)&kind, 0, 0, 0, 0, 0, CS_F8) < 0 ||
        (int32_t)sq_getstring(a0, 3, (uint32_t)(uintptr_t)&btn, 0, 0, 0, 0, 0, CS_F8) < 0 ||
        !kind || !btn || strcmp(kind, "PRESS") || strcmp(btn, "OK"))
        return __real_CPadInfo_SqDispatch0031C860(CS_PASS);
    cs_last = now;
    if (!cs_armed && (pad = cs_pad()) != 0 && (pad[2] & CS_START)) {
        cs_armed = 1;
        cs_mode = mode;
        printf("CUTSKIP: talk on (update %u)\n", (unsigned)now);
    }
    if (!cs_armed) return __real_CPadInfo_SqDispatch0031C860(CS_PASS);
    func_001F42F0(a0, 1, 0, 0, 0, 0, 0, 0, CS_F8);
    return 1;
}

