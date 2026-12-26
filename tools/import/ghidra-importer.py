from typing import List
from skink.architecture.enums import Enum, EnumResult
from skink.export.project.project import BasicDataTypeResult, DatatypeDatabasePlan, DefineddataDatabasePlan, FunctionDatabasePlan, Project, SymbolsDatabasePlan
from skink.export.project.collection import ExportedContentCollection, ExportContents
from skink.architecture.structs.struct import Struct
from skink.architecture.unions.union import Union
from skink.architecture.functionsignatures import FunctionSignature
from skink.architecture.typedefs import Typedef
from skink.sarif.symbols.symbol import SymbolResult
from skink.sarif.datatypes.DataTypeResult import DataTypeResult
from skink.sarif.datatypes.FunctionSignatureResult import FunctionSignatureResult
from skink.sarif.datatypes.UnionResult import UnionResult
from skink.sarif.BasicResult import BasicResult
from skink.sarif.datatypes.TypedefResult import AdditionalTypedefProperties, Message, TypedefProperties, TypedefResult
import logging
import re

from skink.export.classes.collect import collect_classes, collect_namespaced_functions
from skink.export.enums.enumfamilies import collect_enum_families
import pathlib
from skink.export.styles.style3.exporter import Exporter, BinaryContext, FunctionOverride, TransformationRules, FileRules
from skink.utils.unique import unique
from skink.architecture.lifecycles import build_lifecycles_from_project

from skink.export.context import DEFAULT, Context
ctx: Context = DEFAULT.copy() # type: ignore
ctx.class_rules.suffix = ""
ctx.struct_rules.suffix = ""
ctx.include.file_extension = ""


import argparse
parser = argparse.ArgumentParser()
parser.add_argument("--sarif", required=False, default="Stronghold Crusader.exe.sarif")
parser.add_argument("--gzf", required=False, default=None, help="Read the program from this .gzf with pyghidra instead of from --sarif")
parser.add_argument("--clear-cache", required=False, action=argparse.BooleanOptionalAction, default=False)
parser.add_argument("--output-dir", required=False, default='src')
parser.add_argument("--verbose", default=False, action=argparse.BooleanOptionalAction)
parser.add_argument("--export-helpers", default=False, action=argparse.BooleanOptionalAction)
parser.add_argument("--overwrite-all", default=False, action=argparse.BooleanOptionalAction)
parser.add_argument("--export-cpp", default=False, action=argparse.BooleanOptionalAction)
parser.add_argument("--dry-run", default=False, action='store_true')
parser.add_argument("--cache", default=True, action=argparse.BooleanOptionalAction)
parser.add_argument("--omit-synthetic-functions", default=True, action=argparse.BooleanOptionalAction,
                    help="Leave the compiler-generated global initializers and atexit destructors out of Init and Meta "
                         "(--no-omit-synthetic-functions declares them as ordinary functions)")
args = parser.parse_args()

if args.verbose:
  logging.getLogger().setLevel(logging.DEBUG)
  logging.getLogger().log(logging.DEBUG, args)

if args.dry_run:
  print(logging.getLogger().getEffectiveLevel())
  print(args)
  exit(0)

static_initializers = None
if args.gzf:
  # Read the program straight from the gzf with pyghidra, no SARIF export and no cache needed
  logging.log(logging.INFO, f"reading program from: {args.gzf}")
  from skink.ghidra.gzf import open_gzf
  from skink.ghidra.static_init import find_static_initializers
  with open_gzf(args.gzf) as program:
    project = Project.from_program(program)
    # The compiler-generated initializers of the global objects: these decide which Constructor_* members are real
    # constructors, see docs/wiki/tutorials/global-constructors-tutorial.md
    static_initializers = find_static_initializers(program, ["_HoldStrong::Global::Init"])
else:
  project = Project(args.sarif,
                    cache_objects=args.cache,
                    cache_path=".cache" if args.cache else None)

