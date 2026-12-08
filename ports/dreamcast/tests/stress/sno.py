"""Ninja .sno (NSIF, PS2) reader for the src/pvr stress test (tests/stress). Read only; layouts from the files
(3657 stg174_o_S01.sno, sonic.sno) and the VU1 agent's notes:
  NSIF {chunks, data off 0x20, data size, NOF0 off, NOF0 size, version}; pointers are relative to file + 0x20.
  NSTL -> {n, p} -> n x {0, name ptr, flags, 0, 0}: texture (.svr) names.
  NSOB -> object {center[3], radius, nMat, pMat, nVtx, pVtx, nPrim, pPrim, nNode, depth, pNode, nMtxPal, nSub, pSub,
          nTex, type, bbox[3]...}; material ptr list {type, ptr}, material word 21 >> 16 = texture list index,
          words 15..18 = GS register values (TEST, ?, ?, ALPHA); vertex list ptr list {type, ptr} -> {flags, qwc, packet ptr,
          nmtx, mtxpal}; node 0x90 bytes {type, i16 mtx, parent, child, sibling, T[3], R[3] (i32 BAMS), S[3],
          inv bind matrix[16], center[3], radius, ...}; subobj {type, nMeshSet, pMeshSet, nTexIdx, pTexIdx},
          mesh set 36 bytes {center[3], radius, node, matrix, material, vtx list, prim list}.
VIF1 packets (prebuilt, the game DMAs them by REF): batches of STCYCL + UNPACK V4-32 (header {nvert, 0, 0, x}, GIF tag
PRE prim / NREG 3 ST RGBAQ XYZF2, then either 3 qw per vertex in the same UNPACK (skinned / rigid: pos+w, normal,
uv+refs) or STCYCL 3/1 + UNPACK V3-32 pos / V4-8 colour / V2-32 uv (prelit stage meshes)) + MSCNT."""
import struct

B = 0x20

class Sno:
    def __init__(self, b):
        if b[:4] != b'NSIF': raise ValueError('not NSIF')
        self.b = b
        self.chunks = {}
        p = 0
        while p + 8 <= len(b):
            tag, n = b[p:p + 4], struct.unpack_from('<I', b, p + 4)[0]
            self.chunks.setdefault(tag, p + 8)
            if tag == b'NEND': break
            p += 8 + n
    def u(self, o): return struct.unpack_from('<I', self.b, o)[0]
    def textures(self):
        if b'NSTL' not in self.chunks: return []
        h = self.u(self.chunks[b'NSTL']) + B
        n, p = struct.unpack_from('<II', self.b, h)
        out = []
        for i in range(n):
            w = struct.unpack_from('<5I', self.b, p + B + 20 * i)
            out.append(self.b[w[1] + B:self.b.index(b'\0', w[1] + B)].decode('ascii', 'replace') if w[1] else '')
        return out
    def obj(self):
        o = self.u(self.chunks[b'NSOB']) + B
        w = struct.unpack_from('<4f15I', self.b, o)
        return dict(center=w[0:3], radius=w[3], nmat=w[4], pmat=w[5], nvtx=w[6], pvtx=w[7], nnode=w[10], pnode=w[12],
                    nsub=w[14], psub=w[15], ntex=w[16])
    def materials(self, O):
        out = []
        for i in range(O['nmat']):
            t, p = struct.unpack_from('<II', self.b, O['pmat'] + B + 8 * i)
            w = struct.unpack_from('<28I', self.b, p + B)
            out.append(dict(type=t, tex=w[21] >> 16, regs=w[15:19], words=w))
        return out
    def vtxlists(self, O):
        out = []
        for i in range(O['nvtx']):
            t, p = struct.unpack_from('<II', self.b, O['pvtx'] + B + 8 * i)
            fl, qwc, pk, nm, mp = struct.unpack_from('<5I', self.b, p + B)
            out.append(dict(type=t, flags=fl, qwc=qwc, off=pk + B, nmtx=nm, mtxpal=mp))
        return out
    def nodes(self, O):
        out = []
        for i in range(O['nnode']):
            o = O['pnode'] + B + 0x90 * i
            ty, mtx, par, chi, sib = struct.unpack_from('<Ihhhh', self.b, o)
            T = struct.unpack_from('<3f', self.b, o + 12); R = struct.unpack_from('<3i', self.b, o + 24)
            S = struct.unpack_from('<3f', self.b, o + 36); inv = struct.unpack_from('<16f', self.b, o + 48)
            out.append(dict(type=ty, mtx=mtx, parent=par, T=T, R=R, S=S, inv=inv))
        return out
    def meshsets(self, O):
        out = []
        for s in range(O['nsub']):
            ty, n, p, nt, pt = struct.unpack_from('<5I', self.b, O['psub'] + B + 20 * s)
            for i in range(n):
                o = p + B + 36 * i
                c = struct.unpack_from('<4f', self.b, o); node, mtx, mat, vl, pl = struct.unpack_from('<5i', self.b, o + 16)
                out.append(dict(sub=ty, center=c[:3], radius=c[3], node=node, mtx=mtx, mat=mat, vtx=vl, prim=pl))
        return out

