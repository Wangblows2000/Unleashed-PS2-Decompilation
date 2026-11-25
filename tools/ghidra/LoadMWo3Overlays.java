// Load Metrowerks MWo3 overlay files as Ghidra overlay memory blocks and analyse them.
// Usage (headless, on the analysed SLUS_218.46 program, NOT -readOnly):
//   -postScript LoadMWo3Overlays.java <dir with *.BIN>
//
// For each file (header layout: tools/scripts/inspect_exe.py):
//   * block "ovlNN_<NAME>" (NN = overlay id) in an overlay space of the default RAM space, starting at the
//     header load address. The whole file is mapped (0x40-byte header included, as the ELF segment memsz shows),
//     followed by bss_size zero bytes. Addresses therefore equal runtime addresses *within that overlay space*.
//   * the header is typed as dwords + name string and labelled MWo3_header.
//   * text = [load+0x40, load+0x40+text_size); data = following data_size bytes; bss after.
//   * function seeds (all inside text): (a) first non-zero word of text; (b) every `addiu $sp,$sp,-N` whose
//     previous two words are `jr $ra` + delay slot or zero padding; (c) data words that point into text at
//     such a boundary. Then Ghidra auto-analysis runs on the changes.
// Re-running removes and recreates existing ovl* blocks (idempotent).
//@category SonicUnleashedPS2
import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.Address;
import ghidra.program.model.address.AddressSet;
import ghidra.program.model.mem.Memory;
import ghidra.program.model.mem.MemoryBlock;
import ghidra.program.model.symbol.SourceType;

import java.io.ByteArrayInputStream;
import java.io.File;
import java.nio.ByteBuffer;
import java.nio.ByteOrder;
import java.nio.file.Files;
import java.util.Arrays;
import java.util.TreeSet;

public class LoadMWo3Overlays extends GhidraScript {
    private static final int JR_RA = 0x03E00008;

    private static boolean isAddiuSpNeg(int w) {
        return (w >>> 16) == 0x27BD && (w & 0x8000) != 0;
    }

    @Override
    protected void run() throws Exception {
        String[] args = getScriptArgs();
        File dir = new File(args.length > 0 ? args[0] : "orig/PS2ROOT/BIN");
        File[] files = dir.listFiles((d, n) -> n.toUpperCase().endsWith(".BIN"));
        if (files == null || files.length == 0) {
            throw new IllegalArgumentException("no .BIN files in " + dir);
        }
        Arrays.sort(files);
        Memory mem = currentProgram.getMemory();
        for (MemoryBlock b : mem.getBlocks()) {
            if (b.getName().startsWith("ovl")) {
                mem.removeBlock(b, monitor);
            }
        }
        for (File f : files) {
            byte[] raw = Files.readAllBytes(f.toPath());
            ByteBuffer bb = ByteBuffer.wrap(raw).order(ByteOrder.LITTLE_ENDIAN);
            if (raw.length < 0x40 || raw[0] != 'M' || raw[1] != 'W' || raw[2] != 'o' || raw[3] != '3') {
                throw new RuntimeException(f + ": not an MWo3 overlay");
            }
            int id = bb.getInt(4);
            long load = bb.getInt(8) & 0xFFFFFFFFL;
            int text = bb.getInt(12), data = bb.getInt(16), bss = bb.getInt(20);
            if (0x40 + text + data != raw.length) {
                throw new RuntimeException(f + ": header sizes do not add up to the file size");
            }
            String base = f.getName().replaceAll("\\.BIN$", "").replaceAll("[^A-Za-z0-9_]", "_");
            String name = String.format("ovl%02d_%s", id, base);
            byte[] img = Arrays.copyOf(raw, raw.length + bss);
            Address start = toAddr(load);
            MemoryBlock blk = mem.createInitializedBlock(name, start, new ByteArrayInputStream(img), img.length,
                    monitor, true);
            blk.setRead(true);
            blk.setWrite(true);
            blk.setExecute(true);
            blk.setComment(String.format("MWo3 overlay id %d from %s: load 0x%08X text 0x%X data 0x%X bss 0x%X",
                    id, f.getName(), load, text, data, bss));
            Address ob = blk.getStart();                          // address in the overlay space
            for (int off = 4; off < 0x20; off += 4) {
                createDWord(ob.add(off));
            }
            createAsciiString(ob.add(0x20));
            createLabel(ob, name + "_MWo3_header", true, SourceType.IMPORTED);
            Address textStart = ob.add(0x40), textEnd = ob.add(0x40 + text);
            createLabel(textStart, name + "_text_start", false, SourceType.IMPORTED);
            createLabel(textEnd, name + "_data_start", false, SourceType.IMPORTED);

            TreeSet<Integer> seeds = new TreeSet<>();
            int t0 = 0x40, t1 = 0x40 + text;
            int first = t0;
            while (first < t1 && bb.getInt(first) == 0) {
                first += 4;
            }
            if (first < t1) {
                seeds.add(first);
            }
            for (int off = t0 + 8; off < t1; off += 4) {
                int w = bb.getInt(off);
                int p2 = bb.getInt(off - 8), p1 = bb.getInt(off - 4);
                boolean boundary = p2 == JR_RA || (p2 == 0 && p1 == 0);
                if (isAddiuSpNeg(w) && boundary) {
                    seeds.add(off);
                }
            }
            for (int off = t1; off + 4 <= raw.length; off += 4) {   // data words pointing into text
                long v = bb.getInt(off) & 0xFFFFFFFFL;
                long rel = v - load;
                if (rel >= t0 + 8 && rel < t1 && (rel & 3) == 0) {
                    int r = (int) rel;
                    if (bb.getInt(r - 8) == JR_RA || (bb.getInt(r - 8) == 0 && bb.getInt(r - 4) == 0)) {
                        seeds.add(r);
                    }
                }
            }
            int made = 0;
            for (int off : seeds) {
                Address a = ob.add(off);
                disassemble(a);
                if (getFunctionAt(a) == null && createFunction(a, null) != null) {
                    made++;
                }
            }
            println(String.format("%s: %d seeds, %d functions created before analysis", name, seeds.size(), made));
        }
        AddressSet all = new AddressSet();
        for (MemoryBlock b : mem.getBlocks()) {
            if (b.getName().startsWith("ovl")) {
                all.add(b.getStart(), b.getEnd());
            }
        }
        analyzeChanges(currentProgram);
        int total = 0;
        for (MemoryBlock b : mem.getBlocks()) {
            if (b.getName().startsWith("ovl")) {
                int n = 0;
                var it = currentProgram.getFunctionManager().getFunctions(new AddressSet(b.getStart(), b.getEnd()), true);
                while (it.hasNext()) {
                    it.next();
                    n++;
                }
                total += n;
                println(String.format("%s: %d functions after analysis", b.getName(), n));
            }
        }
        println("LoadMWo3Overlays: " + total + " overlay functions");
    }
}
