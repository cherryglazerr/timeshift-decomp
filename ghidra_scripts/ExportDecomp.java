// Exports Ghidra's decompiled C and the disassembly of every function in an address range,
// one text file per function, named by address (e.g. 00463880.txt).
// @category TimeShift
import ghidra.app.script.GhidraScript;
import ghidra.app.decompiler.DecompInterface;
import ghidra.app.decompiler.DecompileResults;
import ghidra.program.model.address.Address;
import ghidra.program.model.address.AddressSet;
import ghidra.program.model.listing.Function;
import ghidra.program.model.listing.FunctionIterator;
import ghidra.program.model.listing.Instruction;
import ghidra.program.model.listing.InstructionIterator;
import java.io.File;
import java.io.PrintWriter;

public class ExportDecomp extends GhidraScript {
    @Override
    public void run() throws Exception {
        File dir = askDirectory("Folder to write the function files into", "Choose");
        String lo = askString("Start address", "First address (hex, no 0x)", "00401000");
        String hi = askString("End address", "Last address (hex, no 0x)", "009bd000");
        Address a = currentProgram.getAddressFactory().getAddress(lo);
        Address b = currentProgram.getAddressFactory().getAddress(hi);
        AddressSet set = new AddressSet(a, b);

        DecompInterface di = new DecompInterface();
        di.openProgram(currentProgram);

        int done = 0, failed = 0;
        FunctionIterator it = currentProgram.getFunctionManager().getFunctions(set, true);
        while (it.hasNext() && !monitor.isCancelled()) {
            Function f = it.next();
            String name = String.format("%08x", f.getEntryPoint().getOffset());
            File out = new File(dir, name + ".txt");
            if (out.exists()) { done++; continue; }      // lets you stop and resume
            PrintWriter w = new PrintWriter(out, "UTF-8");
            try {
                w.println("// " + f.getName() + " at " + f.getEntryPoint() + ", size " + f.getBody().getNumAddresses());
                w.println("// ---- decompile ----");
                DecompileResults r = di.decompileFunction(f, 60, monitor);
                if (r != null && r.decompileCompleted()) {
                    w.println(r.getDecompiledFunction().getC());
                } else {
                    w.println("// decompile failed");
                    failed++;
                }
                w.println("// ---- disassembly ----");
                InstructionIterator ii = currentProgram.getListing().getInstructions(f.getBody(), true);
                while (ii.hasNext()) {
                    Instruction ins = ii.next();
                    StringBuilder hex = new StringBuilder();
                    try {
                        for (byte x : ins.getBytes()) hex.append(String.format("%02x ", x & 0xff));
                    } catch (Exception e) { hex.append("?? "); }
                    w.println(String.format("%s  %-24s %s", ins.getAddress(), hex.toString().trim(), ins.toString()));
                }
            } finally {
                w.close();
            }
            done++;
            if (done % 500 == 0) println("exported " + done + " functions...");
        }
        di.dispose();
        println("Done: " + done + " functions written to " + dir + " (" + failed + " failed to decompile)");
    }
}