def batches(b, off, qwc):
    """VIF1 packet -> [(prim, [(x, y, z)], [rgba u32 or None], [(s, t)], kind)] (kind 'prelit' or 'v3qw')"""
    end, p, out = off + 16 * qwc, off, []
    cl, wl, cur = 4, 4, None
    while p + 4 <= end:
        w = struct.unpack_from('<I', b, p)[0]; p += 4
        cmd = (w >> 24) & 0x7F; imm = w & 0xFFFF; num = (w >> 16) & 0xFF
        if cmd == 0: continue                                    # NOP
        if cmd == 0x01: cl, wl = imm & 0xFF, imm >> 8; continue  # STCYCL
        if cmd in (0x14, 0x15, 0x17, 0x10, 0x11, 0x13): continue  # MSCAL / MSCALF / MSCNT / FLUSHE / FLUSH / FLUSHA
        if cmd in (0x02, 0x03, 0x04, 0x05, 0x06, 0x07): continue  # OFFSET / BASE / ITOP / STMOD / MSKPATH3 / MARK
        if cmd == 0x20: p += 4; continue                          # STMASK
        if cmd in (0x30, 0x31): p += 16; continue                 # STROW / STCOL
        if cmd >= 0x60:
            vn, vl = (cmd >> 2) & 3, cmd & 3
            n = num or 256
            bpe = (32, 16, 8, 5)[vl] * (vn + 1) // 8 if vl != 3 else 2
            size = (n * bpe + 3) & ~3
            d = b[p:p + size]; p += size
            addr = imm & 0x3FF
            if vn == 3 and vl == 0 and (addr & 0x1FF) == 0:      # header + GIF tag (+ inline vertices)
                hdr = struct.unpack_from('<4I', d, 0); tag = struct.unpack_from('<QQ', d, 16)
                nv = hdr[0]; prim = (tag[0] >> 47) & 0x7FF
                cur = dict(prim=prim, nv=nv, pos=None, col=None, uv=None, inline=None, tag=tag, hdr=hdr)
                out.append(cur)
                if n > 2: cur['inline'] = d[32:]
            elif cur is not None and vn == 2 and vl == 0:
                cur['pos'] = [struct.unpack_from('<3f', d, 12 * i) for i in range(n)]
            elif cur is not None and vn == 3 and vl == 2:
                cur['col'] = list(struct.unpack_from('<%dI' % n, d, 0))
            elif cur is not None and vn == 1 and vl == 0:
                cur['uv'] = [struct.unpack_from('<2f', d, 8 * i) for i in range(n)]
            elif cur is not None and vn == 1 and vl == 1 and not (imm >> 14) & 1:
                # V2-16 signed: stage UVs in 4.12 fixed point (ITOF12 in the microcode; raw p95 ~4085, tiling up to 3.0)
                cur['uv'] = [(x / 4096.0, y / 4096.0) for x, y in struct.iter_unpack('<2h', d[:4 * n])]
            else:
                if cur is not None: cur.setdefault('other', []).append((cmd, num, addr))
            continue
        raise ValueError('VIF cmd 0x%02x at 0x%x' % (cmd, p - 4))
    return out
