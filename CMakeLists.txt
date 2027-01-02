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
# The two Russian versions were linked without that update, with SP1's own runtime: OPENSHC_RUNTIME SP1 puts its folder
# first on the library path. Every other version uses the default.
set(OPENSHC_RUNTIME "" CACHE STRING "The static runtime: empty for KB2538218's, SP1 for SP1's own")
set_property(CACHE OPENSHC_RUNTIME PROPERTY STRINGS "" SP1)
if(OPENSHC_RUNTIME STREQUAL "SP1")
    link_directories(BEFORE ${CMAKE_SOURCE_DIR}/MSVC1400-SP1/VC/lib/sp1)
elseif(OPENSHC_RUNTIME)
    message(FATAL_ERROR "OPENSHC_RUNTIME: ${OPENSHC_RUNTIME} is not a runtime of the toolchain")
endif()

set(CMAKE_CXX_FLAGS "/W3 /EHsc /D \"WIN32\" /D \"_WINDOWS\"")
set(CMAKE_CXX_FLAGS_DEBUG "/Gm /Zi /Od /D \"_DEBUG\"")
# /Ob1, not the /Ob2 of /O2: the original does not inline one game function into another
set(CMAKE_CXX_FLAGS_RELEASE "/O2 /Ob1 /D \"NDEBUG\"")
set(CMAKE_CXX_FLAGS_RELWITHDEBINFO "/Zi /O2 /Ob1 /D \"NDEBUG\"")
set(CMAKE_CXX_FLAGS_MINSIZEREL "/Os /D \"NDEBUG\"")

# The original was linked with the linker's defaults: unused functions dropped, identical ones folded. /debug switches the
# dropping off and /OPT:REF on again. Do not add /OPT:ICF, it folds more than the default. /debug also moves the data, so
# only the Original preset has the original's addresses; RelWithDebInfo has the pdb that reccmp needs.
set(CMAKE_EXE_LINKER_FLAGS "/machine:I386")
# Not incremental: link.exe 8.00.50727.762 ends an incremental link with LNK1000 (its .ilk file stops at 128 MiB)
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

# Handle dependencies without source files
include_directories(${CMAKE_SOURCE_DIR}/dependencies/recreated/include)
link_directories(${CMAKE_SOURCE_DIR}/dependencies/recreated/lib)

# Handle DirectDraw and DirectPlay
include_directories(${CMAKE_SOURCE_DIR}/dependencies/DXSDK_Aug2007/include)
link_directories(${CMAKE_SOURCE_DIR}/dependencies/DXSDK_Aug2007/lib)

# Handle pklib: prebuilt with Visual C++ 2.0 (dependencies/recreated/README.md). An imported target names the file by
# its path, so a pklib.lib that an earlier build left in the build folder is not linked instead.
add_library(pklib STATIC IMPORTED)
set_target_properties(pklib PROPERTIES IMPORTED_LOCATION ${CMAKE_SOURCE_DIR}/dependencies/recreated/lib/pklib.lib)
include_directories(${CMAKE_SOURCE_DIR}/dependencies/pklib)

# Make src/ a valid include directory
include_directories(
    ${CMAKE_SOURCE_DIR}/src
)

# Include precomp header
set(PCH_FILE ${CMAKE_SOURCE_DIR}/src/precomp/pch.h)

# Stronghold Crusader Extreme (docs/wiki/extreme.md); code that differs is in #ifdef OPENSHC_EXTREME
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
# The list is in link order, which is the original's address order (docs/wiki/initialization-order.md); cmake/generate-openshc-sources.py
# writes it, and with --extreme or --layout those of the other layouts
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

# Set per file compiler flags: /GL shows a caller the callees in other files, if both have it
file_dependent_read_list("${CMAKE_SOURCE_DIR}/cmake/compiler-flags-gl.txt" COMPILER_FLAG_GL_FILES)

# Release builds compile functions that must see each other's bodies in one translation unit, through generated wrapper
# files (cmake/function-visibility-units.py; the .txt files below explain themselves). Debug builds keep one file per
# function, so breakpoints and edits stay on the functions' own files.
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
    # Large units exceed the section limit of an object file (C1128). /bigobj does not change the code.
    if(OPENSHC_VISIBILITY_UNIT_FILES)
        set_source_files_properties(${OPENSHC_VISIBILITY_UNIT_FILES} PROPERTIES COMPILE_OPTIONS /bigobj)
    endif()
    # Units the original compiled without the precompiled header (cmake/unit-order.txt); they include pch.h themselves
    if(OPENSHC_VISIBILITY_UNITS_WITHOUT_PCH)
        set_source_files_properties(${OPENSHC_VISIBILITY_UNITS_WITHOUT_PCH} PROPERTIES SKIP_PRECOMPILE_HEADERS ON)
    endif()
