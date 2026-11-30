// Print import health numbers: functions, error bookmarks (bad instructions etc.), and instruction counts.
// @category Crackdown
import ghidra.app.script.GhidraScript;
import ghidra.program.model.listing.Bookmark;
import ghidra.program.model.listing.BookmarkType;
import ghidra.program.model.listing.Instruction;
import ghidra.program.model.listing.InstructionIterator;

import java.util.Iterator;
import java.util.Map;
import java.util.TreeMap;

public class ImportStats extends GhidraScript {
    @Override
    public void run() throws Exception {
        int funcs = currentProgram.getFunctionManager().getFunctionCount();
        Map<String, Integer> cats = new TreeMap<>();
        Iterator<Bookmark> it = currentProgram.getBookmarkManager().getBookmarksIterator(BookmarkType.ERROR);
        int errs = 0;
        while (it.hasNext()) {
            Bookmark b = it.next();
            errs++;
            String c = b.getCategory() + ": " + b.getComment().replaceAll("[0-9a-fA-Fx]{6,}", "#");
            if (c.length() > 90) c = c.substring(0, 90);
            cats.merge(c, 1, Integer::sum);
        }
        int ins = 0, vmx = 0;
        InstructionIterator ii = currentProgram.getListing().getInstructions(true);
        while (ii.hasNext()) {
            Instruction i = ii.next();
            ins++;
            if (i.getMnemonicString().endsWith("128") || i.getMnemonicString().endsWith("128.")) vmx++;
        }
        println("STATS functions=" + funcs + " error_bookmarks=" + errs + " instructions=" + ins + " vmx128=" + vmx);
        cats.entrySet().stream().sorted((a, b) -> b.getValue() - a.getValue()).limit(15)
            .forEach(e -> println("STATS  " + e.getValue() + "  " + e.getKey()));
    }
}
