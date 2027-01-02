#ifndef COMPILE_MACROS
#define COMPILE_MACROS

// fail if none or both are defined
#if !defined(OPEN_SHC_DLL) && !defined(OPEN_SHC_EXE)
#error "Either OPEN_SHC_DLL or OPEN_SHC_EXE must be defined!"
#elif defined(OPEN_SHC_DLL) && defined(OPEN_SHC_EXE)
#error "Only one of OPEN_SHC_DLL or OPEN_SHC_EXE can be defined!"
#endif

// The definition of a header function of cmake/function-visibility.txt: one the original defined in a header. Release
// builds #include its .cpp into every unit that sees it, so it must be `inline` there. Without the units (Debug
// builds) every .cpp is its own translation unit, an `inline` body that no function of its own file uses is never
// emitted, and the callers would not link; the .cpp then gives an ordinary definition.
#ifdef OPENSHC_FUNCTION_VISIBILITY_UNITS
#define HEADER_INLINE inline
#else
#define HEADER_INLINE
#endif

// The section for constants that nothing reads and the original does not have, but the compiler emits. In the Original
// preset the linker drops them: it takes no section named .debug into the exe. With /DEBUG that name gives an exe
// mt.exe cannot add the manifest to, so in other builds they go to the end of .rdata, where they move nothing.
#ifdef OPENSHC_ORIGINAL_LAYOUT
#define UNUSED_CONSTANTS_SECTION ".debug$z"
#else
#define UNUSED_CONSTANTS_SECTION ".edata$z"
#endif

// The language versions (docs/wiki/versions.md) are built with UNICODE: their text is wide, and the source wrote the
// runtime's string functions by the generic names of <tchar.h>. These are those names, as macros here for the reason
// below; without UNICODE they are the functions the English versions call.
#ifndef _INC_TCHAR
#ifdef UNICODE
#define _tcscpy wcscpy
#define _tcsncpy wcsncpy
#define _tcslen wcslen
#define _tcscat wcscat
#define _tcscmp wcscmp
#define _ttoi _wtoi
#define _tcsicmp OpenSHC::OS::__wcsicmp
// the old name: OLDNAMES.lib takes it to _wcsnicmp, so the runtime's object comes behind the unicows thunks
#define _tcsnicmp wcsnicmp
#define _tfopen OpenSHC::OS::_wfopen
#define _topen OpenSHC::OS::_ucrt_wopen
// the language versions print with the game's own function around vswprintf, which the English ones have as well
#define _stprintf OpenSHC::Global::PrintToDestination
#else
#define _tcscpy strcpy
#define _tcsncpy strncpy
#define _tcslen strlen
#define _tcscat strcat
#define _tcscmp strcmp
#define _ttoi atoi
#define _tcsicmp OpenSHC::OS::__stricmp
#define _tcsnicmp OpenSHC::OS::__strnicmp
#define _tfopen OpenSHC::OS::_fopen
#define _topen OpenSHC::OS::_ucrt_open
#define _stprintf OpenSHC::OS::_sprintf
#endif
#endif

// The character set of the Windows fonts the language versions write their text with
#if defined(OPENSHC_LANGUAGE_CHINESE)
#define OPENSHC_FONT_CHARSET GB2312_CHARSET
#elif defined(OPENSHC_LANGUAGE_JAPANESE)
#define OPENSHC_FONT_CHARSET SHIFTJIS_CHARSET
#elif defined(OPENSHC_LANGUAGE_RUSSIAN)
#define OPENSHC_FONT_CHARSET DEFAULT_CHARSET
#else // Ukrainian and the English versions
#define OPENSHC_FONT_CHARSET OEM_CHARSET
#endif

