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

set(CMAKE_CXX_FLAGS "/W3 /EHsc /D \"WIN32\" /D \"_WINDOWS\"")
set(CMAKE_CXX_FLAGS_DEBUG "/Gm /Zi /Od /D \"_DEBUG\"")
# /Ob1: inline only what is declared inline or defined in a class. The original does not inline one game function into
# another, even where the two share a translation unit; /O2's default /Ob2 would.
set(CMAKE_CXX_FLAGS_RELEASE "/O2 /Ob1 /D \"NDEBUG\"")
set(CMAKE_CXX_FLAGS_RELWITHDEBINFO "/Zi /O2 /Ob1 /D \"NDEBUG\"")
set(CMAKE_CXX_FLAGS_MINSIZEREL "/Os /D \"NDEBUG\"")

set(CMAKE_EXE_LINKER_FLAGS "/machine:I386")
set(CMAKE_EXE_LINKER_FLAGS_DEBUG "/incremental:yes /debug")
set(CMAKE_EXE_LINKER_FLAGS_RELEASE "/incremental:no")
set(CMAKE_EXE_LINKER_FLAGS_RELWITHDEBINFO "/incremental:no /debug")
set(CMAKE_EXE_LINKER_FLAGS_MINSIZEREL "/incremental:no")

set(CMAKE_STATIC_LINKER_FLAGS "/machine:I386")

set(CMAKE_SHARED_LINKER_FLAGS "/machine:I386")
set(CMAKE_SHARED_LINKER_FLAGS_DEBUG "/incremental:yes /debug")
set(CMAKE_SHARED_LINKER_FLAGS_RELEASE "/incremental:no")
set(CMAKE_SHARED_LINKER_FLAGS_RELWITHDEBINFO "/incremental:no /debug")
set(CMAKE_SHARED_LINKER_FLAGS_MINSIZEREL "/incremental:no")

message(STATUS "CMAKE_C_FLAGS is ${CMAKE_C_FLAGS}")
message(STATUS "CMAKE_C_FLAGS_RELWITHDEBINFO is ${CMAKE_C_FLAGS_RELWITHDEBINFO}")
message(STATUS "CMAKE_CXX_FLAGS is ${CMAKE_CXX_FLAGS}")
message(STATUS "CMAKE_CXX_FLAGS_RELWITHDEBINFO is ${CMAKE_CXX_FLAGS_RELWITHDEBINFO}")

# Handled by path, but explicitly included to support IntelliSense
include_directories(${CMAKE_SOURCE_DIR}/MSVC1400-SP1/VC/include ${CMAKE_SOURCE_DIR}/MSVC1400-SP1/VC/PlatformSDK/Include)

# Handle Windows dependencies that need explicit linking
link_libraries(winmm ws2_32)

# Handle dependencies without source files
include_directories(${CMAKE_SOURCE_DIR}/dependencies/recreated/include)
link_directories(${CMAKE_SOURCE_DIR}/dependencies/recreated/lib)
link_libraries(binkw32 Mss32)

# Handle DirectDraw and DirectPlay
include_directories(${CMAKE_SOURCE_DIR}/dependencies/DXSDK_Aug2007/include)
link_directories(${CMAKE_SOURCE_DIR}/dependencies/DXSDK_Aug2007/lib)
link_libraries(ddraw dplayx)

# Handle pklib
file_dependent_read_list("${CMAKE_SOURCE_DIR}/cmake/pklib-sources.txt" PKLIB_SOURCES)
add_library(pklib ${PKLIB_SOURCES})
include_directories(${CMAKE_SOURCE_DIR}/dependencies/pklib)
link_libraries(pklib)

# Handle lua and ucp3 dynamic libs for DLL target
# TODO?: Would it make any sense at this stage to only add them to the dll?
include_directories(
    ${CMAKE_SOURCE_DIR}/dependencies/ucp3/include
    ${CMAKE_SOURCE_DIR}/dependencies/lua/include
)
link_directories(
    ${CMAKE_SOURCE_DIR}/dependencies/ucp3/lib
    ${CMAKE_SOURCE_DIR}/dependencies/lua/lib
)
link_libraries(
    ucp3
    lua
)


# Make src/ a valid include directory
include_directories(
    ${CMAKE_SOURCE_DIR}/src
)

# Include precomp header
set(PCH_FILE ${CMAKE_SOURCE_DIR}/src/precomp/pch.h)

# Include every openshc source file, or the local list instead
set(OPENSHC_SOURCES_FILE_LOCAL "${CMAKE_SOURCE_DIR}/cmake/openshc-sources.txt.local")
if(EXISTS "${OPENSHC_SOURCES_FILE_LOCAL}")
    message(STATUS "WARNING: Found and using openshc-sources.txt.local")
    file_dependent_read_list("${OPENSHC_SOURCES_FILE_LOCAL}" OPENSHC_SOURCES)