endif()

if(COMPILER_FLAG_GL_FILES)
    set_source_files_properties(${COMPILER_FLAG_GL_FILES} PROPERTIES COMPILE_OPTIONS /GL)
endif()

# Changes that are not in the original but let the game run on current Windows. Off where the build is compared with the
# original: in RelWithDebInfo (reccmp) and in the Original preset.
if(CMAKE_BUILD_TYPE STREQUAL "RelWithDebInfo")
    set(OPENSHC_COMPATIBILITY_DEFAULT OFF)
else()
    set(OPENSHC_COMPATIBILITY_DEFAULT ON)
endif()
option(OPENSHC_COMPATIBILITY "Build the changes that let the game run on current Windows" ${OPENSHC_COMPATIBILITY_DEFAULT})
if(OPENSHC_COMPATIBILITY)
    add_compile_definitions(OPENSHC_COMPATIBILITY)
elseif(CMAKE_BUILD_TYPE STREQUAL "Release")
    # The Original preset: extra code and data for the original's layout (docs/wiki/import-order.md, CompileMacros.h)
    add_compile_definitions(OPENSHC_ORIGINAL_LAYOUT)
endif()

# The unit limit (docs/wiki/unit-limit.md); src/precomp/CompileMacros.h derives the other counts from it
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

# The unused functions of icf-padding.txt (see below at icf-order.txt) can go anywhere in the link: a `before SOURCE`
# line behind a number puts them in front of that source, which moves the functions in the linker's sort as well.
# Several numbers give an object each.
find_package(Python3 REQUIRED COMPONENTS Interpreter)
openshc_layout_file(ICF_PADDING_FILE icf-padding.txt)
file_add_depends("${ICF_PADDING_FILE}")
file(STRINGS "${ICF_PADDING_FILE}" ICF_PADDING_LINES REGEX "^([0-9]+$|before )")
set(OPENSHC_EXE_SOURCES ${OPENSHC_SOURCES})
set(ICF_PADDING_SOURCES)
set(ICF_PADDING_LAST)
set(ICF_PADDING_FIRST 0)
foreach(ICF_PADDING_LINE IN LISTS ICF_PADDING_LINES)
    if(ICF_PADDING_LINE MATCHES "^before +(.*)$")
        set(ICF_PADDING_BEFORE "${CMAKE_MATCH_1}")
        list(FIND OPENSHC_EXE_SOURCES "${ICF_PADDING_BEFORE}" ICF_PADDING_INDEX)
        if(ICF_PADDING_INDEX EQUAL -1)
            message(FATAL_ERROR "icf-padding.txt: ${ICF_PADDING_BEFORE} is not a source of OpenSHC.exe of its own")
        endif()
        list(INSERT OPENSHC_EXE_SOURCES ${ICF_PADDING_INDEX} "${ICF_PADDING_SOURCE}")
        list(REMOVE_ITEM ICF_PADDING_LAST "${ICF_PADDING_SOURCE}")
    else()
        list(LENGTH ICF_PADDING_SOURCES ICF_PADDING_INDEX)
        if(ICF_PADDING_INDEX EQUAL 0)
            set(ICF_PADDING_SOURCE "${CMAKE_BINARY_DIR}/icf-padding.cpp")
        else()
            set(ICF_PADDING_SOURCE "${CMAKE_BINARY_DIR}/icf-padding-${ICF_PADDING_INDEX}.cpp")
        endif()
        execute_process(COMMAND "${Python3_EXECUTABLE}" "${CMAKE_SOURCE_DIR}/cmake/check-icf-order.py" --write-source
            "${ICF_PADDING_SOURCE}" "${ICF_PADDING_LINE}" "${ICF_PADDING_FIRST}")
        math(EXPR ICF_PADDING_FIRST "${ICF_PADDING_FIRST} + ${ICF_PADDING_LINE}")
        list(APPEND ICF_PADDING_SOURCES "${ICF_PADDING_SOURCE}")
        list(APPEND ICF_PADDING_LAST "${ICF_PADDING_SOURCE}")
    endif()
endforeach()

