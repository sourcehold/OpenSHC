# CMakeList.txt : CMake project for OpenSHC

cmake_minimum_required (VERSION 3.21)

function(file_add_depends FILE)
    cmake_parse_arguments(ADDITIONAL_ARGS "EXISTENCE_ONLY" "" "" ${ARGN})

    if(ADDITIONAL_ARGS_EXISTENCE_ONLY)
        message(STATUS "Add file system dependency on existence: ${FILE}")
        file(GLOB _ CONFIGURE_DEPENDS "${FILE}")
    else()
        message(STATUS "Add file system dependency: ${FILE}")
        if(EXISTS "${FILE}")
            set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${FILE}")
        else()
            # Trigger reconfigure if the file comes into existence
            file(GLOB _ CONFIGURE_DEPENDS "${FILE}")
        endif()
    endif()
endfunction()

# NOTE: POST_BUILD does not run if the target is unchanged, so a config switch will not trigger them again, so clean + build if issues happen
function(target_file_copy_if_different TARGET FILE DEST)
    message(STATUS "Ensure file \"${FILE}\" is copied to \"${DEST}\" if different for target: ${TARGET}")
    add_custom_command(TARGET ${TARGET} POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different "${FILE}" "${DEST}"
    )
endfunction()
function(file_dependent_read_list FILE LIST)
    file_add_depends("${FILE}")
    file(STRINGS "${FILE}" TEMP_LIST)
    set(${LIST} "${TEMP_LIST}" PARENT_SCOPE)
endfunction()

project ("OpenSHC" LANGUAGES C CXX ASM_MASM)

# Name of exe and dll should be the same
set(OPEN_SHC_NAME "OpenSHC")

# Set to the games version we try to reimplement
# TODO: Discuss: Since the approach should not entail module releases, the version could stay fixed.
# Only devs and interested users would use it and it will have no options to begin with
set(OPEN_SHC_VERSION 1.41.0)

set(CRUSADER_DIR "${CMAKE_SOURCE_DIR}/_original")

# Use static runtime
set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
# The static runtime is that of the security update KB2538218 (MSVC1400-SP1/README.md), as Stronghold Crusader has it.
# Some language versions were linked with SP1's own: OPENSHC_RUNTIME SP1 puts its folder first on the library path.
set(OPENSHC_RUNTIME "" CACHE STRING "The static runtime: empty for KB2538218's, SP1 for SP1's own")
set_property(CACHE OPENSHC_RUNTIME PROPERTY STRINGS "" SP1)
if(OPENSHC_RUNTIME STREQUAL "SP1")
    link_directories(BEFORE ${CMAKE_SOURCE_DIR}/MSVC1400-SP1/VC/lib/sp1)
elseif(OPENSHC_RUNTIME)
    message(FATAL_ERROR "OPENSHC_RUNTIME: ${OPENSHC_RUNTIME} is not a runtime of the toolchain")
endif()

set(CMAKE_CXX_FLAGS "/W3 /EHsc /D \"WIN32\" /D \"_WINDOWS\"")
set(CMAKE_CXX_FLAGS_DEBUG "/Gm /Zi /Od /D \"_DEBUG\"")
# /Ob1: inline only what is declared inline or defined in a class. The original does not inline one game function into
# another, even where the two share a translation unit; /O2's default /Ob2 would.
set(CMAKE_CXX_FLAGS_RELEASE "/O2 /Ob1 /D \"NDEBUG\"")
set(CMAKE_CXX_FLAGS_RELWITHDEBINFO "/Zi /O2 /Ob1 /D \"NDEBUG\"")
set(CMAKE_CXX_FLAGS_MINSIZEREL "/Os /D \"NDEBUG\"")

# The original was linked without /debug and without /OPT options, so with the linker's defaults. Those drop
# unreferenced functions (it holds only the jmp thunks of the imports it calls without __declspec(dllimport), eight,
# and only the runtime library functions something calls) and fold identical ones (every empty destructor, DoNothing
# and the empty constructors share one address, and the dynamic initializers and atexit destructors that use them only
# match when ours do too). /debug switches the first off, and /OPT:REF switches both on again. Do not add /OPT:ICF: it
# folds more than the default does, also the exception handlers' unwind code, which the original has unfolded.
# /debug also puts a debug directory into .rdata, which moves what follows it, so only the Original preset gives the
# original's data addresses. RelWithDebInfo has the pdb that reccmp needs.
set(CMAKE_EXE_LINKER_FLAGS "/machine:I386")
# Debug: not incremental, because link.exe 8.00.50727.762 ends an incremental link of the exe or DLL with
# LNK1000 (its .ilk file stops at 128 MiB).
set(CMAKE_EXE_LINKER_FLAGS_DEBUG "/incremental:no /debug")
set(CMAKE_EXE_LINKER_FLAGS_RELEASE "/incremental:no /OPT:REF")
set(CMAKE_EXE_LINKER_FLAGS_RELWITHDEBINFO "/incremental:no /debug /OPT:REF")
set(CMAKE_EXE_LINKER_FLAGS_MINSIZEREL "/incremental:no /OPT:REF")

set(CMAKE_STATIC_LINKER_FLAGS "/machine:I386")

set(CMAKE_SHARED_LINKER_FLAGS "/machine:I386")
set(CMAKE_SHARED_LINKER_FLAGS_DEBUG "/incremental:no /debug")
set(CMAKE_SHARED_LINKER_FLAGS_RELEASE "/incremental:no /OPT:NOREF /OPT:NOICF")
set(CMAKE_SHARED_LINKER_FLAGS_RELWITHDEBINFO "/incremental:no /debug")
set(CMAKE_SHARED_LINKER_FLAGS_MINSIZEREL "/incremental:no /OPT:NOREF /OPT:NOICF")

