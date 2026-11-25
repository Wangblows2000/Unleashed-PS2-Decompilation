// Export, for every function, the string literals its instructions reference (directly or via one pointer).
// Usage (headless, -readOnly is fine): -postScript ExportStringRefs.java <out.tsv>
// Columns: function_entry, block, ref_from, string_address, string (tabs/newlines escaped, max 200 chars)
// Strings are taken from defined string data; if the target is undefined, a printable NUL-terminated run of
// >= 4 bytes is accepted. This is evidence for classification and naming, not proof.
//@category SonicUnleashedPS2
import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.Address;
import ghidra.program.model.listing.Data;
import ghidra.program.model.listing.Function;
import ghidra.program.model.listing.FunctionIterator;
import ghidra.program.model.listing.Instruction;
import ghidra.program.model.listing.InstructionIterator;
import ghidra.program.model.mem.Memory;
import ghidra.program.model.mem.MemoryAccessException;
import ghidra.program.model.symbol.Reference;

import java.io.PrintWriter;

public class ExportStringRefs extends GhidraScript {
    private String readString(Address a) {
        Data d = getDataAt(a);
        if (d != null && d.hasStringValue()) {
            Object v = d.getValue();
            return v == null ? null : v.toString();
        }
        Memory mem = currentProgram.getMemory();
        StringBuilder sb = new StringBuilder();
        try {
            for (int i = 0; i < 256; i++) {
                byte b = mem.getByte(a.add(i));
                if (b == 0) {
                    break;
                }
                if (b < 0x20 || b > 0x7E) {
                    if (b != '\n' && b != '\t') {
                        return null;
                    }
                }
                sb.append((char) b);
            }
        } catch (MemoryAccessException | ghidra.program.model.address.AddressOutOfBoundsException e) {
            return null;
        }
        return sb.length() >= 4 ? sb.toString() : null;
    }

    @Override
    protected void run() throws Exception {
        String out = getScriptArgs().length > 0 ? getScriptArgs()[0] : "string_refs.tsv";
        int n = 0;
        try (PrintWriter w = new PrintWriter(out, "UTF-8")) {
            w.println("function_entry\tblock\tref_from\tstring_address\tstring");
            FunctionIterator it = currentProgram.getFunctionManager().getFunctions(true);
            while (it.hasNext() && !monitor.isCancelled()) {
                Function f = it.next();
                InstructionIterator ii = currentProgram.getListing().getInstructions(f.getBody(), true);
                while (ii.hasNext()) {
                    Instruction ins = ii.next();
                    for (Reference r : ins.getReferencesFrom()) {
                        if (!r.getToAddress().isMemoryAddress()) {
                            continue;
                        }
                        String s = readString(r.getToAddress());
                        if (s == null) {
                            continue;
                        }
                        s = s.replace("\t", "\\t").replace("\n", "\\n").replace("\r", "\\r");
                        if (s.length() > 200) {
                            s = s.substring(0, 200);
                        }
                        w.printf("%s\t%s\t%s\t%s\t%s%n", f.getEntryPoint(),
                                currentProgram.getMemory().getBlock(f.getEntryPoint()).getName(), ins.getAddress(),
                                r.getToAddress(), s);
                        n++;
                    }
                }
            }
        }
        println("ExportStringRefs: " + n + " references written to " + out);
    }
}
