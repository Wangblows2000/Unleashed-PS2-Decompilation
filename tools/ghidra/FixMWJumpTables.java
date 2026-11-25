// Resolve Metrowerks switch jump tables that Ghidra's analysis did not follow, then repair function bodies.
// Usage (headless, NOT -readOnly): -postScript FixMWJumpTables.java [report.tsv]
//
// Pattern (as emitted by mwccps2 3.0.1, see tools/scripts/mwmatch.py R7 and docs/MATCHING_WORKFLOW.md):
//     sltiu  $at, $rX, N          ; bound check (N cases)
//     ...    beqz $at, default
//     lui    $rT, %hi(table) / addiu $rT, $rT, %lo(table)   (any order, within the 12 instructions before jr)
//     sll / addu / lw $rJ, 0($rA)
//     jr     $rJ                  ; $rJ != $ra
// For each such `jr`, the N table words are read; every word that points into the same memory block becomes a
// COMPUTED_JUMP reference from the `jr`, the targets are disassembled, and the containing function's body is
// recomputed (CreateFunctionCmd.fixupFunctionBody). Functions that start at a former case target and lie inside
// the repaired body are removed (they were fragments). The report lists every table: function, jr address,
// table address, N, targets, action.
//@category SonicUnleashedPS2
import ghidra.app.cmd.function.CreateFunctionCmd;
import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.Address;
import ghidra.program.model.listing.Function;
import ghidra.program.model.listing.Instruction;
import ghidra.program.model.listing.InstructionIterator;
import ghidra.program.model.mem.MemoryBlock;
import ghidra.program.model.symbol.RefType;
import ghidra.program.model.symbol.SourceType;

import java.io.PrintWriter;
import java.util.ArrayList;
import java.util.List;

public class FixMWJumpTables extends GhidraScript {
    private int reg(Instruction ins, int idx) {
        Object[] o = ins.getOpObjects(idx);
        if (o.length == 0 || !(o[0] instanceof ghidra.program.model.lang.Register)) {
            return -1;
        }
        return ((ghidra.program.model.lang.Register) o[0]).getName().hashCode();
    }

    @Override
    protected void run() throws Exception {
        String out = getScriptArgs().length > 0 ? getScriptArgs()[0] : "jumptables.tsv";
        int tables = 0, fixed = 0, removed = 0;
        try (PrintWriter w = new PrintWriter(out, "UTF-8")) {
            w.println("function\tjr\ttable\tcases\ttargets\taction");
            InstructionIterator it = currentProgram.getListing().getInstructions(true);
            List<Instruction> jrs = new ArrayList<>();
            while (it.hasNext() && !monitor.isCancelled()) {
                Instruction ins = it.next();
                if (ins.getMnemonicString().replace("_", "").equals("jr")) {
                    String r = ins.getDefaultOperandRepresentation(0);
                    if (!r.equals("ra")) {
                        jrs.add(ins);
                    }
                }
            }
            for (Instruction jr : jrs) {
                Long hi = null, lo = null, bound = null;
                Instruction p = jr.getPrevious();
                for (int k = 0; k < 12 && p != null; k++, p = p.getPrevious()) {
                    String m = p.getMnemonicString().replace("_", "");
                    Object[] s1 = p.getOpObjects(1);
                    if (m.equals("lui") && hi == null && s1.length > 0 && s1[0] instanceof ghidra.program.model.scalar.Scalar) {
                        hi = ((ghidra.program.model.scalar.Scalar) s1[0]).getUnsignedValue();
                    } else if (m.equals("addiu") && lo == null && p.getOpObjects(2).length > 0
                            && p.getOpObjects(2)[0] instanceof ghidra.program.model.scalar.Scalar
                            && reg(p, 0) == reg(p, 1)) {
                        lo = ((ghidra.program.model.scalar.Scalar) p.getOpObjects(2)[0]).getSignedValue();
                    } else if (m.equals("sltiu") && bound == null) {
                        bound = ((ghidra.program.model.scalar.Scalar) p.getOpObjects(2)[0]).getUnsignedValue();
                    }
                }
                if (hi == null || lo == null || bound == null || bound <= 0 || bound > 512) {
                    continue;
                }
                Address table = toAddr((hi << 16) + lo);
                MemoryBlock jb = currentProgram.getMemory().getBlock(jr.getAddress());
                Address tbl = jr.getAddress().getAddressSpace().getAddress(table.getOffset());
                if (!currentProgram.getMemory().contains(tbl)) {
                    tbl = table;
                }
                if (!currentProgram.getMemory().contains(tbl)) {
                    continue;
                }
                List<Address> targets = new ArrayList<>();
                boolean ok = true;
                for (int i = 0; i < bound; i++) {
                    long v = currentProgram.getMemory().getInt(tbl.add(4L * i)) & 0xFFFFFFFFL;
                    Address t = jr.getAddress().getAddressSpace().getAddress(v);
                    if (jb == null || !jb.contains(t)) {
                        ok = false;
                        break;
                    }
                    targets.add(t);
                }
                if (!ok) {
                    continue;
                }
                tables++;
                Function f = getFunctionContaining(jr.getAddress());
                StringBuilder ts = new StringBuilder();
                for (Address t : targets) {
                    if (getReferencesFrom(jr.getAddress()).length == 0 || true) {
                        jr.addOperandReference(0, t, RefType.COMPUTED_JUMP, SourceType.ANALYSIS);
                    }
                    if (getInstructionAt(t) == null) {
                        disassemble(t);
                    }
                    ts.append(t).append(',');
                }
                String action = "none";
                if (f != null) {
                    // remove fragment functions that start at case targets
                    for (Address t : targets) {
                        Function g = getFunctionAt(t);
                        if (g != null && !g.equals(f)) {
                            removeFunction(g);
                            removed++;
                        }
                    }
                    CreateFunctionCmd.fixupFunctionBody(currentProgram, f, monitor);
                    action = "body fixed: " + f.getBody().getNumAddresses() + " bytes";
                    fixed++;
                }
                w.printf("%s\t%s\t%s\t%d\t%s\t%s%n", f == null ? "-" : f.getEntryPoint(), jr.getAddress(), tbl,
                        bound, ts, action);
            }
        }
        println(String.format("FixMWJumpTables: %d tables, %d functions fixed, %d fragment functions removed",
                tables, fixed, removed));
    }
}