# TODO: permit_overwrite = False
logging.log(logging.INFO, "processing all symbol results")
project.build_database(plan_symbols=SymbolsDatabasePlan(store_symbol_result=True, permit_overwrite=True),
                       plan_datatype=DatatypeDatabasePlan(location_rewriter=lambda x: x.replace("_HoldStrong", "OpenSHC"),
                                                          filter=lambda x: x.properties.additionalProperties.location.startswith("/_HoldStrong")),
                       plan_defineddata=DefineddataDatabasePlan(),
                       plan_function=FunctionDatabasePlan(),
                       clear_cache=args.clear_cache)
logging.log(logging.INFO, "processing all symbol results: finished")

lifecycles = None
if static_initializers is not None:
  lifecycles = build_lifecycles_from_project(static_initializers, project)
else:
  logging.warning("constructors and destructors are only recognised when reading a .gzf; "
                  "Constructor_* members are exported as ordinary methods")

logging.log(logging.INFO, "finding all by location")
objs: List[BasicResult] = unique(project.find_all_by_location(location="/_HoldStrong", recursive=True, lookup_lsymbols=True))
logging.log(logging.INFO, "finding all by location: finished")


NO_LIFECYCLE_IN_ARRAY = (
  "No constructor or destructor: {} holds an array of these, and its constructor and destructor are empty in the "
  "original (folded into Constructor_Empty and DoNothing). Declaring one, even an empty inline one, makes MSVC build "
  "and destroy the array with the runtime's vector iterators, which the original does not link.")

