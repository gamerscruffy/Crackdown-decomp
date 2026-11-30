// Set up the retail image for analysis: PE-section memory blocks, every .pdata function (functions.csv),
// MSVC Xenon save/restore helpers split into one function per entry point, and .pdata-gap candidates.
// Run as a headless -preScript so auto-analysis runs afterwards on correct bodies.
// Usage: CreatePdataFunctions.java <functions.csv> [<failures-out.txt>]
// @category Crackdown
import ghidra.app.cmd.disassemble.DisassembleCommand;
import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.Address;
import ghidra.program.model.address.AddressSet;
import ghidra.program.model.listing.Function;
import ghidra.program.model.listing.FunctionManager;
import ghidra.program.model.mem.Memory;
import ghidra.program.model.mem.MemoryBlock;
import ghidra.program.model.symbol.SourceType;

import java.io.BufferedReader;
import java.io.FileReader;
import java.io.PrintWriter;
import java.util.*;

public class CreatePdataFunctions extends GhidraScript {
    static final long BASE = 0x82000000L;

    // MSVC Xenon register save/restore helpers: one .pdata function, many entry points (one per first register).
    // {pdata start, entry stride, entry count, first reg, name prefix}; a pdata function may hold several runs.
    static final Object[][] HELPERS = {
        {0x82abdee0L, 4, 18, 14, "__savegprlr_"}, {0x82abdf30L, 4, 18, 14, "__restgprlr_"},
        {0x82abe510L, 4, 18, 14, "__savefpr_"},   {0x82abe55cL, 4, 18, 14, "__restfpr_"},
        {0x82ac2be0L, 8, 18, 14, "__savevmx_"},   {0x82ac2c74L, 8, 64, 64, "__savevmx_"},
        {0x82ac2e78L, 8, 18, 14, "__restvmx_"},   {0x82ac2f0cL, 8, 64, 64, "__restvmx_"},
    };

    PrintWriter fails;
    int failed = 0;