message(STATUS "CMAKE_C_FLAGS is ${CMAKE_C_FLAGS}")
message(STATUS "CMAKE_C_FLAGS_RELWITHDEBINFO is ${CMAKE_C_FLAGS_RELWITHDEBINFO}")
message(STATUS "CMAKE_CXX_FLAGS is ${CMAKE_CXX_FLAGS}")
message(STATUS "CMAKE_CXX_FLAGS_RELWITHDEBINFO is ${CMAKE_CXX_FLAGS_RELWITHDEBINFO}")

# Handled by path, but explicitly included to support IntelliSense
include_directories(${CMAKE_SOURCE_DIR}/MSVC1400-SP1/VC/include ${CMAKE_SOURCE_DIR}/MSVC1400-SP1/VC/PlatformSDK/Include)

# The libraries the exe links (the Windows ones, binkw32 and Mss32 from dependencies/recreated, ddraw and dplayx from
# the DirectX SDK, pklib) are listed in the original's order below, at the exe target.

# Handle dependencies without source files
include_directories(${CMAKE_SOURCE_DIR}/dependencies/recreated/include)
link_directories(${CMAKE_SOURCE_DIR}/dependencies/recreated/lib)

# Handle DirectDraw and DirectPlay
include_directories(${CMAKE_SOURCE_DIR}/dependencies/DXSDK_Aug2007/include)
link_directories(${CMAKE_SOURCE_DIR}/dependencies/DXSDK_Aug2007/lib)

# Handle pklib: the game includes dependencies/pklib/pklib.h and links the prebuilt dependencies/recreated/lib/pklib.lib,
# which Visual C++ 2.0 builds from dependencies/pklib (dependencies/recreated/README.md). An imported target
# names the file by its path, so a pklib.lib that an earlier build left in the build folder is not linked instead.
add_library(pklib STATIC IMPORTED)
set_target_properties(pklib PROPERTIES IMPORTED_LOCATION ${CMAKE_SOURCE_DIR}/dependencies/recreated/lib/pklib.lib)
include_directories(${CMAKE_SOURCE_DIR}/dependencies/pklib)

# Make src/ a valid include directory
include_directories(
    ${CMAKE_SOURCE_DIR}/src
)

# Include precomp header
set(PCH_FILE ${CMAKE_SOURCE_DIR}/src/precomp/pch.h)

# Stronghold Crusader Extreme is the same build of the game with a higher unit limit and some extra features. The
# Extreme preset builds it, and reccmp's STRONGHOLDCRUSADEREXTREME target measures it against
# Stronghold_Crusader_Extreme.exe; code that differs between the two goes in #ifdef OPENSHC_EXTREME
# (docs/wiki/extreme.md).
option(OPENSHC_EXTREME "Build Stronghold Crusader Extreme instead of Stronghold Crusader" OFF)
if(OPENSHC_EXTREME)
    add_compile_definitions(OPENSHC_EXTREME)
endif()
# The language versions of both games (docs/wiki/versions.md): the same code with OPENSHC_LANGUAGE_<LANGUAGE> and
# OPENSHC_LOCALIZED defined, and OPENSHC_CJK for the Chinese and Japanese ones, which write double-byte text.
set(OPENSHC_LANGUAGE "" CACHE STRING "A language version: CHINESE, JAPANESE, RUSSIAN or UKRAINIAN (empty: English)")
set_property(CACHE OPENSHC_LANGUAGE PROPERTY STRINGS "" CHINESE JAPANESE RUSSIAN UKRAINIAN)
if(OPENSHC_LANGUAGE)
    if(NOT OPENSHC_LANGUAGE MATCHES "^(CHINESE|JAPANESE|RUSSIAN|UKRAINIAN)$")
        message(FATAL_ERROR "OPENSHC_LANGUAGE: ${OPENSHC_LANGUAGE} is not a language version of the game")
    endif()
    # The language versions are built with UNICODE: the game's text is wide, and the Windows functions that take text
    # are the wide ones, which the Microsoft Layer for Unicode provides (unicows.lib, below)
    add_compile_definitions(OPENSHC_LANGUAGE_${OPENSHC_LANGUAGE} OPENSHC_LOCALIZED UNICODE _UNICODE)
    if(OPENSHC_LANGUAGE MATCHES "^(CHINESE|JAPANESE)$")
        add_compile_definitions(OPENSHC_CJK)
    endif()
endif()
# The files that lay the exe out like the original (cmake/data-order.txt, cmake/icf-order.txt and cmake/icf-padding.txt
# below) have Extreme's versions in cmake/extreme, and those of a language version in cmake/versions/<game>-<language>.
# Each is taken from the first folder of OPENSHC_LAYOUT_DIRS that has it: the version's, Extreme's, then cmake's. The
# original executable is Stronghold_Crusader_Extreme.exe for Extreme, and the ExtremeOriginal preset is Extreme's
# Original preset.
set(OPENSHC_LAYOUT_DIRS "${CMAKE_SOURCE_DIR}/cmake")
set(OPENSHC_LAYOUT_OPTION)
if(OPENSHC_EXTREME)
    list(PREPEND OPENSHC_LAYOUT_DIRS "${CMAKE_SOURCE_DIR}/cmake/extreme")
    list(APPEND OPENSHC_LAYOUT_OPTION --extreme)
    set(ORIGINAL_EXE_NAME "Stronghold_Crusader_Extreme.exe")
    set(OPENSHC_VERSION_GAME extreme)
else()
    set(ORIGINAL_EXE_NAME "Stronghold Crusader.exe")
    set(OPENSHC_VERSION_GAME crusader)
