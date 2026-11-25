// Export every function Ghidra knows about to a TSV inventory.
// Usage (headless): -postScript ExportFunctions.java <out.tsv>
// Columns: entry, size_bytes, body_min, body_max, ranges, name, name_source, is_thunk,
//          callers, callees, block
// size_bytes counts every address in the function body (sum of all ranges).
//@category SonicUnleashedPS2
import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.AddressRange;
import ghidra.program.model.listing.Function;
import ghidra.program.model.listing.FunctionIterator;
import ghidra.program.model.mem.MemoryBlock;

import java.io.PrintWriter;

public class ExportFunctions extends GhidraScript {
    @Override
    protected void run() throws Exception {
        String[] args = getScriptArgs();
        String out = args.length > 0 ? args[0] : "functions.tsv";
        int n = 0;
        try (PrintWriter w = new PrintWriter(out, "UTF-8")) {
            w.println("entry\tsize_bytes\tbody_min\tbody_max\tranges\tname\tname_source\tis_thunk\tcallers\tcallees\tblock");
            FunctionIterator it = currentProgram.getFunctionManager().getFunctions(true);
            while (it.hasNext() && !monitor.isCancelled()) {
                Function f = it.next();
                long size = 0;
                int ranges = 0;
                for (AddressRange r : f.getBody()) {
                    size += r.getLength();
                    ranges++;
                }
                MemoryBlock b = currentProgram.getMemory().getBlock(f.getEntryPoint());
                w.printf("%s\t%d\t%s\t%s\t%d\t%s\t%s\t%b\t%d\t%d\t%s%n",
                        f.getEntryPoint(), size, f.getBody().getMinAddress(), f.getBody().getMaxAddress(), ranges,
                        f.getName(), f.getSymbol().getSource(), f.isThunk(),
                        f.getCallingFunctions(monitor).size(), f.getCalledFunctions(monitor).size(),
                        b == null ? "" : b.getName());
                n++;
            }
        }
        println("ExportFunctions: wrote " + n + " functions to " + out);
    }
}
