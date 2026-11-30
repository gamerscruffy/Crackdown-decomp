// Export Ghidra's decompiled C for every function to <outdir>/<top 4 hex digits>/<ADDR>.c (one file each).
// Resumable: functions whose file already exists are skipped. Runs N decompilers in parallel.
// Usage (headless -postScript): ExportDecomp.java <outdir> [threads] [timeoutSecs] [redo-list.txt]
// redo-list: one hex address per line; those functions are re-exported even if their file exists.
// @category Crackdown
import ghidra.app.decompiler.DecompInterface;
import ghidra.app.decompiler.DecompileOptions;
import ghidra.app.decompiler.DecompileResults;
import ghidra.app.script.GhidraScript;
import ghidra.program.model.listing.Function;
import ghidra.util.task.TaskMonitor;

import java.io.File;
import java.nio.charset.StandardCharsets;
import java.nio.file.Files;
import java.util.ArrayList;
import java.util.List;
import java.util.concurrent.*;
import java.util.concurrent.atomic.AtomicInteger;

public class ExportDecomp extends GhidraScript {
    @Override
    public void run() throws Exception {
        String[] args = getScriptArgs();
        File out = new File(args.length > 0 ? args[0] : askString("out", "output dir"));
        int threads = args.length > 1 ? Integer.parseInt(args[1]) : 8;
        int timeout = args.length > 2 ? Integer.parseInt(args[2]) : 60;

        java.util.Set<Long> redo = new java.util.HashSet<>();
        if (args.length > 3)
            for (String l : Files.readAllLines(new File(args[3]).toPath()))
                if (!l.isBlank()) redo.add(Long.parseLong(l.trim().replaceFirst("^0x", ""), 16));
        List<Function> todo = new ArrayList<>();
        for (Function f : currentProgram.getFunctionManager().getFunctions(true)) {
            if (!file(out, f).exists() || redo.contains(f.getEntryPoint().getOffset())) todo.add(f);
        }
        println("ExportDecomp: " + todo.size() + " functions to decompile with " + threads + " threads");

        ThreadLocal<DecompInterface> dec = ThreadLocal.withInitial(() -> {
            DecompInterface d = new DecompInterface();
            d.setOptions(new DecompileOptions());
            d.toggleSyntaxTree(false);
            d.openProgram(currentProgram);
            return d;
        });
        List<DecompInterface> all = new CopyOnWriteArrayList<>();
        AtomicInteger done = new AtomicInteger(), failed = new AtomicInteger();
        ExecutorService pool = Executors.newFixedThreadPool(threads);
        for (Function f : todo) {
            pool.submit(() -> {
                DecompInterface d = dec.get();
                if (!all.contains(d)) all.add(d);
                String text;
                try {
                    DecompileResults r = d.decompileFunction(f, timeout, TaskMonitor.DUMMY);
                    text = r.decompileCompleted() ? r.getDecompiledFunction().getC()
                        : "/* decompile failed: " + r.getErrorMessage() + " */\n";
                    if (!r.decompileCompleted()) failed.incrementAndGet();
                } catch (Exception e) {
                    text = "/* decompile exception: " + e + " */\n";
                    failed.incrementAndGet();
                }
                try {
                    File o = file(out, f);
                    o.getParentFile().mkdirs();
                    Files.write(o.toPath(), text.getBytes(StandardCharsets.UTF_8));
                } catch (Exception e) {
                    failed.incrementAndGet();
                }
                int n = done.incrementAndGet();
                if (n % 2000 == 0) println("ExportDecomp: " + n + "/" + todo.size());
            });
        }
        pool.shutdown();
        pool.awaitTermination(7, TimeUnit.DAYS);
        for (DecompInterface d : all) d.dispose();
        println("ExportDecomp: done " + done.get() + ", failed " + failed.get());
    }

    static File file(File out, Function f) {
        String a = String.format("%08X", f.getEntryPoint().getOffset());
        return new File(new File(out, a.substring(0, 4)), a + ".c");
    }
}