endif()
if(OPENSHC_LANGUAGE)
    string(TOLOWER "${OPENSHC_LANGUAGE}" OPENSHC_VERSION_LANGUAGE)
    string(SUBSTRING "${OPENSHC_VERSION_LANGUAGE}" 0 1 OPENSHC_VERSION_INITIAL)
    string(TOUPPER "${OPENSHC_VERSION_INITIAL}" OPENSHC_VERSION_INITIAL)
    string(SUBSTRING "${OPENSHC_VERSION_LANGUAGE}" 1 -1 OPENSHC_VERSION_REST)
    set(OPENSHC_VERSION_DIR "cmake/versions/${OPENSHC_VERSION_GAME}-${OPENSHC_VERSION_LANGUAGE}")
    list(PREPEND OPENSHC_LAYOUT_DIRS "${CMAKE_SOURCE_DIR}/${OPENSHC_VERSION_DIR}")
    # The other language versions are laid out like the Chinese ones: the files their folder does not have are the
    # Chinese folder's
    if(NOT OPENSHC_VERSION_LANGUAGE STREQUAL "chinese")
        list(INSERT OPENSHC_LAYOUT_DIRS 1 "${CMAKE_SOURCE_DIR}/cmake/versions/${OPENSHC_VERSION_GAME}-chinese")
    endif()
    list(APPEND OPENSHC_LAYOUT_OPTION --layout "${OPENSHC_VERSION_DIR}")
    string(REPLACE ".exe" " - ${OPENSHC_VERSION_INITIAL}${OPENSHC_VERSION_REST}.exe" ORIGINAL_EXE_NAME
        "${ORIGINAL_EXE_NAME}")
endif()
# openshc_layout_file(VARIABLE NAME): the path of the layout file NAME in the first folder of OPENSHC_LAYOUT_DIRS that
# has it (that of cmake when none has it)
function(openshc_layout_file VARIABLE NAME)
    foreach(DIR IN LISTS OPENSHC_LAYOUT_DIRS)
        if(EXISTS "${DIR}/${NAME}")
            set(${VARIABLE} "${DIR}/${NAME}" PARENT_SCOPE)
            return()
        endif()
    endforeach()
    set(${VARIABLE} "${CMAKE_SOURCE_DIR}/cmake/${NAME}" PARENT_SCOPE)
endfunction()

# Include openshc source files or local alternative
# cmake/openshc-sources.txt lists every source file in link order, which is the original's address order: the functions
# are laid out as in the original, and the dynamic initializers of the globals run in the original's order, which they
# depend on (docs/wiki/initialization-order.md). cmake/generate-openshc-sources.py writes the list, and with --extreme
# the one in Extreme's address order, cmake/extreme/openshc-sources.txt.
openshc_layout_file(OPENSHC_SOURCES_FILE openshc-sources.txt)
set(OPENSHC_SOURCES_FILE_LOCAL "${CMAKE_SOURCE_DIR}/cmake/openshc-sources.txt.local")
if(EXISTS "${OPENSHC_SOURCES_FILE_LOCAL}")
    message(STATUS "WARNING: Found and using openshc-sources.txt.local")
    file_dependent_read_list("${OPENSHC_SOURCES_FILE_LOCAL}" OPENSHC_SOURCES)
else()
    file_dependent_read_list("${OPENSHC_SOURCES_FILE}" OPENSHC_SOURCES)
    file_add_depends("${OPENSHC_SOURCES_FILE_LOCAL}") # Add to notice if it comes into existence
    # Warn about source files the list misses or no longer has; the build itself only uses the list
    find_package(Python3 COMPONENTS Interpreter)
    if(Python3_FOUND)
        execute_process(
            COMMAND "${Python3_EXECUTABLE}" "${CMAKE_SOURCE_DIR}/cmake/generate-openshc-sources.py" --check
            RESULT_VARIABLE OPENSHC_SOURCES_CHECK
        )
        if(NOT OPENSHC_SOURCES_CHECK EQUAL 0)
            message(WARNING "cmake/openshc-sources.txt is out of date; run python cmake/generate-openshc-sources.py")
        endif()
    endif()
endif()

# Set per file compiler flags, such as /GL
# Some class methods do not clobber the ECX register and calling such methods repeatedly means
# in assembly that a 'mov ecx, offset' instruction is ommitted. This appears to be difficult to reconstruct
# in our reimplementation for two reasons: we have a one function per cpp file approach, which makes it more unlikely
# that the compiler knows about the ECX optimization, and second, we don't know the original source code's file structure.
# Perhaps they had multiple implementations per cpp file, but we need more cases to prove this is the case.
# For now, we set the /GL flag for a select number of files. Setting the /GL flag in *both* the caller and callee function
# implementation removes the unnecessary mov ecx instruction from the callers code.
file_dependent_read_list("${CMAKE_SOURCE_DIR}/cmake/compiler-flags-gl.txt" COMPILER_FLAG_GL_FILES)