// The Windows fonts the language versions write the font sizes 15 to 19 with (TextManager::fontSizeClassArray):
// the face, and per size the height and how far the text moves down
#if defined(OPENSHC_LANGUAGE_CHINESE)
#define OPENSHC_FONT_FACE S_MICROSOFT_YAHEI_005A6A34
#define OPENSHC_FONT_HEIGHT_15 59
#define OPENSHC_FONT_Y_OFFSET_15 -14
#define OPENSHC_FONT_HEIGHT_16 41
#define OPENSHC_FONT_Y_OFFSET_16 -7
#define OPENSHC_FONT_HEIGHT_17 34
#define OPENSHC_FONT_Y_OFFSET_17 -5
#define OPENSHC_FONT_HEIGHT_18 24
#define OPENSHC_FONT_Y_OFFSET_18 -6
#define OPENSHC_FONT_HEIGHT_19 21
#define OPENSHC_FONT_Y_OFFSET_19 -6
#elif defined(OPENSHC_LANGUAGE_JAPANESE)
#define OPENSHC_FONT_FACE S_MEIRYO_UI_005A6A34
#define OPENSHC_FONT_HEIGHT_15 55
#define OPENSHC_FONT_Y_OFFSET_15 -12
#define OPENSHC_FONT_HEIGHT_16 37
#define OPENSHC_FONT_Y_OFFSET_16 -7
#define OPENSHC_FONT_HEIGHT_17 30
#define OPENSHC_FONT_Y_OFFSET_17 -5
#define OPENSHC_FONT_HEIGHT_18 20
#define OPENSHC_FONT_Y_OFFSET_18 -3
#define OPENSHC_FONT_HEIGHT_19 17
#define OPENSHC_FONT_Y_OFFSET_19 -5
#elif defined(OPENSHC_LANGUAGE_RUSSIAN)
#define OPENSHC_FONT_FACE S_TREBUCHET_MS_005A6A24
#define OPENSHC_FONT_HEIGHT_15 55
#define OPENSHC_FONT_Y_OFFSET_15 -12
#define OPENSHC_FONT_HEIGHT_16 34
#define OPENSHC_FONT_Y_OFFSET_16 -6
#define OPENSHC_FONT_HEIGHT_17 26
#define OPENSHC_FONT_Y_OFFSET_17 -4
#define OPENSHC_FONT_HEIGHT_18 22
#define OPENSHC_FONT_Y_OFFSET_18 -5
#define OPENSHC_FONT_HEIGHT_19 19
#define OPENSHC_FONT_Y_OFFSET_19 -4
#elif defined(OPENSHC_LANGUAGE_UKRAINIAN)
#define OPENSHC_FONT_FACE S_ARIAL_UNICODE_MS_005A6A24
#define OPENSHC_FONT_HEIGHT_15 40
#define OPENSHC_FONT_Y_OFFSET_15 -12
#define OPENSHC_FONT_HEIGHT_16 34
#define OPENSHC_FONT_Y_OFFSET_16 -6
#define OPENSHC_FONT_HEIGHT_17 24
#define OPENSHC_FONT_Y_OFFSET_17 -4
#define OPENSHC_FONT_HEIGHT_18 20
#define OPENSHC_FONT_Y_OFFSET_18 -2
#define OPENSHC_FONT_HEIGHT_19 17
#define OPENSHC_FONT_Y_OFFSET_19 -5
#endif

// The bytes of a number of characters, and the characters in a number of bytes, of the build's text. Without
// UNICODE they are the number itself: every constant a source writes is a symbol of the compiler, and a new one
// renumbers the symbols behind it, which decides the operand order of later code (an English build would differ).
#ifdef UNICODE
#define TCHAR_BYTES(count) ((count) * sizeof(TCHAR))
#define TCHAR_COUNT(bytes) ((bytes) / sizeof(TCHAR))
#else
#define TCHAR_BYTES(count) (count)
#define TCHAR_COUNT(bytes) (bytes)
#endif

// The std::string of the build's text; std::basic_string<TCHAR> is the same type but not the same symbols (above)
#ifdef UNICODE
#define TSTRING std::wstring
#else
#define TSTRING std::string
#endif

// Empties a string of the build's text: the language versions copy an empty string into it, the English ones store
// the terminator
#ifdef UNICODE
#define TCHAR_CLEAR(text) _tcscpy(text, TEXT(""))
#else
#define TCHAR_CLEAR(text) ((text)[0] = '\0')
#endif

// The language versions save the skirmish statistics with narrow names, and load the wide ones from them when a
// saved game leaves this marker in the first player's gold
#define OPENSHC_NO_WIDE_RESULTS_MARKER (-12345678)