else()
    file(GLOB_RECURSE OPENSHC_SOURCES RELATIVE "${CMAKE_SOURCE_DIR}" CONFIGURE_DEPENDS
        "${CMAKE_SOURCE_DIR}/src/OpenSHC/*.cpp")
    file_add_depends("${OPENSHC_SOURCES_FILE_LOCAL}") # Add to notice if it comes into existence
endif()

# The original runs the dynamic initializers of its globals in address order, and later ones use what earlier ones
# set up: GameSynchronyState's constructor fills the face bitmaps that DAT_TextureRenderCoreObject's constructor
# allocates. Initializers run in link order, so the files under Global/Init, which define them, are linked in the order of their
# first SYNTHETIC marker (the dynamic initializer) instead of alphabetically. Files without one go last.
set(INIT_SOURCES_KEYED)
foreach(SOURCE ${OPENSHC_SOURCES})
    if(SOURCE MATCHES "^src/OpenSHC/Global/Init/")
        file_add_depends("${CMAKE_SOURCE_DIR}/${SOURCE}")
        file(STRINGS "${CMAKE_SOURCE_DIR}/${SOURCE}" INIT_MARKERS REGEX "^// SYNTHETIC: STRONGHOLDCRUSADER 0x")
        if(INIT_MARKERS)
            list(GET INIT_MARKERS 0 INIT_KEY)
            string(REGEX REPLACE "^.* 0x" "" INIT_KEY "${INIT_KEY}")
            string(TOUPPER "${INIT_KEY}" INIT_KEY)
        else()
            set(INIT_KEY "FFFFFFFF")
        endif()
        list(APPEND INIT_SOURCES_KEYED "${INIT_KEY}|${SOURCE}")
    endif()
endforeach()
if(INIT_SOURCES_KEYED)
    list(SORT INIT_SOURCES_KEYED)
    list(TRANSFORM INIT_SOURCES_KEYED REPLACE "^[^|]*\\|" "")
    # The sorted files take the place of the first of them, so the rest of the link order stays as it was.
    set(SOURCES_IN_ORDER)
    foreach(SOURCE ${OPENSHC_SOURCES})
        if(NOT SOURCE MATCHES "^src/OpenSHC/Global/Init/")
            list(APPEND SOURCES_IN_ORDER "${SOURCE}")
        elseif(INIT_SOURCES_KEYED)
            list(APPEND SOURCES_IN_ORDER ${INIT_SOURCES_KEYED})
            set(INIT_SOURCES_KEYED)
        endif()
    endforeach()
    set(OPENSHC_SOURCES ${SOURCES_IN_ORDER})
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
# members in the build, and the members leave the /GL list; the wrappers themselves are built without /GL.
# cmake/data-visibility.txt does the same for globals: a global's .cpp joins the unit of the functions listed under it.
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
    execute_process(
        COMMAND "${Python3_EXECUTABLE}" "${CMAKE_SOURCE_DIR}/cmake/function-visibility-units.py"
            "${CMAKE_SOURCE_DIR}" "${CMAKE_SOURCE_DIR}/cmake/function-visibility.txt"
            "${VISIBILITY_DIR}/sources.txt" "${VISIBILITY_DIR}" "${CMAKE_SOURCE_DIR}/cmake/data-visibility.txt"
        RESULT_VARIABLE VISIBILITY_RESULT
    )
    if(NOT VISIBILITY_RESULT EQUAL 0)
        message(FATAL_ERROR "cmake/function-visibility-units.py failed")
    endif()
    include("${VISIBILITY_DIR}/units.cmake")
    # HEADER_INLINE (src/precomp/CompileMacros.h) is `inline` only when the units are built.
    add_compile_definitions(OPENSHC_FUNCTION_VISIBILITY_UNITS)
    if(OPENSHC_VISIBILITY_MEMBER_FILES)
        list(REMOVE_ITEM OPENSHC_SOURCES ${OPENSHC_VISIBILITY_MEMBER_FILES})
        list(REMOVE_ITEM COMPILER_FLAG_GL_FILES ${OPENSHC_VISIBILITY_MEMBER_FILES})
    endif()
    list(APPEND OPENSHC_SOURCES ${OPENSHC_VISIBILITY_UNIT_FILES})
    # A wrapper of a large unit can exceed the 65,279 sections of a COFF object (C1128); /bigobj only changes the
    # object file format, not the code.
    if(OPENSHC_VISIBILITY_UNIT_FILES)
        set_source_files_properties(${OPENSHC_VISIBILITY_UNIT_FILES} PROPERTIES COMPILE_OPTIONS /bigobj)
    endif()
endif()

if(COMPILER_FLAG_GL_FILES)
    set_source_files_properties(${COMPILER_FLAG_GL_FILES} PROPERTIES COMPILE_OPTIONS /GL)