# Create the OpenSHC.exe target, should not require the game
add_executable(OpenSHC.exe WIN32 src/entry.cpp ${OPENSHC_EXE_SOURCES})
set_target_properties(OpenSHC.exe PROPERTIES OUTPUT_NAME ${OPEN_SHC_NAME})
set_target_properties(OpenSHC.exe PROPERTIES RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/EXE")
target_compile_definitions(OpenSHC.exe PRIVATE OPEN_SHC_EXE)
target_precompile_headers(OpenSHC.exe PRIVATE $<$<COMPILE_LANGUAGE:CXX>:${PCH_FILE}>)

# Two functions the original takes from mss32.lib. As a library of their own, the linker places them where the original
# has them; the DLL builds them in.
set(MSSAUTO_SOURCES src/OpenSHC/Audio/mss/RegisterMilesAILShutdown.cpp src/OpenSHC/Audio/mss/AIL_shutdown_proxy.cpp)
add_library(mssauto ${MSSAUTO_SOURCES})
target_compile_definitions(mssauto PRIVATE OPEN_SHC_EXE)
target_precompile_headers(mssauto PRIVATE ${PCH_FILE})

# The libraries in the original's link order, which gives the order of the imports and of the library code. shfolder comes
# before shell32, because both export SHGetFolderPathW and the original imports it from shfolder. unicows comes before the
# system libraries, as its documentation asks. CMake's own standard libraries are all in the list, so they change nothing.
target_link_libraries(OpenSHC.exe PRIVATE unicows shfolder wsock32 winmm ddraw dplayx pklib kernel32 user32 gdi32
    winspool comdlg32 advapi32 shell32 ole32 oleaut32 uuid binkw32 Mss32 mssauto)
# The language versions' originals align the thunks' pointers to 16 bytes (src/OpenSHC/OS/UnicowsPointerAlignment.asm)
if(OPENSHC_LANGUAGE)
    target_sources(OpenSHC.exe PRIVATE src/OpenSHC/OS/UnicowsPointerAlignment.asm)
endif()

# The globals must be initialized in the original's order (docs/wiki/initialization-order.md): this fails the build, and
# deletes the exe, when two of them are not.
find_package(Python3 REQUIRED COMPONENTS Interpreter)
set(EXE_MAP "${CMAKE_BINARY_DIR}/EXE/OpenSHC.map")
target_link_options(OpenSHC.exe PRIVATE "/MAP:${EXE_MAP}")
add_custom_command(TARGET OpenSHC.exe POST_BUILD
    COMMAND "${Python3_EXECUTABLE}" "${CMAKE_SOURCE_DIR}/cmake/check-init-order.py"
        "${CMAKE_SOURCE_DIR}" "${EXE_MAP}" "$<TARGET_FILE:OpenSHC.exe>"
    VERBATIM)

# Put the globals in the original's address order (cmake/data-order.txt; Debug builds keep the linker's order).
# /OPT:REF would drop globals that no function uses, so the generated data-order.cpp asks for each with /include.
if(CMAKE_BUILD_TYPE MATCHES "^(Release|RelWithDebInfo|MinSizeRel)$")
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

    # Ask for the runtime's symbols in the original's order (the layout's link-symbol-order.txt): it places the security
    # cookie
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

# Which of two identical functions the linker keeps depends on the number of functions. icf-padding.txt has a number of
# unused ones to add that makes it keep the same ones as the original, in the Original preset; the check after the link
# is cmake/check-icf-order.py. The padding is written before OpenSHC.exe is created (see there), and linked last unless
# icf-padding.txt says where.
target_sources(OpenSHC.exe PRIVATE ${ICF_PADDING_LAST})
set_source_files_properties(${ICF_PADDING_SOURCES} PROPERTIES SKIP_PRECOMPILE_HEADERS ON)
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

# The exe's resources: our icon, and the cursors, dialogs and version info of the original executable, if it is there
# (without them the game shows no cursor). The Original preset takes the original's icons as well.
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

# Create custom target that writes OpenSHC.identical.exe: the Original preset's exe with the build date, tool list and
# checksum of the original's header. It fails when the result is not byte for byte the original.
if(EXISTS "${ORIGINAL_EXE}" AND CMAKE_BUILD_TYPE STREQUAL "Release" AND NOT OPENSHC_COMPATIBILITY)
    add_custom_target(OpenSHC.exe.identical
        COMMAND "${Python3_EXECUTABLE}" "${CMAKE_SOURCE_DIR}/cmake/make-identical-exe.py" ${OPENSHC_LAYOUT_OPTION}
            "$<TARGET_FILE:OpenSHC.exe>" "${ORIGINAL_EXE}" "$<TARGET_FILE_DIR:OpenSHC.exe>/OpenSHC.identical.exe"
        VERBATIM)
    add_dependencies(OpenSHC.exe.identical OpenSHC.exe)
endif()



# Create custom target that prepares the exe for running from its build folder, with the game folder as working directory
# (.vscode/launch.json). Do not copy the exe into the game folder: with UCP3 installed, the binkw32.dll there is UCP's
# loader. In that case the original binkw32 is copied next to the exe, where Windows looks first.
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
