"""Faces of a solid stage mesh that may cover what lies behind them (src/platform/dc_occl.h; docs/VU1.md "Occlusion").

faces(strips): patches of joined triangles that look much the same way and lie between two near planes, largest first; flat ones and thick ones, which may share
triangles: the thick ones cover more of the picture, the flat ones more closely.  record() is the form in the model file,
struct oc_face_t.
solid(name): no texture of that name on the disc has a texel that is not opaque (the alpha test drops alpha 0)."""
import heapq, os, struct, sys
import numpy as np

THICK = 0.05, 4.0 # units a corner may lie off the plane of the patch's first triangle
SAME = 0.5        # cosine: a triangle's normal against the first one's
CORNERS, LOOPS = 32, 4   # OC_CORNERS, OC_LOOPS
AMIN = 60.0       # square units
KEEP = 24         # faces of one model
SEEDS = 48        # largest triangles of a mesh that are looked at

def faces(strips, amin=AMIN, seeds=SEEDS, thick=THICK):
    """strips: [positions (n, 3)] -> [(area across the normal, [outline (k, 3), ..], normal, lo, hi)], the patch on the left of its outlines seen from the front"""
    P, T = [], []
    for s in strips:
        b = len(P); P += [tuple(p) for p in s]
        T += [(b + j, b + j + 1, b + j + 2) if not j & 1 else (b + j + 1, b + j, b + j + 2) for j in range(len(s) - 2)]
    if not T: return []
    V, vi = np.unique(np.asarray(P, np.float64), axis=0, return_inverse=True)
    T = vi.reshape(-1)[np.array(T)]; X = V[T]
    n = np.cross(X[:, 1] - X[:, 0], X[:, 2] - X[:, 0]); l = np.linalg.norm(n, axis=1); k = l > 1e-4
    T, n, l = T[k], n[k], l[k]
    if not len(T) or l.sum() / 2 < amin: return []
    X = V[T]; big = n / 2; n = n / l[:, None]; tl = T.tolist(); edge = {}; out = []; seen = set()
    for i, t in enumerate(tl):
        for a in range(3): edge.setdefault((t[a], t[(a + 1) % 3]), []).append(i)
    for h in thick:
        used = [False] * len(tl)
        for s in np.argsort(-l, kind='stable')[:seeds].tolist():
            if used[s]: continue
            far = np.abs((X - X[s, 0]) @ n[s]).max(1); far[n @ n[s] <= SAME] = 1e9; ok = (far <= h).tolist(); away = ((X.mean(1) - X[s].mean(0)) ** 2).sum(1).tolist()
            R, rim, heap, got = [], set(), [(0.0, s)], {s}          # grown from the first triangle outwards; rim: every directed edge of the patch, one triangle each
            while heap:
                t = heapq.heappop(heap)[1]; e = [(tl[t][a], tl[t][(a + 1) % 3]) for a in range(3)]
                if any(x in rim for x in e): continue
                rim.update(e); R.append(t)
                for x in e:
                    for u in edge.get(x[::-1], ()):
                        if u not in got and ok[u] and not used[u]: got.add(u); heapq.heappush(heap, (away[u], u))
            while True:                                               # as much of it as the record holds
                rim = {(tl[t][a], tl[t][(a + 1) % 3]) for t in R for a in range(3)}; O = outlines({e for e in rim if e[::-1] not in rim}, V, n[s])
                if len(O) <= LOOPS and sum(map(len, O)) <= CORNERS: break
                R = R[:max(1, len(R) * 7 // 8)]
            for t in R: used[t] = True
            if frozenset(R) in seen: continue
            seen.add(frozenset(R))
            N = big[R].sum(0); ar = float(np.linalg.norm(N))
            if ar >= amin: N /= ar; d = V[T[R]] @ N; out.append((ar, O, N, float(d.min()), float(d.max())))
    out.sort(key=lambda f: -f[0])
    return out

def outlines(rim, V, N):
    """directed edges -> closed outlines (k, 3); where several meet in a corner the leftmost goes on"""
    nx, out = {}, []
    for a, b in sorted(rim): nx.setdefault(a, []).append(b)
    def turn(a, b, c): e, f = V[b] - V[a], V[c] - V[b]; return np.arctan2(np.cross(e, f) @ N, e @ f)
    while nx:
        a = min(nx); c = [a]; b = nx[a].pop()
        if not nx[a]: del nx[a]
        while b != a:
            g = nx[b]; b2 = g.pop(0 if len(g) == 1 else max(range(len(g)), key=lambda j: turn(c[-1], b, g[j]))); c.append(b)
            if not g: del nx[b]
            b = b2
        c = [V[x].tolist() for x in c]; i = 0; far = (0.002 / len(c)) ** 2
        while i < len(c) and len(c) > 2:                              # corners on a straight line, none off it by over 1/500 unit
            p, q, r = c[i - 1], c[i], c[(i + 1) % len(c)]; d = [r[j] - p[j] for j in range(3)]; e = [q[j] - p[j] for j in range(3)]
            m = d[0] * d[0] + d[1] * d[1] + d[2] * d[2]; t = e[0] * d[0] + e[1] * d[1] + e[2] * d[2]
            if 0 < t < m and (e[0] * e[0] + e[1] * e[1] + e[2] * e[2]) - t * t / m < far: del c[i]
            else: i += 1
        if len(c) > 2: out.append(np.array(c))
    return out

def frame(O, N, lo, hi):
    """the rectangle about the outlines, long side along the widest spread: middle, long axis, half sides along it and across"""
    p = np.concatenate(O); m = p.mean(0); q = p - m; q = q - np.outer(q @ N, N); a = np.linalg.svd(q, full_matrices=False)[2][0]; a = a - N * (a @ N); a /= np.linalg.norm(a); b = np.cross(N, a)
    u, v = q @ a, q @ b; c = m + a * (u.max() + u.min()) / 2 + b * (v.max() + v.min()) / 2
    return c + N * ((lo + hi) / 2 - c @ N), a, float(u.max() - u.min()) / 2, float(v.max() - v.min()) / 2

def record(f, centre, two):
    """struct oc_face_t, or None: too far from the centre of the object's sphere for 16 bits"""
    ar, O, N, lo, hi = f; c = np.asarray(centre, np.float64)
    q = np.round((np.concatenate(O) - c) * 32).astype(np.int64); lo, hi = np.floor((lo - N @ c) * 32) - 1, np.ceil((hi - N @ c) * 32) + 1
    if max(np.abs(q).max(), -lo, hi) > 32767: return None
    m, a, ha, hb = frame(O, N, f[3], f[4]); m = np.round((m - c) * 32).astype(int)
    if np.abs(m).max() > 32767: return None
    r = struct.pack('<HBB5h4B3h3bx2H', min(65535, int(ar / 8)), len(q), 1 if two else 0, *[int(round(x * 32767)) for x in N], int(lo), int(hi), *([len(c) for c in O] + [0] * (LOOPS - len(O))),
                    *m.tolist(), *[int(round(x * 127)) for x in a], *[min(65535, int(x * 32)) for x in (ha, hb)])
    return r + struct.pack('<%dh' % (3 * len(q)), *q.reshape(-1).tolist())

_names, _solid = None, {}
def solid(name):
    global _names
    here = os.path.dirname(os.path.abspath(__file__)); tools = os.path.dirname(here); assets = os.path.dirname(tools)
    for p in (tools, os.path.join(tools, 'pvrtex')):
        if p not in sys.path: sys.path.append(p)
    import svr, pvrtex
    if _names is None:
        root = os.environ.get('PVRTEX_ASSETS', assets)
        _names = {}
        for path, sha in pvrtex.svr_index(root, os.environ.get('PVRTEX_OUT', os.path.join(root, 'converted', 'pvrtex'))).items():
            _names.setdefault(os.path.basename(path).lower(), {})[sha] = os.path.join(root, path)
    k = name.lower()
    if k not in _solid:
        try: _solid[k] = k in _names and all(np.asarray(svr.decode(p))[..., 3].min() >= 250 for p in _names[k].values())
        except Exception: _solid[k] = False
    return _solid[k]