// The font size 18 of some texts (the Greatest Lord screen, the market prices), a size larger in the language
// versions
#ifdef OPENSHC_LOCALIZED
#define OPENSHC_LARGER_TEXT_FONT_SIZE 19
#else
#define OPENSHC_LARGER_TEXT_FONT_SIZE 18
#endif

// The characters of the buffers most file names are built in
#ifdef UNICODE
#define OPENSHC_FILE_NAME_BUFFER_LENGTH 1006
#else
#define OPENSHC_FILE_NAME_BUFFER_LENGTH 1008
#endif

// The characters of the buffers a year is written in for the scenario editor's events
#ifdef UNICODE
#define OPENSHC_YEAR_TEXT_LENGTH 10
#else
#define OPENSHC_YEAR_TEXT_LENGTH 12
#endif

// The version skmasters2.dat (the skirmish trail's best results) is written with and expected in; the language
// versions made theirs incompatible
#ifdef UNICODE
#define OPENSHC_SKMASTERS2_VERSION 3.01f
#else
#define OPENSHC_SKMASTERS2_VERSION 3.0
#endif

// The longest map description: the characters of GameCore::temporaryTextBufferOfSize1000 without the terminator
#ifdef UNICODE
#define OPENSHC_MAP_DESCRIPTION_MAX_LENGTH 499
#else
#define OPENSHC_MAP_DESCRIPTION_MAX_LENGTH 999
#endif

// The text of TEXT_SKIRMISH_MISC that the lobby's second extreme mode option announces itself with
#ifdef UNICODE
#define OPENSHC_EXTREME_MODE_2_TEXT 13
#else
#define OPENSHC_EXTREME_MODE_2_TEXT 14
#endif

// The font size of the construction menu's tooltips: the Chinese and Japanese versions write them one size larger
#ifdef OPENSHC_CJK
#define OPENSHC_TOOLTIP_FONT_SIZE 18
#else
#define OPENSHC_TOOLTIP_FONT_SIZE 17
#endif

// The in-game chat: the box above and below a line's y, and the step between lines, taller in the language
// versions
#ifdef OPENSHC_LOCALIZED
#define OPENSHC_CHAT_BOX_ABOVE 2
#define OPENSHC_CHAT_BOX_BELOW 11
#define OPENSHC_CHAT_LINE_STEP 16
#else
#define OPENSHC_CHAT_BOX_ABOVE 4
#define OPENSHC_CHAT_BOX_BELOW 9
#define OPENSHC_CHAT_LINE_STEP 14
#endif

// The scenario editor's value text ("%d"): 10 wide characters in the language versions, 12 bytes in the English
#ifdef UNICODE
#define OPENSHC_EDITOR_VALUE_TEXT_LENGTH 10
#else
#define OPENSHC_EDITOR_VALUE_TEXT_LENGTH 12
#endif

// The text of the network session buttons: its font size and its distance below the button's top, larger in the
// CJK versions
#ifdef OPENSHC_CJK
#define OPENSHC_BUTTON_FONT_SIZE 18
#define OPENSHC_BUTTON_TEXT_Y 8
#else
#define OPENSHC_BUTTON_FONT_SIZE 17
#define OPENSHC_BUTTON_TEXT_Y 6
#endif

// The unit limit, and everything derived from it: see docs/wiki/unit-limit.md.
//
// These are macros, not enumerators, and they are here rather than in a header of their own, on purpose. Every
// enumerator or typedef a translation unit declares moves the numbers MSVC gives the symbols after it, and those
// numbers reach its register allocator (see "The TU symbol count decides some register choices" in
// tools/compiler-internals/msvc-backend.md). A #define declares nothing, but a header file a translation unit did not
// open before changes code as well, so the macros live in this header, which every translation unit already has
// through the precompiled header.

// Stronghold Crusader Extreme raised the unit limit to 10000 and kept the tribes and the noticed enemies
// (CMakePresets.json), doubled the entities, and sized the rest its own way: the packets of the original, which the
// hashes shared after a desync no longer fit in, the original's 18 parts of the desync check, each larger by its share
// of the enemies' unique IDs, and the original's buffer for maps and saves.
#ifdef OPENSHC_EXTREME
#define OPENSHC_MAX_ENTITIES 6000
#define OPENSHC_COMMAND_BUFFER_SIZE 61000
#define OPENSHC_MAP_AND_TIME_SYNC_PART_BYTES 29566
#define OPENSHC_FILE_BUFFER_SIZE 6000000
#endif

