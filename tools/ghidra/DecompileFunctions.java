// Decompile selected functions and write one file per function, plus a disassembly listing.
// Usage (headless): -postScript DecompileFunctions.java <out_dir> <addr> [<addr> ...]
// Output: <out_dir>/func_<ADDR>.c (Ghidra decompiler C) and <out_dir>/func_<ADDR>.s (listing).
// Fails loudly if an address is not a function entry or the decompiler does not complete.
//@category SonicUnleashedPS2
import ghidra.app.decompiler.DecompInterface;
import ghidra.app.decompiler.DecompileOptions;
import ghidra.app.decompiler.DecompileResults;
import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.Address;
import ghidra.program.model.listing.Function;
import ghidra.program.model.listing.Instruction;
import ghidra.program.model.listing.InstructionIterator;

import java.io.File;
import java.io.PrintWriter;

public class DecompileFunctions extends GhidraScript {
    @Override
    protected void run() throws Exception {
        String[] args = getScriptArgs();
        if (args.length < 2) {
            throw new IllegalArgumentException("usage: DecompileFunctions.java <out_dir> <addr>...");
        }
        File outDir = new File(args[0]);
        outDir.mkdirs();
        DecompInterface di = new DecompInterface();
        di.setOptions(new DecompileOptions());
        if (!di.openProgram(currentProgram)) {
            throw new RuntimeException("decompiler failed to open program: " + di.getLastMessage());
        }
        String lang = currentProgram.getLanguageID() + " / " + currentProgram.getCompilerSpec().getCompilerSpecID();
        for (int i = 1; i < args.length; i++) {
            Address a = toAddr(args[i]);
            Function f = getFunctionAt(a);
            if (f == null) {
                throw new RuntimeException("no function at " + args[i]);
            }
            DecompileResults r = di.decompileFunction(f, 120, monitor);
            if (!r.decompileCompleted() || r.getDecompiledFunction() == null) {
                throw new RuntimeException("decompile failed at " + a + ": " + r.getErrorMessage());
            }
            String tag = "func_" + a.toString().toUpperCase();
            long size = f.getBody().getNumAddresses();
            String header = String.format(
                    "/* Ghidra decompiler output (NOT reconstructed or matching source).%n" +
                    " * program : %s%n * language: %s%n * entry   : 0x%s%n * size    : %d bytes (0x%x)%n" +
                    " * body    : %s - %s%n * name    : %s (%s)%n */%n",
                    currentProgram.getName(), lang, a, size, size, f.getBody().getMinAddress(),
                    f.getBody().getMaxAddress(), f.getName(), f.getSymbol().getSource());
            try (PrintWriter w = new PrintWriter(new File(outDir, tag + ".c"), "UTF-8")) {
                w.print(header);
                w.print(r.getDecompiledFunction().getC());
            }
            try (PrintWriter w = new PrintWriter(new File(outDir, tag + ".s"), "UTF-8")) {
                w.printf("# %s  %s  (%d bytes)%n", f.getName(), lang, size);
                InstructionIterator ii = currentProgram.getListing().getInstructions(f.getBody(), true);
                while (ii.hasNext()) {
                    Instruction ins = ii.next();
                    StringBuilder hex = new StringBuilder();
                    for (byte b : ins.getBytes()) {
                        hex.append(String.format("%02x", b));
                    }
                    w.printf("%s:  %s  %s%n", ins.getAddress(), hex, ins);
                }
            }
            println("DecompileFunctions: " + tag + " ok (" + size + " bytes)");
        }
        di.dispose();
    }
}
