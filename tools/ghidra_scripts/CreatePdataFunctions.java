// Create functions in the retail image from functions.csv (generated from .pdata).
// Usage (headless postScript): CreatePdataFunctions.java <path/to/functions.csv>
// @category Crackdown
import ghidra.app.cmd.disassemble.DisassembleCommand;
import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.Address;
import ghidra.program.model.address.AddressSet;
import ghidra.program.model.listing.Function;
import ghidra.program.model.symbol.SourceType;

import java.io.BufferedReader;
import java.io.FileReader;

public class CreatePdataFunctions extends GhidraScript {
    @Override
    public void run() throws Exception {
        String csv = getScriptArgs().length > 0 ? getScriptArgs()[0] : askString("csv", "functions.csv path");
        int made = 0, failed = 0;
        try (BufferedReader r = new BufferedReader(new FileReader(csv))) {
            r.readLine(); // header
            String line;
            while ((line = r.readLine()) != null) {
                if (monitor.isCancelled()) break;
                String[] c = line.split(",");
                Address start = toAddr(Long.decode(c[0]));
                long size = Long.parseLong(c[1]);
                if (size <= 0) continue;
                AddressSet body = new AddressSet(start, start.add(size - 1));
                new DisassembleCommand(body, body, true).applyTo(currentProgram, monitor);
                Function f = getFunctionAt(start);
                if (f == null) {
                    try {
                        f = currentProgram.getFunctionManager().createFunction(
                            c[5], start, body, SourceType.IMPORTED);
                    } catch (Exception e) {
                        failed++;
                        continue;
                    }
                }
                made++;
            }
        }
        println("pdata functions created: " + made + ", failed: " + failed);
    }
}