// The unit slots. The original has 2500, slot 0 unused; CMakeLists.txt sets it from the OPENSHC_MAX_UNITS option.
#ifndef OPENSHC_MAX_UNITS
#define OPENSHC_MAX_UNITS 2500
#endif
#define OPENSHC_MAX_UNITS_ORIGINAL 2500

// The tribes, the groups the units move and fight in. The original has one per two unit slots, 1250.
#ifndef OPENSHC_MAX_TRIBES
#define OPENSHC_MAX_TRIBES (OPENSHC_MAX_UNITS / 2)
#endif
#define OPENSHC_MAX_TRIBES_ORIGINAL 1250

// The enemy units a player notices: recomputeTroopValuesForPlayer lists them, and the units look for a target among
// them. Once the list is full, further enemies replace random entries. The original lists 2500, one per unit slot.
#ifndef OPENSHC_MAX_NOTICED_ENEMIES
#define OPENSHC_MAX_NOTICED_ENEMIES OPENSHC_MAX_UNITS
#endif
#define OPENSHC_MAX_NOTICED_ENEMIES_ORIGINAL 2500
// The map and time state keeps the unique ID of each noticed enemy in a list of one entry per unit slot, which has to
// hold the noticed enemies as well. Crusader Extreme notices 2500 enemies but has an entry for each of its 10000 units.
#define OPENSHC_NOTICED_ENEMY_UID_SLOTS                                                                                \
    (OPENSHC_MAX_NOTICED_ENEMIES > OPENSHC_MAX_UNITS ? OPENSHC_MAX_NOTICED_ENEMIES : OPENSHC_MAX_UNITS)

// The entities: projectiles, fires, smoke and the other things on the map that are not units or buildings. The
// original has 3000, entity 0 unused.
#ifndef OPENSHC_MAX_ENTITIES
#define OPENSHC_MAX_ENTITIES 3000
#endif
#define OPENSHC_MAX_ENTITIES_ORIGINAL 3000

// Whether all four are the original's. The sizes asserted for the structures that hold units, tribes, enemies and
// entities, and the offsets in their comments, are the original's, so those asserts only apply then.
#define OPENSHC_UNIT_LIMIT_IS_ORIGINAL                                                                                 \
    (OPENSHC_MAX_UNITS == OPENSHC_MAX_UNITS_ORIGINAL && OPENSHC_MAX_TRIBES == OPENSHC_MAX_TRIBES_ORIGINAL              \
        && OPENSHC_MAX_NOTICED_ENEMIES == OPENSHC_MAX_NOTICED_ENEMIES_ORIGINAL                                         \
        && OPENSHC_MAX_ENTITIES == OPENSHC_MAX_ENTITIES_ORIGINAL)

// Whether maps and saved games of the original's limits are converted as they are read. Crusader Extreme reads its
// own files, of its own limits, as they are.
#ifdef OPENSHC_EXTREME
#define OPENSHC_CONVERTS_ORIGINAL_FILES 0
#else
#define OPENSHC_CONVERTS_ORIGINAL_FILES (!OPENSHC_UNIT_LIMIT_IS_ORIGINAL)
#endif

// A selection, and the units of a tribe, are a bitmask of one bit per unit slot in words of 16 bits. The original's
// 200 words hold 3200 bits, more than its 2500 slots.
#define OPENSHC_UNIT_BITMASK_WORDS_ORIGINAL 200
#ifdef OPENSHC_UNIT_BITMASK_WORDS
#elif (OPENSHC_MAX_UNITS + 15) / 16 > OPENSHC_UNIT_BITMASK_WORDS_ORIGINAL
#define OPENSHC_UNIT_BITMASK_WORDS ((OPENSHC_MAX_UNITS + 15) / 16)
#else
#define OPENSHC_UNIT_BITMASK_WORDS OPENSHC_UNIT_BITMASK_WORDS_ORIGINAL
#endif