    @Override
    public void run() throws Exception {
        String[] args = getScriptArgs();
        String csv = args.length > 0 ? args[0] : askString("csv", "functions.csv path");
        fails = new PrintWriter(args.length > 1 ? args[1] : csv + ".failures.txt");

        splitSections();

        // pdata rows (start -> end)
        TreeMap<Long, Long> pdata = new TreeMap<>();
        Map<Long, String> names = new HashMap<>();
        try (BufferedReader r = new BufferedReader(new FileReader(csv))) {
            r.readLine();
            String line;
            while ((line = r.readLine()) != null) {
                String[] c = line.split(",");
                long a = Long.decode(c[0]), s = Long.parseLong(c[1]);
                if (s > 0) { pdata.put(a, a + s); names.put(a, c[5]); }
            }
        }

        // 1) all entries: helper entries replace their containing pdata function
        TreeMap<Long, Long> bodies = new TreeMap<>();
        Map<Long, String> bodyNames = new HashMap<>();
        Set<Long> helperPdata = new HashSet<>();
        TreeMap<Long, String> helperEntries = new TreeMap<>();
        for (Object[] h : HELPERS) {
            long start = (Long) h[0];
            int stride = (Integer) h[1], n = (Integer) h[2], reg = (Integer) h[3];
            for (int i = 0; i < n; i++) helperEntries.put(start + (long) i * stride, h[4] + "" + (reg + i));
            Map.Entry<Long, Long> owner = pdata.floorEntry(start);
            helperPdata.add(owner.getKey());
        }
        for (long p : helperPdata) {
            long end = pdata.get(p);
            for (Map.Entry<Long, String> e : helperEntries.subMap(p, end).entrySet()) {
                Long next = helperEntries.higherKey(e.getKey());
                // last entry of a run keeps the tail (stw/mtlr/blr) up to the next run or the pdata end
                long stop = (next != null && next < end) ? next : end;
                bodies.put(e.getKey(), stop);
                bodyNames.put(e.getKey(), e.getValue());
            }
        }
        for (Map.Entry<Long, Long> e : pdata.entrySet())
            if (!helperPdata.contains(e.getKey())) { bodies.put(e.getKey(), e.getValue()); bodyNames.put(e.getKey(), names.get(e.getKey())); }

        // 2) disassemble every body (restricted to the body), then create the function with that exact body
        FunctionManager fm = currentProgram.getFunctionManager();
        int made = 0;
        for (Map.Entry<Long, Long> e : bodies.entrySet()) {
            if (monitor.isCancelled()) break;
            Address s = toAddr(e.getKey());
            AddressSet body = new AddressSet(s, toAddr(e.getValue() - 1));
            new DisassembleCommand(s, body, false).applyTo(currentProgram, monitor);
            try {
                Function f = fm.getFunctionAt(s);
                if (f == null) fm.createFunction(bodyNames.get(e.getKey()), s, body, SourceType.IMPORTED);
                else { f.setBody(body); f.setName(bodyNames.get(e.getKey()), SourceType.IMPORTED); }
                made++;
            } catch (Exception ex) {
                fail(e.getKey(), "create: " + ex.getMessage());
            }
        }
        println("pdata/helper functions created: " + made + ", failed: " + failed);

        // 3) candidates in .pdata gaps of .text that start with mflr r12 (standard Xenon prologue)
        MemoryBlock text = currentProgram.getMemory().getBlock(".text");
        int cand = 0;
        long prevEnd = text.getStart().getOffset();
        List<long[]> gaps = new ArrayList<>();
        for (Map.Entry<Long, Long> e : pdata.entrySet()) {
            if (e.getKey() > prevEnd) gaps.add(new long[]{prevEnd, e.getKey()});
            prevEnd = Math.max(prevEnd, e.getValue());
        }
        // Functions without .pdata are leaf routines (no mflr prologue). Each run of non-zero words that follows
        // zero padding (or the gap start) is taken as one function start; analysis finds the rest via calls.
        for (long[] g : gaps) {
            boolean afterPad = true;
            for (long a = g[0]; a < g[1]; a += 4) {
                int word = getInt(toAddr(a));
                if (word == 0) { afterPad = true; continue; }
                if (!afterPad) continue;
                afterPad = false;
                Address s = toAddr(a);
                if (fm.getFunctionContaining(s) != null || getDataAt(s) != null) continue;
                AddressSet gap = new AddressSet(s, toAddr(g[1] - 1));
                new DisassembleCommand(s, gap, true).applyTo(currentProgram, monitor);
                try {
                    if (createFunction(s, String.format("gap_%08X", a)) != null) cand++;
                    else fail(a, "gap candidate: createFunction returned null");
                } catch (Exception ex) {
                    fail(a, "gap candidate: " + ex.getMessage());
                }
            }
        }
        println("gap candidates created: " + cand + " (of " + gaps.size() + " gaps), total failures: " + failed);
        fails.close();
    }

    void fail(long a, String why) {
        failed++;
        fails.println(String.format("0x%08X\t%s", a, why));
    }

    // Split the single raw block at PE section boundaries and set permissions from section characteristics.
    void splitSections() throws Exception {
        Memory mem = currentProgram.getMemory();
        if (mem.getBlock(".text") != null) return;
        long nt = BASE + Integer.reverseBytes(getInt(toAddr(BASE + 0x3c)));
        int ns = Short.reverseBytes(getShort(toAddr(nt + 6))) & 0xffff;
        int opt = Short.reverseBytes(getShort(toAddr(nt + 20))) & 0xffff;
        List<Object[]> secs = new ArrayList<>();
        for (int i = 0; i < ns; i++) {
            long o = nt + 24 + opt + 40L * i;
            byte[] nb = getBytes(toAddr(o), 8);
            String name = new String(nb, "latin1").replace("\0", "");
            long va = BASE + (Integer.reverseBytes(getInt(toAddr(o + 12))) & 0xffffffffL);
            int ch = Integer.reverseBytes(getInt(toAddr(o + 36)));
            secs.add(new Object[]{va, name, ch});
        }
        secs.sort(Comparator.comparingLong(x -> (Long) x[0]));
        MemoryBlock hdr = mem.getBlock(toAddr(BASE));
        hdr.setName("HEADER");
        hdr.setPermissions(true, false, false);
        for (Object[] s : secs) {
            Address a = toAddr((Long) s[0]);
            MemoryBlock b = mem.getBlock(a);
            if (b == null) continue;
            if (!b.getStart().equals(a)) { mem.split(b, a); b = mem.getBlock(a); }
            int ch = (Integer) s[2];
            b.setName((String) s[1]);
            b.setPermissions((ch & 0x40000000) != 0, (ch & 0x80000000) != 0, (ch & 0x20000000) != 0);
        }
        println("memory blocks: " + mem.getBlocks().length);
    }
}
