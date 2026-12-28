/* TEST ONLY (note_eq.c): the strips' constants as they were taken from the registers of an init that has run (dc_strip.c before the inits were noted) */
uint32_t gs_pvr_frame_no(void) { return 1; }                      /* (one picture: rows_more may take the lights of the call before, LS) */
__typeof__(S) S1; __typeof__(SL) SL1; dc_rows_t R1;
NI int ref_lights(const dc_vu1_t *v) {
    const float *const L = v->mem[1016].f, *const C = v->vf[9], cap = v->vf[18][1], capa = v->vf[18][2];
    uint32_t bad = (uint32_t)!(cap >= 128.0f) | (fu(L[15]) ^ 0x3F800000u);   /* (a byte over 127 is 255 on the PVR) */
    for (int j = 0; j < 4; j++) {
        if (j < 3) bad |= (fu(L[4 * j + 3]) | fu(C[4 * j + 3])) << 1;
        for (int i = 0; i < 4; i++) {
            SL.L[4 * j + i] = L[4 * j + i];
            SL.C[4 * j + i] = C[4 * j + i] * (j < 3 ? 0x1p23f : 0x1p24f);   /* (dc_skin_n doubles the lights) */
            bad |= fu(C[4 * j + i]) > 0x80000000u;                /* (negative: FTRC would not end at 0) */
        }
    }
    float a = C[15];
    if (!(capa > a)) a = capa;
    SL.a = a > 0.0f ? (uint32_t)(int32_t)a : 0;
    return !bad && SL.a < 256;
}
NI int ref_rows(const dc_vu1_t *v, const uint32_t key) {
    const uint32_t fam = key & 0xFF, lit = fam & DC_STRIP_LIT, env = fam & DC_STRIP_ENV;
    const float us = lit && (key >> 8 & DC_NM1_UV11) ? 1.0f / 2048.0f : 1.0f / 4096.0f;
    const dc_vq_t *const m = v->mem;
    const uint32_t pc = v->tpc;
    const float *const f1 = v->vf[1];
    S.r->gen = dc_vu1_kgen; S.r->gz = m[506].u[2]; S.r->gw = m[506].u[3]; S.r->fam = 0; S.tgen = ~0u; S.grid = NULL; S.r->cull = PVR_CULLING_SMALL;
    const int sknc = (fam & 7) >= DC_STRIP_SKIN2 && (fam & DC_STRIP_SKNC);
    if ((fam & 7) == DC_STRIP_NC || sknc) {
        for (int i = 0; i < 4; i++) for (int j = 0; j < 4; j++) S.r->R[i][j] = f1[4 * j + i];
        S.r->uv[0] = S.r->uv[2] = us; S.r->uv[1] = S.r->uv[3] = 0.0f;
        S.r->fa = (128.0f - v->vf[15][3]) * 16777216.0f - 4096.0f; S.r->fb = v->vf[24][3] * -16777216.0f;
        S.r->lo = 1.0e-6f; S.r->hi = 3.0e38f;
        if (sknc && (fam & 7) < DC_STRIP_SKINC2 && !ref_lights(v)) return 0;
    } else {
        const int skin = (fam & 7) != DC_STRIP_CLIP, mem = skin | (env != 0);   /* (the skinned and environment programs read them from memory) */
        const uint32_t first = skin ? 33 : lit ? 34 : 24;
        const float *const f24 = mem ? m[218].f : v->vf[24], *const f25 = mem ? m[219].f : v->vf[25];
        const float *const f26 = mem ? m[730].f : v->vf[26], *const f27 = mem ? m[731].f : v->vf[27];
        const uint32_t *const g = m[506].u;
        /* the guard band and back-face sign of the next batch (VF16) and of the later ones the same, the relaxed clip on */
        const uint32_t *const f16 = pc == first ? (const u32a *)v->vf[16] : g;
        if (g[2] << 1) {                /* the program drops a strip's first triangle when its cross product times -VF16.z is positive */
            if (g[2] != f16[2]) { ST(dc_strip_stats.r_cull++); return 0; }
            S.r->cull = g[2] >> 31 ? PVR_CULLING_CW : PVR_CULLING_CCW;
        } else if (f16[2] << 1) { ST(dc_strip_stats.r_cull++); return 0; }
        if ((f16[3] ^ g[3]) | (fu(f26[3]) ^ 0x3F800000u) | (uint32_t)(!skin & ((m[220].u[0] & m[221].u[0] & 0xFFFF) == 0))) return 0;
        for (int j = 0; j < 4; j++) {
            const float w = f1[4 * j + 3];
            S.r->R[0][j] = f1[4 * j] * f26[0] + f27[0] * w; S.r->R[1][j] = f1[4 * j + 1] * f26[1] + f27[1] * w;
            S.r->R[2][j] = f1[4 * j + 2] * f26[2] + f27[2] * w; S.r->R[3][j] = w;
        }
        S.r->uv[0] = f25[0] * us; S.r->uv[1] = f24[0]; S.r->uv[2] = f25[1] * us; S.r->uv[3] = f24[1];
        S.r->fa = (128.0f - f24[3]) * 16777216.0f - 4096.0f; S.r->fb = f25[3] * -16777216.0f;
        S.r->lo = m[506].f[3]; S.r->hi = v->vf[17][3];
        if (!((S.r->lo > 1.0e-6f) & (S.r->hi > S.r->lo))) return 0;
        if (skin && (fam & 7) < DC_STRIP_SKINC2 && !ref_lights(v)) return 0;   /* (vertex colours: no light) */
    }
    if (lit) {
        if (!ref_lights(v)) return 0;
        const float ns = fam & DC_STRIP_ITOF ? 1.0f / 4096.0f : 1.0f / 32767.0f;
        for (int i = 0; i < 16; i++) SL.N[i] = i < 12 ? SL.L[i] * ns : SL.L[i];
        if (env) {                      /* s = E0 (n, 1), t = E1 (n, 1); q = 1 for every normal or it is no plain uv */
            /* read by each batch; the no-clip programs load it at their first batch only (VF28-31) */
            const int ef = (fam & 7) == DC_STRIP_NC && pc != 47;
            const u32a *const E = ef ? (const u32a *)v->vf[28] : m[1008].u; const f32a *const e = (const f32a *)E;
            if (((E[2] | E[6] | E[10]) << 1) | (E[14] ^ 0x3F800000u)) { ST(dc_strip_stats.r_env++); return 0; }
            for (int j = 0; j < 4; j++) { const float x = j < 3 ? ns : 1.0f; S.E[0][j] = e[4 * j] * x; S.E[1][j] = e[4 * j + 1] * x; }
        }
    }
    S.r->orth = !((fu(S.r->R[3][0]) | fu(S.r->R[3][1]) | fu(S.r->R[3][2])) << 1);        /* w constant: the depth is in Z, not in 1 / w (gs_pvr.c VU_ORTHO) */
    if (S.r->orth) {
        if ((S.r->R[3][3] != 1.0f) | !(S.r->hi > 1.0f) | !(S.r->lo < 1.0f) | ((fam & 7) >= DC_STRIP_SKIN2)) return 0;
        S.r->lo = 0.5f; S.r->hi = 2.0f;       /* (the program's limits are a hair off the 1) */
    }
    S.r->fam = key;
    return 1;
}