# On by default in release builds: compile each caller of cmake/function-visibility.txt in one translation unit
# with the callees whose bodies it must see, instead of relying on /GL. cmake/function-visibility-units.py groups
# the listed functions and writes one wrapper .cpp per group that #includes its members. The wrappers replace their
# members in the build, each in the place of its median member, and the members leave the /GL list; the wrappers
# themselves are built without /GL.
# cmake/data-visibility.txt does the same for globals: a global's .cpp joins the unit of the functions listed under it.
# cmake/unit-padding.txt puts dummy declarations in front of a member, for the functions whose register choices depend
# on the translation unit's symbol count; a padded .cpp in no group gets a wrapper of its own.
# Debug builds keep one file per function, so breakpoints and edits stay on the members' own files.
option(OPENSHC_FUNCTION_VISIBILITY_UNITS "Build the function-visibility.txt groups as wrapper units, not /GL" ON)
if(OPENSHC_FUNCTION_VISIBILITY_UNITS AND CMAKE_BUILD_TYPE MATCHES "^(Release|RelWithDebInfo|MinSizeRel)$")
    find_package(Python3 REQUIRED COMPONENTS Interpreter)
    set(VISIBILITY_DIR "${CMAKE_BINARY_DIR}/function-visibility-units")
    file(MAKE_DIRECTORY "${VISIBILITY_DIR}")
    string(REPLACE ";" "\n" VISIBILITY_SOURCES_TEXT "${OPENSHC_SOURCES}")
    file(WRITE "${VISIBILITY_DIR}/sources.txt" "${VISIBILITY_SOURCES_TEXT}\n")
    file_add_depends("${CMAKE_SOURCE_DIR}/cmake/function-visibility.txt")
    file_add_depends("${CMAKE_SOURCE_DIR}/cmake/function-visibility-units.py")
    file_add_depends("${CMAKE_SOURCE_DIR}/cmake/data-visibility.txt")
    # a layout whose units read their members in another order than the original's has a unit-order.txt of its own
    openshc_layout_file(VISIBILITY_UNIT_ORDER unit-order.txt)
    file_add_depends("${VISIBILITY_UNIT_ORDER}")
    openshc_layout_file(VISIBILITY_UNIT_PADDING unit-padding.txt)
    file_add_depends("${VISIBILITY_UNIT_PADDING}")
    # groups that only one layout has (Crusader Extreme's translation units hold functions the original's do not)
    set(VISIBILITY_LAYOUT_GROUPS "")
    openshc_layout_file(VISIBILITY_LAYOUT_GROUPS_FILE unit-groups.txt)
    if(EXISTS "${VISIBILITY_LAYOUT_GROUPS_FILE}")
        set(VISIBILITY_LAYOUT_GROUPS "${VISIBILITY_LAYOUT_GROUPS_FILE}")
        file_add_depends("${VISIBILITY_LAYOUT_GROUPS}")
    endif()
    execute_process(
        COMMAND "${Python3_EXECUTABLE}" "${CMAKE_SOURCE_DIR}/cmake/function-visibility-units.py"
            "${CMAKE_SOURCE_DIR}" "${CMAKE_SOURCE_DIR}/cmake/function-visibility.txt"
            "${VISIBILITY_DIR}/sources.txt" "${VISIBILITY_DIR}" "${CMAKE_SOURCE_DIR}/cmake/data-visibility.txt"
            "${VISIBILITY_UNIT_ORDER}" "${VISIBILITY_UNIT_PADDING}"
            ${VISIBILITY_LAYOUT_GROUPS}
        RESULT_VARIABLE VISIBILITY_RESULT
    )
    if(NOT VISIBILITY_RESULT EQUAL 0)
        message(FATAL_ERROR "cmake/function-visibility-units.py failed")
    endif()
    include("${VISIBILITY_DIR}/units.cmake")
    # HEADER_INLINE (src/precomp/CompileMacros.h) is `inline` only when the units are built.
    add_compile_definitions(OPENSHC_FUNCTION_VISIBILITY_UNITS)
    if(OPENSHC_VISIBILITY_MEMBER_FILES)
        list(REMOVE_ITEM COMPILER_FLAG_GL_FILES ${OPENSHC_VISIBILITY_MEMBER_FILES})
    endif()
    set(OPENSHC_SOURCES ${OPENSHC_VISIBILITY_SOURCES_IN_ORDER})
    # A wrapper of a large unit can exceed the 65,279 sections of a COFF object (C1128); /bigobj only changes the
    # object file format, not the code.
    if(OPENSHC_VISIBILITY_UNIT_FILES)
        set_source_files_properties(${OPENSHC_VISIBILITY_UNIT_FILES} PROPERTIES COMPILE_OPTIONS /bigobj)
    endif()
    # The units of cmake/unit-order.txt that the original compiled without the precompiled header: the compiler
    # numbers the functions of the header before those of the source, which changes the order it emits them in.
    # These wrappers include pch.h themselves.
    if(OPENSHC_VISIBILITY_UNITS_WITHOUT_PCH)
        set_source_files_properties(${OPENSHC_VISIBILITY_UNITS_WITHOUT_PCH} PROPERTIES SKIP_PRECOMPILE_HEADERS ON)
    endif()
endif()

if(COMPILER_FLAG_GL_FILES)
    set_source_files_properties(${COMPILER_FLAG_GL_FILES} PROPERTIES COMPILE_OPTIONS /GL)
endif()

# Changes that are not in the original but let the game run on current Windows, such as the 32-bit display on
# Windows 8 and later in initializeDirectDraw. The code keeps the original in the #else branch of each
# #ifdef OPENSHC_COMPATIBILITY, so builds compared with the original leave the option off. It is off by default only in
# RelWithDebInfo builds, which are what reccmp measures, and in the Original preset; Debug and Release builds are for
# running the game.
if(CMAKE_BUILD_TYPE STREQUAL "RelWithDebInfo")
    set(OPENSHC_COMPATIBILITY_DEFAULT OFF)
else()
    set(OPENSHC_COMPATIBILITY_DEFAULT ON)
endif()
option(OPENSHC_COMPATIBILITY "Build the changes that let the game run on current Windows" ${OPENSHC_COMPATIBILITY_DEFAULT})
if(OPENSHC_COMPATIBILITY)
    add_compile_definitions(OPENSHC_COMPATIBILITY)