bc = BinaryContext(hash="3BB0A8C1", abbreviation="SHC", reccmp_binary="STRONGHOLDCRUSADER")
exporter = Exporter(binary_context=bc,
                    transformation_rules=TransformationRules(use_regex = True, regex={"_HoldStrong": "OpenSHC"}),
                    file_rules = FileRules(one_file_per_function=True, one_file_per_method=True),
                    includes_remapping=[(".*DirectDraw/.*", "ddraw.h"),
                                        (".*/Mss32/.*", "Mss32.h"),
                                        (".*/binkw32/.*", "binkw32.h"),
                                        (".*inaddr.h", "WinSock.h"),
                                        (".*DirectPlay/dplay/.*", "dplay.h"),
                                        (".*DirectPlay/dplobby/.*", "dplobby.h"),
                                        ("HoldStrong_lib/StringObject.*", "<string>"),
                                        ],
                    includes_exclude_regex=[".*Enums/WindowsVirtualKey.*",
                                            ".*Enums/GeneralWindowsMessage.*",
                                            ".*Enums/FilePtrMoveMethod/.*",
                                            ".*winapi_32/.*"],
                    exclude_files_regex=[
                      ".*Enums/WindowsVirtualKey.*",
                      ".*Enums/GeneralWindowsMessage.*",
                      ".*Enums/FilePtrMoveMethod/*",
                      ".*/Mss32/.*",
                      ".*/binkw32/.*",
                      ".*DirectDraw/.*",
                      ".*DirectPlay/dplay/.*",
                      ".*DirectPlay/dplobby/.*",
                      ".*/WindowsHelper/Enums/OpenFlag.*",
                    ],
                    type_mapping={
                      ("/_HoldStrong/WindowsHelper/Enums", "GeneralWindowsMessage"): ("/WinDef.h", "UINT"),
                      ("/_HoldStrong/WindowsHelper/Enums", "RawWindowsMessage"): ("/WinDef.h", "UINT"),
                      ("/_HoldStrong/WindowsHelper/Enums", "WindowsVirtualKey"): ("/WinDef.h", "WPARAM"),
                      ("/_HoldStrong/WindowsHelper/Enums", "GeneralWindowsMessageInt"): ("/WinDef.h", "UINT"),
                      ("/_HoldStrong/WindowsHelper/Enums", "RawWindowsMessageInt"): ("/WinDef.h", "UINT"),
                      ("/_HoldStrong/WindowsHelper/Enums", "WindowsVirtualKeyInt"): ("/WinDef.h", "WPARAM"),
                      ("/_HoldStrong/WindowsHelper/Enums", "FilePtrMoveMethod"): ("/stdio.h", "DWORD"),
                      ("/_HoldStrong/WindowsHelper/Enums", "FilePtrMoveMethodInt"): ("/stdio.h", "DWORD"),
                      ("/_HoldStrong/WindowsHelper/Enums", "OpenFlag"): ("/", "int"),
                      ("/_HoldStrong/WindowsHelper/Enums", "OpenFlagInt"): ("/", "int"),
                      ("/HoldStrong_lib", "StringObject"): ("/", "std::string"),
                      ("/HoldStrong_lib", "StringObject *"): ("/", "std::string"),
                      ("/", "CHAR_CONST"): ("/", "char const"),
                      ("/", "CHAR_CONST*"): ("/", "char const*"),
                      ("/", "CHAR_CONST *"): ("/", "char const *"),
                      ("/", "WCHAR_CONST"): ("/", "wchar_t const"),
                      ("/", "WCHAR_CONST*"): ("/", "wchar_t const*"),
                      ("/", "WCHAR_CONST *"): ("/", "wchar_t const *"),
                      ("/", "VOID_CONST"): ("/", "void const"),
                      ("/", "VOID_CONST*"): ("/", "void const*"),
                      ("/", "VOID_CONST *"): ("/", "void const *"),
                      ('/_HoldStrong/DirectPlay/dplay', 'IDirectPlay4A'): ("/dplay.h", "IDirectPlay4"),
                      ('/_HoldStrong/DirectPlay/dplay', 'IDirectPlay4A *'): ("/dplay.h", "IDirectPlay4 *"),
                      ('/_HoldStrong/DirectPlay/dplay', 'IDirectPlay4A * *'): ("/dplay.h", "IDirectPlay4 * *"),
                      ('/', 'GUID'): ("/guiddef.h", "_GUID"),
                      ('/guiddef.h', 'GUID'): ("/guiddef.h", "_GUID"),
                      ('/winnt.h', "LARGE_INTEGER"): ('/winnt.h', "_LARGE_INTEGER")
                      
                    },
                    inject_forwards_in_files={
                      "OpenSHC/UI/Menu.hpp": [("OpenSHC/UI/FwdMenuMenuItem.hpp",
"""
namespace OpenSHC {
namespace UI {
    class Menu;
    class MenuItem;
}
}
""")],
                      "OpenSHC/UI/MenuItem.hpp": [("OpenSHC/UI/FwdMenuMenuItem.hpp",
"""
namespace OpenSHC {
namespace UI {
    class Menu;
    class MenuItem;
}
}
""")],
                    },
                    inject_includes_in_files={
                      "OpenSHC/OS.hpp": ["fcntl.h", "sys/stat.h"],
                      "OpenSHC/IO/DecoderBuffer.hpp": ["OpenSHC/IO/Helpers/BufferHelper.hpp"]
                    },
                    zap_parameter_indices = {
                      0x004778E0: (1,),
                      0x004779F0: (1,),
                      0x00477B00: (1,),
                    },
                    lifecycles=lifecycles,
                    omit_synthetic_functions=args.omit_synthetic_functions,
                    # The original's code and data are all reimplemented: nothing is resolved to an address anymore
                    resolvers=False,
                    const_globals=lambda address: address < 0x005b6000, # .rdata: the GUIDs
                    aggregate_classes={
                      "_HoldStrong::Text::FontSizeClass": NO_LIFECYCLE_IN_ARRAY.format("TextManager"),
                      "_HoldStrong::Game::ScenarioEvents::InGameEventUnionVersion": NO_LIFECYCLE_IN_ARRAY.format("MapPropertiesState"),
                      # Initialized with braces, which C++98 only allows without constructors
                      "_HoldStrong::UI::MenuItem": "",
                      "_HoldStrong::UI::Drawing::ButtonGmData": "",
                    },
                    function_overrides={
                      0x0047C5D0: FunctionOverride(parameter_types={0: "GUID const*", 1: "GUID const*"}), # isEqualGUID
                      0x0057F8EE: FunctionOverride(suffix="throw()"), # __stricmp
                      0x005824CD: FunctionOverride(suffix="throw()"), # __toupper
                      0x00583D55: FunctionOverride(prefix="__declspec(noreturn)"), # _exit
                    },
                    # Ghidra has the menu item callbacks as (int, ...), as some are called with more arguments
                    omit_varargs=lambda f: f.f.properties.additionalProperties.namespace.startswith("_HoldStrong::UI"))

