// Names the functions and data of the current program (Extreme) after those of the original, through the map that
// address_map.py writes. The original is read from the project.
// Run it on Extreme: ApplyAddressMap.java <address-map.tsv> [<project path of the original, /Stronghold Crusader.exe>]
//
// Each mapped function gets the original's name in the original's namespaces (classes stay classes), and a plate
// comment with its address in the original and how it was matched. A mapped address that is not a function in
// Extreme gets a label, as does each mapped global. Rows marked missing or uncertain are left alone, and so are
// signatures and data types: the unit limit changed the size of several types.
// @category OpenSHC

import java.io.BufferedReader;
import java.io.FileInputStream;
import java.io.InputStreamReader;

import ghidra.app.script.GhidraScript;
import ghidra.framework.model.DomainFile;
import ghidra.program.model.address.Address;
import ghidra.program.model.listing.CodeUnit;
import ghidra.program.model.listing.Function;
import ghidra.program.model.listing.GhidraClass;
import ghidra.program.model.listing.Program;
import ghidra.program.model.symbol.Namespace;
import ghidra.program.model.symbol.SourceType;
import ghidra.program.model.symbol.Symbol;
import ghidra.program.model.symbol.SymbolTable;

public class ApplyAddressMap extends GhidraScript {
    private Program original;
    private SymbolTable symbols;

    private Namespace copy(Namespace ns) throws Exception {
        if (ns == null || ns.isGlobal()) {
            return currentProgram.getGlobalNamespace();
        }
        Namespace parent = copy(ns.getParentNamespace());
        Namespace existing = symbols.getNamespace(ns.getName(), parent);
        if (existing != null) {
            if (ns instanceof GhidraClass && !(existing instanceof GhidraClass)) {
                return symbols.convertNamespaceToClass(existing);
            }
            return existing;
        }
        return ns instanceof GhidraClass ? symbols.createClass(parent, ns.getName(), SourceType.IMPORTED)
                : symbols.createNameSpace(parent, ns.getName(), SourceType.IMPORTED);
    }

    @Override
    public void run() throws Exception {
        String[] args = getScriptArgs();
        String map = args.length > 0 ? args[0] : askFile("Address map", "Apply").getPath();
        String path = args.length > 1 ? args[1] : "/Stronghold Crusader.exe";
        DomainFile file = state.getProject().getProjectData().getFile(path);
        if (file == null) {
            throw new IllegalArgumentException(path + " is not in the project");
        }
        original = (Program) file.getReadOnlyDomainObject(this, DomainFile.DEFAULT_VERSION, monitor);
        try {
            apply(map);
        } finally {
            original.release(this);
        }
    }

    private void apply(String map) throws Exception {
        symbols = currentProgram.getSymbolTable();
        int functions = 0, created = 0, labels = 0, data = 0, skipped = 0, unnamed = 0;
        try (BufferedReader r = new BufferedReader(new InputStreamReader(new FileInputStream(map), "UTF-8"))) {
            String line;
            while ((line = r.readLine()) != null) {
                if (line.startsWith("#")) {
                    continue;
                }
                String[] f = line.split("\t", -1);
                String what = f[0], kind = f[3];
                if (f[2].equals("-") || kind.equals("missing") || kind.equals("uncertain")) {
                    skipped++;
                    continue;
                }
                Address from = original.getAddressFactory().getDefaultAddressSpace().getAddress(f[1]);
                Address to = toAddr(f[2]);
                Symbol source;
                if (what.equals("function")) {
                    Function of = original.getFunctionManager().getFunctionAt(from);
                    source = of == null ? null : of.getSymbol();
                } else {
                    source = original.getSymbolTable().getPrimarySymbol(from);
                }
                if (source == null || source.getSource() == SourceType.DEFAULT) {
                    unnamed++;
                    continue;
                }
                Namespace ns = copy(source.getParentNamespace());
                if (what.equals("function")) {
                    Function fn = getFunctionAt(to);
                    if (fn == null && getFunctionContaining(to) == null) {
                        fn = createFunction(to, null);
                        if (fn != null) {
                            created++;
                        }
                    }
                    if (fn != null) {
                        fn.setParentNamespace(ns);
                        fn.setName(source.getName(), SourceType.USER_DEFINED);
                        String comment = String.format("%s: 0x%s (%s)", original.getName(), f[1].substring(2), kind);
                        String plate = fn.getComment();
                        if (plate == null || !plate.contains(original.getName() + ":")) {
                            fn.setComment(plate == null ? comment : plate + "\n" + comment);
                        }
                        functions++;
                        continue;
                    }
                }
                Symbol label = symbols.createLabel(to, source.getName(), ns, SourceType.USER_DEFINED);
                label.setPrimary();
                currentProgram.getListing().setComment(to, CodeUnit.EOL_COMMENT,
                    String.format("%s: 0x%s (%s)", original.getName(), f[1].substring(2), kind));
                if (what.equals("data")) {
                    data++;
                } else {
                    labels++;
                }
            }
        }
        println(String.format("functions named %d (created %d), code labels %d, data labels %d, skipped %d, "
            + "without a name in the original %d", functions, created, labels, data, skipped, unnamed));
    }
}