elseif(CMAKE_BUILD_TYPE STREQUAL "Release")
    # The Original preset: functions that nothing calls but whose imports give the import address table the original's
    # order (docs/wiki/import-order.md), and constants the original does not have dropped (src/precomp/CompileMacros.h)
    add_compile_definitions(OPENSHC_ORIGINAL_LAYOUT)
endif()

# The unit limit: the unit slots, 2500 in the original. src/precomp/CompileMacros.h derives the tribes, the enemies a
# player notices and every other count and size that depends on it (docs/wiki/unit-limit.md); the tribes and the
# enemies can be set on their own as well. A build with other values converts the original's maps and saves when it
# reads them, writes files the original cannot read, and reccmp only compares a build with the original's.
set(OPENSHC_MAX_UNITS 2500 CACHE STRING "Unit slots (at least 2500, at most 32767)")
set(OPENSHC_MAX_TRIBES "" CACHE STRING "Tribes (at least 1250; empty for half the unit slots)")
set(OPENSHC_MAX_NOTICED_ENEMIES "" CACHE STRING "Enemy units each player notices (at least 2500; empty for the unit slots)")
add_compile_definitions(OPENSHC_MAX_UNITS=${OPENSHC_MAX_UNITS})
if(NOT OPENSHC_MAX_TRIBES STREQUAL "")
    add_compile_definitions(OPENSHC_MAX_TRIBES=${OPENSHC_MAX_TRIBES})
endif()
if(NOT OPENSHC_MAX_NOTICED_ENEMIES STREQUAL "")
    add_compile_definitions(OPENSHC_MAX_NOTICED_ENEMIES=${OPENSHC_MAX_NOTICED_ENEMIES})
endif()



# The unreferenced functions of cmake/icf-padding.txt (see below at icf-order.txt). They contribute no code, so their
# object can go anywhere in the link: a `before SOURCE` line puts it in front of that source, which moves the
# functions of the link in the linker's unstable sort as well. Without one it is linked last (below).
find_package(Python3 REQUIRED COMPONENTS Interpreter)
openshc_layout_file(ICF_PADDING_FILE icf-padding.txt)
file_add_depends("${ICF_PADDING_FILE}")
file(STRINGS "${ICF_PADDING_FILE}" ICF_PADDING REGEX "^[0-9]+$" LIMIT_COUNT 1)
file(STRINGS "${ICF_PADDING_FILE}" ICF_PADDING_BEFORE REGEX "^before " LIMIT_COUNT 1)
set(ICF_PADDING_SOURCE "${CMAKE_BINARY_DIR}/icf-padding.cpp")
execute_process(COMMAND "${Python3_EXECUTABLE}" "${CMAKE_SOURCE_DIR}/cmake/check-icf-order.py" --write-source
    "${ICF_PADDING_SOURCE}" "${ICF_PADDING}")
set(OPENSHC_EXE_SOURCES ${OPENSHC_SOURCES})
if(ICF_PADDING_BEFORE)
    string(REGEX REPLACE "^before +" "" ICF_PADDING_BEFORE "${ICF_PADDING_BEFORE}")
    list(FIND OPENSHC_EXE_SOURCES "${ICF_PADDING_BEFORE}" ICF_PADDING_INDEX)
    if(ICF_PADDING_INDEX EQUAL -1)
        message(FATAL_ERROR "icf-padding.txt: ${ICF_PADDING_BEFORE} is not a source of OpenSHC.exe of its own")
    endif()
    list(INSERT OPENSHC_EXE_SOURCES ${ICF_PADDING_INDEX} "${ICF_PADDING_SOURCE}")
endif()