collection = ExportedContentCollection(ignore_duplicates=True)


logging.log(logging.INFO, "collecting classes")
clsses = list(collect_classes(objs))
logging.log(logging.INFO, "collecting classes: finished")

logging.log(logging.INFO, "collecting namespaced functions")
namespaced_functions = list(collect_namespaced_functions(objs))
logging.log(logging.INFO, "collecting namespaced functions: finished")

enum_families, enum_orphans = collect_enum_families(objs)
enum_families_dict = {f.name: f for f in enum_families}
enum_family_names = [f.name for f in enum_families]

def is_symbol_addr_in_useful_range(addr):
  if addr in (0x005b6000, 0x00618250, 0x00b38688):
    return True
  if addr == 0x00b941c0:
    return False # +Infinity double, a constant of the compiler
  if addr >= 0x00df37e0 and addr < 0x00df37f0:
    return False # variables of the runtime library
  if addr < 0x005a6e20:
    return False
  if addr == 0x005ac12c:
    return True
  if addr >= 0x005a6f00 and addr < 0x005b6004:
    return False
  if addr >= 0x00b93208 and addr < 0x00b95780:
    return False
  if addr >= 0x00b383f0 and addr < 0x00b3868c:
    return False
  if addr >= 0x02427478:
    return False
  return True

data_addresses = list((addr, symb, ddr) for addr, symb, ddr, dt, isClass in project.find_global_primary_symbol_defined_data_pairs_by_address() if is_symbol_addr_in_useful_range(addr))

for c in exporter.export_symbols(((addr, symbol, ddr, "") for addr, symbol, ddr in data_addresses), destination="OpenSHC/Globals", namespace="OpenSHC"):
  collection.add(c)

if args.export_helpers:
  collection.add(*exporter.export_helpers())

for cls in clsses:
  collection.add(*exporter.export_class(cls, export_bodies=args.export_cpp))
for ns in namespaced_functions:
  collection.add(*exporter.export_namespace(ns, export_bodies=args.export_cpp))

addressables = []
for addr, addressable in project.db_function.items():
  if isinstance(addr, int) and addr > 0:
    addressables.append(addressable)
for addr, addressable in project.db_defineddata.items():
  if isinstance(addr, int) and addr > 0:
    addressables.append(addressable)
for addr, addressable in project.db_sym.address_db.items():
  if isinstance(addr, int) and addr > 0:
    for a in addressable:
      if a.extra:
        addressables.append(a.extra)

collection.add(exporter.export_addresses(addressables))

class_paths = set(cls.location(ctx) for cls in clsses)

for obj in objs:
  if isinstance(obj, DataTypeResult):
    if obj.message.text == "DT.Struct":
      global S
      s = Struct(obj)
      if s.name == "GameSynchronyState":
        S = s
      if s.path(ctx) not in class_paths:
        collection.add(exporter.export_struct(s))
  elif isinstance(obj, EnumResult):
    e = Enum(obj)
    if e.name == "BOOLEnum":
      # Swallow Ghidras enum
      collection.add(exporter.export_typedef_raw(location="OpenSHC/WindowsHelper/Enums",
                                                 namespace_path="OpenSHC::WindowsHelper::Enums",
                                                 name="BOOLEnum",
                                                 type="BOOL"))
    elif obj in enum_orphans:
      #if e.er.properties.additionalProperties.size == 4:
      collection.add(exporter.export_enum(e, hexvalue=e.name.endswith("BitwiseFlagEnum")))
      #else:
      #  collection.add(*exporter.export_sized_enum(e))
    else:
      if obj.properties.additionalProperties.name in enum_family_names:
        # is root
        if obj.properties.additionalProperties.size != 4:
          logging.warning(f"root enum of family is not of type int: '{e.location(ctx)}/{e.name}'")
        collection.add(exporter.export_enum(e))
      else:
        # TODO: add "startswith" logic to find the actual family?
        collection.add(exporter.export_enum_typedef(e))
  elif isinstance(obj, UnionResult):
    e = Union(obj)
    collection.add(exporter.export_union(e))
  elif isinstance(obj, FunctionSignatureResult):
    fsr = FunctionSignature(obj)
    collection.add(exporter.export_function_signature(fsr))
  elif isinstance(obj, TypedefResult):
    td = Typedef(obj)
    if "*" in td.name:
      continue
    collection.add(exporter.export_typedef(td))

