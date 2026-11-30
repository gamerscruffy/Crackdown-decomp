// Mark XEX import thunks as 16-byte functions so the decompiler treats a branch into one as a call.
// In the raw image a thunk is two import-record words (0x01LLOOOO, 0x02LLOOOO: LL = library index,
// OOOO = ordinal; the loader patches them to lis/lwz r11 from the import table) followed by mtctr r11; bctr.
// Named __imp_<LL>_<OOOO> until we have ordinal name tables. Usage: -preScript or -postScript, no args.
// @category Crackdown
import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.Address;
import ghidra.program.model.address.AddressSet;
import ghidra.program.model.listing.Function;
import ghidra.program.model.listing.FunctionManager;
import ghidra.program.model.mem.MemoryBlock;
import ghidra.program.model.symbol.SourceType;
import ghidra.program.model.listing.FlowOverride;
import ghidra.program.model.listing.Instruction;
import ghidra.program.model.symbol.Reference;
import ghidra.app.cmd.function.CreateFunctionCmd;

public class MarkImportThunks extends GhidraScript {
    @Override
    public void run() throws Exception {
        MemoryBlock text = currentProgram.getMemory().getBlock(".text");
        FunctionManager fm = currentProgram.getFunctionManager();
        int made = 0, fixed = 0;
        for (long a = text.getStart().getOffset(); a + 16 <= text.getEnd().getOffset() + 1; a += 4) {
            int w0 = getInt(toAddr(a)), w1 = getInt(toAddr(a + 4));
            if ((w0 >>> 24) != 1 || (w1 >>> 24) != 2 || (w0 & 0xffffff) != (w1 & 0xffffff)) continue;
            if (getInt(toAddr(a + 8)) != 0x7d6903a6 || getInt(toAddr(a + 12)) != 0x4e800420) continue;
            Address s = toAddr(a);
            String name = String.format("__imp_%02X_%04X", (w0 >> 16) & 0xff, w0 & 0xffff);
            clearListing(s, toAddr(a + 15));
            java.util.List<Address> old = new java.util.ArrayList<>();
            java.util.Iterator<Function> it = fm.getFunctionsOverlapping(new AddressSet(s, toAddr(a + 15)));
            while (it.hasNext()) old.add(it.next().getEntryPoint());
            for (Address o : old) fm.removeFunction(o);
            // A thunk of an external function: the decompiler then stops here instead of decoding the raw import words.
            Function ext = currentProgram.getExternalManager().addExtFunction(
                String.format("lib%02X", (w0 >> 16) & 0xff), name, null, SourceType.IMPORTED).getFunction();
            fm.createThunkFunction(name, null, s, new AddressSet(s, toAddr(a + 15)), ext, SourceType.IMPORTED);
            // Callers tail-branch here with a plain b; make that a call+return so the thunk is not inlined as flow.
            for (Reference r : getReferencesTo(s)) {
                Instruction in = getInstructionAt(r.getFromAddress());
                if (in == null || !in.getFlowType().isJump() || in.getFlowType().isConditional()) continue;
                in.setFlowOverride(FlowOverride.CALL_RETURN);
                Function c = fm.getFunctionContaining(in.getAddress());
                if (c != null) CreateFunctionCmd.fixupFunctionBody(currentProgram, c, monitor);
                fixed++;
            }
            made++;
            a += 12;
        }
        println("MarkImportThunks: " + made + " import thunks, " + fixed + " tail branches");
    }
}
