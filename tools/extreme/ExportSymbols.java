// Writes the functions of the current program, with the address ranges of their bodies, and its named data, for
// address_map.py. Run it on the original program: ExportSymbols.java <output .tsv>
// @category OpenSHC

import java.io.FileOutputStream;
import java.io.OutputStreamWriter;
import java.io.PrintWriter;

import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.AddressRange;
import ghidra.program.model.listing.Data;
import ghidra.program.model.listing.Function;
import ghidra.program.model.symbol.SourceType;
import ghidra.program.model.symbol.Symbol;
import ghidra.program.model.symbol.SymbolIterator;
import ghidra.program.model.symbol.SymbolType;

public class ExportSymbols extends GhidraScript {
    @Override
    public void run() throws Exception {
        String[] args = getScriptArgs();
        String output = args.length > 0 ? args[0] : askString("Output", "Path of the .tsv to write");
        try (PrintWriter w = new PrintWriter(new OutputStreamWriter(new FileOutputStream(output), "UTF-8"))) {
            w.println("# function\tentry\tranges (start-end inclusive, comma separated)\tname");
            w.println("# data\taddress\tlength\tname");
            for (Function f : currentProgram.getFunctionManager().getFunctions(true)) {
                if (f.isExternal()) {
                    continue;
                }
                StringBuilder ranges = new StringBuilder();
                for (AddressRange r : f.getBody()) {
                    ranges.append(ranges.length() > 0 ? "," : "").append(r.getMinAddress()).append("-").append(r.getMaxAddress());
                }
                w.println("function\t" + f.getEntryPoint() + "\t" + ranges + "\t" + f.getName(true).replace('\t', ' '));
            }
            SymbolIterator symbols = currentProgram.getSymbolTable().getAllSymbols(true);
            while (symbols.hasNext()) {
                Symbol s = symbols.next();
                if (s.getSymbolType() != SymbolType.LABEL || s.getSource() != SourceType.USER_DEFINED || !s.isPrimary()
                        || !s.getAddress().isMemoryAddress() || getFunctionContaining(s.getAddress()) != null) {
                    continue;
                }
                Data data = getDataAt(s.getAddress());
                int length = data == null ? 0 : data.getLength();
                w.println("data\t" + s.getAddress() + "\t" + length + "\t" + s.getName(true).replace('\t', ' '));
            }
        }
        println("wrote " + output);
    }
}