def write_injected_header(destination: pathlib.Path, name: str):
  destination.parent.mkdir(parents=True, exist_ok=True)
  destination.write_bytes((pathlib.Path(__file__).parent / "injected-headers" / name).read_bytes())

TOWER_RUINS_COMMENT = """\
// fixme: the cost rows of the two ruins below also hold the price of the tower mangonel and the tower
// fixme: ballista (50 gold). placeBuilding charges a building's cost row for every placement, also for the
// fixme: ruin a collapsing tower leaves, so losing a lookout or perimeter tower costs its owner 50 gold.
"""

PLAYER_COLOR_COLORS = """\
// The table of the neutral colour (0) and those of the eight player colours. In the original the players'
// tables, DAT_MiniMapPlayerColorColorsFrom1, are a global of their own right behind this one, which code
// reads through this member as well; cmake/data-order.txt places them so. Builds that do not order the
// data have to hold all nine here.
#ifdef OPENSHC_ORIGINAL_DATA_ORDER
ushort PlayerColorColors[1][4][2]; // 0x000001EC length: 16
#else
ushort PlayerColorColors[9][4][2]; // 0x000001EC length: 144
#endif
"""

def patch_header(path: pathlib.Path, pattern: str, replacement: str):
  """Replaces the one match of pattern; {0} in the replacement is the matched text."""
  content = path.read_bytes().decode("utf-8").replace("\r\n", "\n")
  content, count = re.subn(pattern, lambda m: replacement.replace("{0}", m[0]), content, flags=re.MULTILINE)
  if count != 1:
    logging.warning(f"patch matches {count} times instead of once in {path}: {pattern}")
  path.write_bytes(content.encode("utf-8"))

def write_patches(output_dir: pathlib.Path):
  # Unsigned in Ghidra, but compared as an int
  patch_header(output_dir / "OpenSHC/Text/TextAlignment.hpp", r"\bTTA_RIGHT = 4294967295\b", "TTA_RIGHT = -1")

  patch_header(output_dir / "OpenSHC/Map/Buildings/BuildingType.hpp",
               r"\bBT_TOWER1_DESTROYED = ", TOWER_RUINS_COMMENT + "{0}")

  # In the original the tables of the eight player colours are a global of their own behind the struct, which only
  # builds that order the data like the original can have
  minimap = output_dir / "OpenSHC/UI/MiniMap/MiniMapDefinedData.hpp"
  patch_header(minimap, r"^.*\bPlayerColorColors\s*\[1\].*$", PLAYER_COLOR_COLORS)
  patch_header(minimap, r"^[ \t]*static_assert_cpp98_obj\(.*$", "#ifdef OPENSHC_ORIGINAL_DATA_ORDER\n{0}\n#endif")

  write_injected_header(output_dir / "OpenSHC/Map/Navigation/PathFindingState/" / "LinkageNeighbourAsm.hpp", "LinkageNeighbourAsm.hpp")

  write_injected_header(output_dir / "OpenSHC/UI/Drawing/TextureRenderCore/" / "RGB555To565Asm.hpp", "RGB555To565Asm.hpp")

  write_injected_header(output_dir / "OpenSHC/Map/TileMapState/" / "NeighbourFlagsAsm.hpp", "NeighbourFlagsAsm.hpp")

  write_injected_header(output_dir / "OpenSHC/Map/TileMapState/" / "NeighbourFlagsGlobalAsm.hpp", "NeighbourFlagsGlobalAsm.hpp")

  write_injected_header(output_dir / "OpenSHC/Map/Units/" / "TroopValueState.asm.hpp", "TroopValueState.asm.hpp")

if not args.dry_run:
  # TODO: 
  collection.write_to_disk(pathlib.Path(args.output_dir), overwrite_all=args.overwrite_all, no_touch_warning="THIS FILE IS AUTO GENERATED\n  Communicate changes to the dev team (e.g. via a Pull Request).\n  Changes get lost otherwise.")
  write_patches(pathlib.Path(args.output_dir))