endif()



# Create the OpenSHC.exe target, should not require the game
add_executable(OpenSHC.exe WIN32 src/entry.cpp ${OPENSHC_SOURCES})
set_target_properties(OpenSHC.exe PROPERTIES OUTPUT_NAME ${OPEN_SHC_NAME})
set_target_properties(OpenSHC.exe PROPERTIES RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/EXE")
target_compile_definitions(OpenSHC.exe PRIVATE OPEN_SHC_EXE)
target_precompile_headers(OpenSHC.exe PRIVATE $<$<COMPILE_LANGUAGE:CXX>:${PCH_FILE}>)

# The exe's resources. cmake/make-exe-resources.py writes src/resources/OpenSHC.ico as the icon group 101, which
# Explorer shows for the exe and WinMain gives the game window, into a .res file the linker takes as an object. The
# exe also needs the original's other resources: MouseState::loadAndSetCursor loads the static cursors 104, 105 and 114
# from its own module, and without them the game shows no cursor. So when the original executable is there, the script
# copies every resource of it but the icons and the manifest (cursors, dialogs, version info), and no game data is
# committed.
find_package(Python3 REQUIRED COMPONENTS Interpreter)
set(EXE_ICON "${CMAKE_SOURCE_DIR}/src/resources/OpenSHC.ico")
set(EXE_RESOURCES "${CMAKE_BINARY_DIR}/exe-resources.res")
set(ORIGINAL_EXE "${CRUSADER_DIR}/Stronghold Crusader.exe")
if(EXISTS "${ORIGINAL_EXE}")
    set(ORIGINAL_EXE_ARGUMENT "${ORIGINAL_EXE}")
else()
    set(ORIGINAL_EXE_ARGUMENT)
    message(WARNING "${ORIGINAL_EXE} not found: OpenSHC.exe is built without the original's resources (no cursor)")
endif()
add_custom_command(OUTPUT "${EXE_RESOURCES}"
    COMMAND "${Python3_EXECUTABLE}" "${CMAKE_SOURCE_DIR}/cmake/make-exe-resources.py"
        "${EXE_RESOURCES}" "${EXE_ICON}" ${ORIGINAL_EXE_ARGUMENT}
    DEPENDS "${CMAKE_SOURCE_DIR}/cmake/make-exe-resources.py" "${EXE_ICON}" ${ORIGINAL_EXE_ARGUMENT}
    COMMENT "Writing the resources of OpenSHC.exe"
    VERBATIM)
set_source_files_properties("${EXE_RESOURCES}" PROPERTIES EXTERNAL_OBJECT TRUE GENERATED TRUE)
target_sources(OpenSHC.exe PRIVATE "${EXE_RESOURCES}")



# Create custom target that pulls in the required dependencies to run the exe
# NOTE: There seems to be an issue with our naming here, causing the depends to look for "OpenSHC.exe.exe" instead
add_custom_target(OpenSHC.exe.runnable DEPENDS OpenSHC.exe.exe)

# Checks if a binkw32_real is present and uses this instead
file_add_depends("${CRUSADER_DIR}/binkw32_real.dll")
if(EXISTS "${CRUSADER_DIR}/binkw32_real.dll")
   target_file_copy_if_different(OpenSHC.exe.runnable "${CRUSADER_DIR}/binkw32_real.dll" "$<TARGET_FILE_DIR:OpenSHC.exe>/binkw32.dll")
else()
   target_file_copy_if_different(OpenSHC.exe.runnable "${CRUSADER_DIR}/binkw32.dll" "$<TARGET_FILE_DIR:OpenSHC.exe>/binkw32.dll")
endif()
target_file_copy_if_different(OpenSHC.exe.runnable "${CRUSADER_DIR}/Mss32.dll" "$<TARGET_FILE_DIR:OpenSHC.exe>/Mss32.dll")

# shfolder is a normal windows lib, however, the game needs to work with the games version, so we still copy it
# it should be checked later if the compiler emits a shfolder.dll on its own or if it statically links, which we do not want
target_file_copy_if_different(OpenSHC.exe.runnable "${CRUSADER_DIR}/shfolder.dll" "$<TARGET_FILE_DIR:OpenSHC.exe>/shfolder.dll")



# Create the OpenSHC.dll target, should not require the game
add_library(OpenSHC.dll SHARED src/entry.cpp ${OPENSHC_SOURCES})
set_target_properties(OpenSHC.dll PROPERTIES OUTPUT_NAME ${OPEN_SHC_NAME})
set_target_properties(OpenSHC.dll PROPERTIES RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/DLL")
target_compile_definitions(OpenSHC.dll PRIVATE OPEN_SHC_DLL)
target_precompile_headers(OpenSHC.dll PRIVATE $<$<COMPILE_LANGUAGE:CXX>:${PCH_FILE}>)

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