// A command for a later tick keeps its parameters in its GameCommand, which has 1260 bytes for them. The largest is
// the selection command: the selection's bitmask and two bytes more.
#ifdef OPENSHC_GAME_COMMAND_PARAMETERS_SIZE
#elif OPENSHC_UNIT_BITMASK_WORDS * 2 + 2 > 1260
#define OPENSHC_GAME_COMMAND_PARAMETERS_SIZE (OPENSHC_UNIT_BITMASK_WORDS * 2 + 2)
#else
#define OPENSHC_GAME_COMMAND_PARAMETERS_SIZE 1260
#endif

// The desync check hashes the map and time state from its syncedStateBase on in parts of 14566 bytes, 18 of them and a
// last one of 16 bytes in the original. The enemy lists in it make it larger.
#define OPENSHC_MAP_AND_TIME_SYNCED_BYTES                                                                              \
    (262204 + 9 * 4 * (OPENSHC_NOTICED_ENEMY_UID_SLOTS - OPENSHC_MAX_NOTICED_ENEMIES_ORIGINAL))
#ifndef OPENSHC_MAP_AND_TIME_SYNC_PART_BYTES
#define OPENSHC_MAP_AND_TIME_SYNC_PART_BYTES 14566
#endif
#define OPENSHC_MAP_AND_TIME_SYNC_PARTS (OPENSHC_MAP_AND_TIME_SYNCED_BYTES / OPENSHC_MAP_AND_TIME_SYNC_PART_BYTES)
#define OPENSHC_MAP_AND_TIME_SYNC_LAST_PART_BYTES                                                                      \
    (OPENSHC_MAP_AND_TIME_SYNCED_BYTES % OPENSHC_MAP_AND_TIME_SYNC_PART_BYTES)

// An immediate command keeps its parameters in GameSynchronyState's buffer of 61000 bytes, and goes out in a packet
// of the same size. The largest are the hashes a player shares after a desync, 60592 bytes in the original, which
// hold one for every unit slot, every tribe and every part of the map and time state; the next largest is a resync of
// one player's data, which holds the enemy list.
#define OPENSHC_SHARED_HASHES_GROWTH                                                                                   \
    (4 * (OPENSHC_MAX_UNITS - OPENSHC_MAX_UNITS_ORIGINAL) + 4 * (OPENSHC_MAX_TRIBES - OPENSHC_MAX_TRIBES_ORIGINAL)     \
        + 4 * (OPENSHC_MAP_AND_TIME_SYNC_PARTS - 18))
#define OPENSHC_PLAYER_DATA_RESYNC_BYTES                                                                               \
    (14840 + 2 * (OPENSHC_MAX_NOTICED_ENEMIES - OPENSHC_MAX_NOTICED_ENEMIES_ORIGINAL))
#ifdef OPENSHC_COMMAND_BUFFER_SIZE
#elif OPENSHC_PLAYER_DATA_RESYNC_BYTES > 61000 + OPENSHC_SHARED_HASHES_GROWTH
#define OPENSHC_COMMAND_BUFFER_SIZE OPENSHC_PLAYER_DATA_RESYNC_BYTES
#else
#define OPENSHC_COMMAND_BUFFER_SIZE (61000 + OPENSHC_SHARED_HASHES_GROWTH)
#endif

// A tribe is 820 bytes in the original and two more per bitmask word above 200, rounded up to a multiple of four.
#define OPENSHC_TRIBE_BYTES ((820 + 2 * (OPENSHC_UNIT_BITMASK_WORDS - OPENSHC_UNIT_BITMASK_WORDS_ORIGINAL) + 3) / 4 * 4)