# Create the OpenSHC.exe target, should not require the game
add_executable(OpenSHC.exe WIN32 src/entry.cpp ${OPENSHC_EXE_SOURCES})
set_target_properties(OpenSHC.exe PROPERTIES OUTPUT_NAME ${OPEN_SHC_NAME})
set_target_properties(OpenSHC.exe PROPERTIES RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/EXE")
target_compile_definitions(OpenSHC.exe PRIVATE OPEN_SHC_EXE)
target_precompile_headers(OpenSHC.exe PRIVATE $<$<COMPILE_LANGUAGE:CXX>:${PCH_FILE}>)

# Miles' MSS_auto_cleanup (RegisterMilesAILShutdown), which mss.h's AIL_startup runs, and the atexit function it
# registers (AIL_shutdown_proxy). The original takes them from mss32.lib: they lie right after the AIL_shutdown import
# thunk, behind pklib, and the atexit function jumps to that thunk (no __declspec(dllimport)). In the library the
# linker takes MSS_auto_cleanup's object first and the other when resolving its reference, which gives the original's
# order; in one object the compiler would put the atexit function first. cmake/generate-openshc-sources.py leaves both
# files out of the exe's sources; the DLL builds them in.
set(MSSAUTO_SOURCES src/OpenSHC/Audio/mss/RegisterMilesAILShutdown.cpp src/OpenSHC/Audio/mss/AIL_shutdown_proxy.cpp)
add_library(mssauto ${MSSAUTO_SOURCES})
target_compile_definitions(mssauto PRIVATE OPEN_SHC_EXE)
target_precompile_headers(mssauto PRIVATE ${PCH_FILE})

# The libraries in the original's link order. It gives the order of the import descriptors (shfolder, wsock32, winmm,
# ddraw, dplayx, Visual C++ 2005's default libraries in its order, binkw32, mss32) and of the library code in front of
# the runtime's (the Microsoft Layer for Unicode, the import thunks of wsock32, ddraw and dplayx, pklib, the
# AIL_shutdown thunk, MSS_auto_cleanup). The original imports SHGetFolderPathW from shfolder.dll, so shfolder comes
# before shell32, which also exports it. The original links the Microsoft Layer for Unicode (unicows.lib) in front of
# the system libraries, as its documentation asks: it defines the __imp__ pointers of the 15 kernel32 and user32
# functions that the game and the runtime call and unicows.dll covers, so they are not imported but resolved on the
# first call, and its code comes first, right after the game's (src/OpenSHC/OS/RuntimeLibrary.cpp).
# CMake adds its own standard libraries behind these. All of them are in the list, so they change nothing.
target_link_libraries(OpenSHC.exe PRIVATE unicows shfolder wsock32 winmm ddraw dplayx pklib kernel32 user32 gdi32
    winspool comdlg32 advapi32 shell32 ole32 oleaut32 uuid binkw32 Mss32 mssauto)
# The language versions' originals align the thunks' pointers to 16 bytes (src/OpenSHC/OS/UnicowsPointerAlignment.asm)
if(OPENSHC_LANGUAGE)
    target_sources(OpenSHC.exe PRIVATE src/OpenSHC/OS/UnicowsPointerAlignment.asm)
endif()

# The dynamic initializers of the globals must run in the original's order, which only the link order gives
# (docs/wiki/initialization-order.md). The map file names the functions in the exe's initializer table, and
# cmake/check-init-order.py fails the build, and deletes the exe, when two of them run in the wrong order.
find_package(Python3 REQUIRED COMPONENTS Interpreter)
set(EXE_MAP "${CMAKE_BINARY_DIR}/EXE/OpenSHC.map")
target_link_options(OpenSHC.exe PRIVATE "/MAP:${EXE_MAP}")
add_custom_command(TARGET OpenSHC.exe POST_BUILD
    COMMAND "${Python3_EXECUTABLE}" "${CMAKE_SOURCE_DIR}/cmake/check-init-order.py"
        "${CMAKE_SOURCE_DIR}" "${EXE_MAP}" "$<TARGET_FILE:OpenSHC.exe>"
    VERBATIM)

# The globals lie in the original's address order: cmake/data-order.txt lists them for the linker's /ORDER option, which
# places sections of single symbols (the globals are __declspec(selectany) for this). Debug builds keep the linker's own
# order. OPENSHC_ORIGINAL_DATA_ORDER tells the code that neighbours in the original are neighbours here
# (MiniMapDefinedData.hpp). The generated data-order.cpp asks for every listed global with /include, because /OPT:REF
# drops the sections of globals no function refers to, and with them the initializers of those that have one.
if(CMAKE_BUILD_TYPE MATCHES "^(Release|RelWithDebInfo|MinSizeRel)$")
    target_compile_definitions(OpenSHC.exe PRIVATE OPENSHC_ORIGINAL_DATA_ORDER)
    openshc_layout_file(DATA_ORDER_FILE data-order.txt)
    target_link_options(OpenSHC.exe PRIVATE "/ORDER:@${DATA_ORDER_FILE}")
    set_property(TARGET OpenSHC.exe APPEND PROPERTY LINK_DEPENDS "${DATA_ORDER_FILE}")
    file_add_depends("${DATA_ORDER_FILE}")
    file(STRINGS "${DATA_ORDER_FILE}" DATA_ORDER REGEX "^[?].*@OpenSHC@@3")
    list(TRANSFORM DATA_ORDER REPLACE "^(.+)$" "#pragma comment(linker, \"/include:\\1\")")
    list(JOIN DATA_ORDER "\n" DATA_ORDER)
    file(CONFIGURE OUTPUT "${CMAKE_BINARY_DIR}/data-order.cpp" CONTENT
        "// Generated by CMakeLists.txt from ${DATA_ORDER_FILE}. Do not edit.\n@DATA_ORDER@\n" @ONLY)
    target_sources(OpenSHC.exe PRIVATE "${CMAKE_BINARY_DIR}/data-order.cpp")
    set_source_files_properties("${CMAKE_BINARY_DIR}/data-order.cpp" PROPERTIES SKIP_PRECOMPILE_HEADERS ON)

    # The runtime's security cookie lies where the original has it when the linker meets the runtime's symbols in the
    # original's order: cmake/link-symbol-order.txt names them, and /include asks for them first.
    # (a layout that met them in another order has a link-symbol-order.txt of its own)
    openshc_layout_file(LINK_SYMBOL_ORDER_FILE link-symbol-order.txt)
    file_add_depends("${LINK_SYMBOL_ORDER_FILE}")
    file(STRINGS "${LINK_SYMBOL_ORDER_FILE}" LINK_SYMBOL_ORDER REGEX "^([^#]|# behind _write)")
    # The symbols behind the line "# behind _write" are looked up behind UnusedImports.cpp's _chdir: OSAfterWrite.cpp
    # includes them (link-symbol-order-behind-write.inc), in front of its own
    list(FIND LINK_SYMBOL_ORDER "# behind _write" LINK_SYMBOL_ORDER_SPLIT)
    if(LINK_SYMBOL_ORDER_SPLIT GREATER -1)
        list(SUBLIST LINK_SYMBOL_ORDER ${LINK_SYMBOL_ORDER_SPLIT} -1 LINK_SYMBOL_ORDER_BEHIND_WRITE)
        list(SUBLIST LINK_SYMBOL_ORDER 0 ${LINK_SYMBOL_ORDER_SPLIT} LINK_SYMBOL_ORDER)
        list(REMOVE_AT LINK_SYMBOL_ORDER_BEHIND_WRITE 0)
        list(TRANSFORM LINK_SYMBOL_ORDER_BEHIND_WRITE REPLACE "^(.+)$" "#pragma comment(linker, \"/include:\\1\")")
        list(JOIN LINK_SYMBOL_ORDER_BEHIND_WRITE "\n" LINK_SYMBOL_ORDER_BEHIND_WRITE)
        file(CONFIGURE OUTPUT "${CMAKE_BINARY_DIR}/link-symbol-order-behind-write.inc" CONTENT
            "// Generated by CMakeLists.txt from ${LINK_SYMBOL_ORDER_FILE}. Do not edit.\n@LINK_SYMBOL_ORDER_BEHIND_WRITE@\n"
            @ONLY)
        set_source_files_properties(src/OpenSHC/OS/OSAfterWrite.cpp PROPERTIES
            COMPILE_DEFINITIONS OPENSHC_LINK_SYMBOLS_BEHIND_WRITE INCLUDE_DIRECTORIES "${CMAKE_BINARY_DIR}"
            OBJECT_DEPENDS "${CMAKE_BINARY_DIR}/link-symbol-order-behind-write.inc")
    endif()
    list(TRANSFORM LINK_SYMBOL_ORDER PREPEND "/include:")
    list(JOIN LINK_SYMBOL_ORDER "\n" LINK_SYMBOL_ORDER)
    file(CONFIGURE OUTPUT "${CMAKE_BINARY_DIR}/link-symbol-order.rsp" CONTENT "@LINK_SYMBOL_ORDER@\n" @ONLY)
    target_link_options(OpenSHC.exe PRIVATE "@${CMAKE_BINARY_DIR}/link-symbol-order.rsp")
    set_property(TARGET OpenSHC.exe APPEND PROPERTY LINK_DEPENDS "${CMAKE_BINARY_DIR}/link-symbol-order.rsp")
endif()

# Which of two identical functions the linker keeps when it folds them (ICF), and so where their code lies, depends on
# every function of the link: it sorts them with an unstable sort and keeps the first of equal ones.
# cmake/icf-padding.txt gives a number of unreferenced functions (/OPT:REF drops them again) that makes the linker keep
# the copies cmake/icf-order.txt asks for. cmake/check-icf-order.py checks those after the link and lists the wrong
# ones; its --search looks for a number that makes them all right. The number is the one for the Original preset, whose
# link is the original's; other options make other choices.
# The padding is written before OpenSHC.exe is created (see there), and linked last unless icf-padding.txt says where.
if(NOT ICF_PADDING_BEFORE)
    target_sources(OpenSHC.exe PRIVATE "${ICF_PADDING_SOURCE}")
endif()
set_source_files_properties("${ICF_PADDING_SOURCE}" PROPERTIES SKIP_PRECOMPILE_HEADERS ON)
openshc_layout_file(ICF_ORDER_FILE icf-order.txt)
set_property(TARGET OpenSHC.exe APPEND PROPERTY LINK_DEPENDS
    "${ICF_ORDER_FILE}" "${CMAKE_SOURCE_DIR}/cmake/check-icf-order.py")
if(CMAKE_BUILD_TYPE STREQUAL "Release" AND NOT OPENSHC_COMPATIBILITY)
    # The original has a checksum in its header.
    target_link_options(OpenSHC.exe PRIVATE "/RELEASE")
    add_custom_command(TARGET OpenSHC.exe POST_BUILD
        COMMAND "${Python3_EXECUTABLE}" "${CMAKE_SOURCE_DIR}/cmake/check-icf-order.py" ${OPENSHC_LAYOUT_OPTION}
            "${CMAKE_SOURCE_DIR}" "${EXE_MAP}"
        VERBATIM)
endif()

# The exe's resources. cmake/make-exe-resources.py writes src/resources/OpenSHC.ico as the icon group 101, which
# Explorer shows for the exe and WinMain gives the game window, into a .res file the linker takes as an object. The
# exe also needs the original's other resources: MouseState::loadAndSetCursor loads the static cursors 104, 105 and 114
# from its own module, and without them the game shows no cursor. So when the original executable is there, the script
# copies every resource of it but the icons and the manifest (cursors, dialogs, version info), and no game data is
# committed. The Original preset takes the original's icons as well, which gives it the original's .rsrc section.
find_package(Python3 REQUIRED COMPONENTS Interpreter)
set(EXE_ICON "${CMAKE_SOURCE_DIR}/src/resources/OpenSHC.ico")
set(EXE_RESOURCES "${CMAKE_BINARY_DIR}/exe-resources.res")
set(ORIGINAL_EXE "${CRUSADER_DIR}/${ORIGINAL_EXE_NAME}")
if(EXISTS "${ORIGINAL_EXE}")
    set(ORIGINAL_EXE_ARGUMENT "${ORIGINAL_EXE}")
else()
    set(ORIGINAL_EXE_ARGUMENT)
    message(WARNING "${ORIGINAL_EXE} not found: OpenSHC.exe is built without the original's resources (no cursor)")
endif()
if(EXISTS "${ORIGINAL_EXE}" AND CMAKE_BUILD_TYPE STREQUAL "Release" AND NOT OPENSHC_COMPATIBILITY)
    set(EXE_RESOURCES_ARGUMENTS --original "${ORIGINAL_EXE}")
else()
    set(EXE_RESOURCES_ARGUMENTS "${EXE_ICON}" ${ORIGINAL_EXE_ARGUMENT})
endif()
add_custom_command(OUTPUT "${EXE_RESOURCES}"
    COMMAND "${Python3_EXECUTABLE}" "${CMAKE_SOURCE_DIR}/cmake/make-exe-resources.py"
        "${EXE_RESOURCES}" ${EXE_RESOURCES_ARGUMENTS}
    DEPENDS "${CMAKE_SOURCE_DIR}/cmake/make-exe-resources.py" "${EXE_ICON}" ${ORIGINAL_EXE_ARGUMENT}
    COMMENT "Writing the resources of OpenSHC.exe"
    VERBATIM)
set_source_files_properties("${EXE_RESOURCES}" PROPERTIES EXTERNAL_OBJECT TRUE GENERATED TRUE)
target_sources(OpenSHC.exe PRIVATE "${EXE_RESOURCES}")

# Create custom target that writes OpenSHC.identical.exe next to the Original preset's exe: the same exe, but with the
# build date, tool list and checksum of the original's header, which makes it byte for byte the original executable.
# The target fails when it is not.
if(EXISTS "${ORIGINAL_EXE}" AND CMAKE_BUILD_TYPE STREQUAL "Release" AND NOT OPENSHC_COMPATIBILITY)
    add_custom_target(OpenSHC.exe.identical
        COMMAND "${Python3_EXECUTABLE}" "${CMAKE_SOURCE_DIR}/cmake/make-identical-exe.py" ${OPENSHC_LAYOUT_OPTION}
            "$<TARGET_FILE:OpenSHC.exe>" "${ORIGINAL_EXE}" "$<TARGET_FILE_DIR:OpenSHC.exe>/OpenSHC.identical.exe"
        VERBATIM)
    add_dependencies(OpenSHC.exe.identical OpenSHC.exe)
endif()



# Create custom target that prepares the exe for running from its build folder with the game folder as working
# directory (see .vscode/launch.json). The game reads its data relative to the working directory, and Windows finds
# binkw32.dll and Mss32.dll there too, so the exe is not copied into the game folder. It must not be: with UCP3
# installed, the game folder's binkw32.dll is UCP's loader and the original is binkw32_real.dll, so the exe would load
# UCP. The exe's own folder is searched first, so the original binkw32 is copied next to it in that case.
add_custom_target(OpenSHC.exe.debug)
add_dependencies(OpenSHC.exe.debug OpenSHC.exe)
file_add_depends("${CRUSADER_DIR}/binkw32_real.dll")
if(EXISTS "${CRUSADER_DIR}/binkw32_real.dll")
   target_file_copy_if_different(OpenSHC.exe.debug "${CRUSADER_DIR}/binkw32_real.dll" "$<TARGET_FILE_DIR:OpenSHC.exe>/binkw32.dll")
endif()



# Create the OpenSHC.dll target, should not require the game
add_library(OpenSHC.dll SHARED src/entry.cpp ${OPENSHC_SOURCES} ${MSSAUTO_SOURCES})
set_target_properties(OpenSHC.dll PROPERTIES OUTPUT_NAME ${OPEN_SHC_NAME})
set_target_properties(OpenSHC.dll PROPERTIES RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/DLL")
target_compile_definitions(OpenSHC.dll PRIVATE OPEN_SHC_DLL)
target_precompile_headers(OpenSHC.dll PRIVATE $<$<COMPILE_LANGUAGE:CXX>:${PCH_FILE}>)

# The DLL is a UCP module, so it alone uses the ucp3 and lua libraries
target_include_directories(OpenSHC.dll PRIVATE
    ${CMAKE_SOURCE_DIR}/dependencies/ucp3/include
    ${CMAKE_SOURCE_DIR}/dependencies/lua/include
)
target_link_directories(OpenSHC.dll PRIVATE
    ${CMAKE_SOURCE_DIR}/dependencies/ucp3/lib
    ${CMAKE_SOURCE_DIR}/dependencies/lua/lib
)
target_link_libraries(OpenSHC.dll PRIVATE ucp3 lua)

# The libraries the game's code needs, as the exe has them
target_link_libraries(OpenSHC.dll PRIVATE shfolder wsock32 winmm ddraw dplayx pklib kernel32 user32 gdi32 winspool
    comdlg32 advapi32 shell32 ole32 oleaut32 uuid binkw32 Mss32)

# Create custom target that deploys the DLL and the required UCP files to the modules folder
add_custom_target(OpenSHC.dll.deploy DEPENDS OpenSHC.dll)
set(OPEN_SHC_DLL_DEST "${CRUSADER_DIR}/ucp/modules/${OPEN_SHC_NAME}-${OPEN_SHC_VERSION}")

# Ensure the module folder exists
add_custom_command(TARGET OpenSHC.dll.deploy POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E make_directory "${OPEN_SHC_DLL_DEST}"
)

# Copy exe and pdb is possible
target_file_copy_if_different(OpenSHC.dll.deploy "$<TARGET_FILE:OpenSHC.dll>" "${OPEN_SHC_DLL_DEST}/$<TARGET_FILE_NAME:OpenSHC.dll>")
target_file_copy_if_different(OpenSHC.dll.deploy "$<TARGET_PDB_FILE:OpenSHC.dll>" "${OPEN_SHC_DLL_DEST}/$<TARGET_PDB_FILE_NAME:OpenSHC.dll>")

# Copy ucp definition files
file_dependent_read_list("${CMAKE_SOURCE_DIR}/cmake/ucp-definition.txt" UCP_DEFINITION)
foreach(FILE IN LISTS UCP_DEFINITION)
    get_filename_component(DIR "${FILE}" DIRECTORY)
    if (DIR)
        add_custom_command(TARGET OpenSHC.dll.deploy POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E make_directory "${OPEN_SHC_DLL_DEST}/${DIR}"
        )
    endif()
    target_file_copy_if_different(OpenSHC.dll.deploy "${CMAKE_SOURCE_DIR}/ucp/${FILE}" "${OPEN_SHC_DLL_DEST}/${FILE}")
endforeach()