// Maps and saves are read and written through a buffer that holds every section of the file, 6000000 bytes in the
// original. Each section that holds units, tribes or enemies adds what it grows by, uncompressed: the units (1168
// bytes each) and the hotkey groups (ten of 8 bytes a unit slot), the tribes, the players' enemy lists (nine of 2
// bytes an enemy) and the map and time state's (nine of 4 bytes).
#ifndef OPENSHC_FILE_BUFFER_SIZE
#define OPENSHC_FILE_BUFFER_SIZE                                                                                       \
    (6000000 + (1168 + 80) * (OPENSHC_MAX_UNITS - OPENSHC_MAX_UNITS_ORIGINAL)                                          \
        + OPENSHC_MAX_TRIBES * OPENSHC_TRIBE_BYTES - OPENSHC_MAX_TRIBES_ORIGINAL * 820                                 \
        + 18 * (OPENSHC_MAX_NOTICED_ENEMIES - OPENSHC_MAX_NOTICED_ENEMIES_ORIGINAL)                                    \
        + 36 * (OPENSHC_NOTICED_ENEMY_UID_SLOTS - OPENSHC_MAX_NOTICED_ENEMIES_ORIGINAL))
#endif

// The original's maps and saves are converted when they are read, so none of the three can be smaller than the
// original's.
#if OPENSHC_MAX_UNITS < OPENSHC_MAX_UNITS_ORIGINAL
#error "OPENSHC_MAX_UNITS has to be at least 2500"
#endif
#if OPENSHC_MAX_TRIBES < OPENSHC_MAX_TRIBES_ORIGINAL
#error "OPENSHC_MAX_TRIBES has to be at least 1250"
#endif
#if OPENSHC_MAX_NOTICED_ENEMIES < OPENSHC_MAX_NOTICED_ENEMIES_ORIGINAL
#error "OPENSHC_MAX_NOTICED_ENEMIES has to be at least 2500"
#endif
// unit and tribe IDs are kept in shorts
#if OPENSHC_MAX_UNITS > 32767 || OPENSHC_MAX_TRIBES > 32767
#error "OPENSHC_MAX_UNITS and OPENSHC_MAX_TRIBES have to be at most 32767"
#endif

// Match-driven code: these macros change nothing about what the code does, only which registers and stack slots the
// compiler picks. The original source surely looked different there; it used a variable more often than the machine
// code still shows, and we can only guess how. Once the exe no longer has to match, each use can be replaced by its
// statements.

// IDENTICAL_ARMS_N(test, ..., statements) runs the statements whatever the N - 1 tests say: each of the N arms is the
// same. The compiler merges the arms and drops the tests, but only after it has handed out the registers, so up to then
// every test and every arm counts as a use of its variables.
#define IDENTICAL_ARMS_2(test1, ...)                                                                                   \
    if (test1) {                                                                                                       \
        __VA_ARGS__;                                                                                                   \
    } else {                                                                                                           \
        __VA_ARGS__;                                                                                                   \
    }
#define IDENTICAL_ARMS_3(test1, test2, ...)                                                                            \
    if (test1) {                                                                                                       \
        __VA_ARGS__;                                                                                                   \
    } else                                                                                                             \
        IDENTICAL_ARMS_2(test2, __VA_ARGS__)
#define IDENTICAL_ARMS_4(test1, test2, test3, ...)                                                                     \
    if (test1) {                                                                                                       \
        __VA_ARGS__;                                                                                                   \
    } else                                                                                                             \
        IDENTICAL_ARMS_3(test2, test3, __VA_ARGS__)
#define IDENTICAL_ARMS_5(test1, test2, test3, test4, ...)                                                              \
    if (test1) {                                                                                                       \
        __VA_ARGS__;                                                                                                   \
    } else                                                                                                             \
        IDENTICAL_ARMS_4(test2, test3, test4, __VA_ARGS__)
#define IDENTICAL_ARMS_6(test1, test2, test3, test4, test5, ...)                                                       \
    if (test1) {                                                                                                       \
        __VA_ARGS__;                                                                                                   \
    } else                                                                                                             \
        IDENTICAL_ARMS_5(test2, test3, test4, test5, __VA_ARGS__)

// KEEP_ALIVE(value, statements) runs the statements and gives `value` two more uses there: it stays in its register up
// to this place, and it is served earlier when the registers are handed out.
#define KEEP_ALIVE(value, ...) IDENTICAL_ARMS_3((value) > 12345678, (value) > 87654321, __VA_ARGS__)

// The variable in its place in memory: the compiler has to read or write it there, instead of using a copy it still has
// in a register or a constant it knows.
#define IN_MEMORY(type, variable) (*(type volatile*)&(variable))

#endif // COMPILE_MACROS
