#include "../ResourceManager.func.hpp"

#include "OpenSHC/Global.func.hpp"
#include "OpenSHC/IO/LowLevelMemory.func.hpp"
#include "OpenSHC/OS.func.hpp"
#include "OpenSHC/string-literals.hpp"

#include "OpenSHC/Globals/DAT_LowLevelMemory.hpp"

namespace OpenSHC {
namespace IO {

    // helper copied from the std lib
    typedef union {
        unsigned long long ft_scalar;
        FILETIME ft_struct;
    } FILETIME_UNION;

    // FUNCTION: STRONGHOLDCRUSADER_JAPANESE 0x00478890
    // FUNCTION: STRONGHOLDCRUSADER_CHINESE 0x00478890
    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004780A0
    // FUNCTION: STRONGHOLDCRUSADER 0x00477EE0
    void ResourceManager::discoverMapFiles(TCHAR const* param_1)
    {
        BOOLEnum _hasSwapped = TRUE;
        int _mapIndex = 0;

        FILETIME_UNION filetimeBias;
        filetimeBias.ft_scalar = 0;

        BOOLEnum _missionMaps = FALSE;
        BOOLEnum _originalMaps = FALSE;
        BOOLEnum originalMapsScanned = FALSE;

#ifdef UNICODE
        if (!_tcsicmp(param_1, TEXT(S_MAPS_MAP_005A64B0))) {
            _missionMaps = TRUE;
            _originalMaps = TRUE;
        }
        if (!_tcsicmp(param_1, TEXT(S_MAPSEXTREME_MAP_005A649C))) {
#else
        if (!OS::__stricmp(param_1, s_maps_map_005a64b0)) {
            _missionMaps = TRUE;
            _originalMaps = TRUE;
        }
        if (!OS::__stricmp(param_1, s_mapsExtreme_map_005a649c)) {
#endif
            _missionMaps = TRUE;
            _originalMaps = TRUE;
        }

        // the whole time part appears like something that should be part of the std libray, but I found nothing
        // FIXME?: According to the chatbot I used, this seems to lack proper handling for the general bias

        _TIME_ZONE_INFORMATION timeZoneInformation;
        DWORD timeZoneResult = GetTimeZoneInformation(&timeZoneInformation);
        if (timeZoneResult == TIME_ZONE_ID_STANDARD) {
            filetimeBias.ft_scalar = -timeZoneInformation.StandardBias;
        } else if (timeZoneResult == TIME_ZONE_ID_DAYLIGHT) {
            filetimeBias.ft_scalar = -timeZoneInformation.DaylightBias;
        }
        filetimeBias.ft_scalar *= 600000000; // transform into filetime ticks

        this->mapFileCounter = 0;
        DAT_LowLevelMemory.fillMemory_ByteValue(TCHAR_BYTES(500000), 0, this->loadedMapNames);

        HANDLE _handle;

        WIN32_FIND_DATA _win32FindData;
        _handle = FindFirstFile(param_1, &_win32FindData);
        if (_handle == INVALID_HANDLE_VALUE) {
            return;
        }

        while (this->mapFileCounter < 500) {
            DAT_LowLevelMemory.copyStringUntilFirstDot(
                _win32FindData.cFileName, this->loadedMapNames[this->mapFileCounter]);

            {
                FILETIME_UNION currentFileTime;
                currentFileTime.ft_struct = _win32FindData.ftLastWriteTime;
                currentFileTime.ft_scalar += filetimeBias.ft_scalar;

                WORD fatDate;
                WORD fatTime;
                FileTimeToDosDateTime(&currentFileTime.ft_struct, &fatDate, &fatTime);

                // this might indicate that they used a struct here to handle the time
                // although other usages use it like a number
                this->mapFileTimes[this->mapFileCounter] = (fatDate << 16) + fatTime;
            }

            // since all strings are of type ptr, I can not get the length of the string during runtime via sizeof
            // "magic numbers" here consider the length of "mission" and in relation to that

#if defined(UNICODE) && (defined(OPENSHC_EXTREME) || defined(OPENSHC_LANGUAGE_RUSSIAN))
            // the old name (Extreme and the Russian version): OLDNAMES.lib takes it to _wcsnicmp, so the runtime's
            // object comes behind the unicows thunks
            if (_missionMaps && !wcsnicmp(this->loadedMapNames[this->mapFileCounter], TEXT(S_MISSION_005A6494), 7)
#elif defined(UNICODE)
            if (_missionMaps && !_wcsnicmp(this->loadedMapNames[this->mapFileCounter], TEXT(S_MISSION_005A6494), 7)
#else
            if (_missionMaps && !OS::__strnicmp(this->loadedMapNames[this->mapFileCounter], s_mission_005a6494, 7)
#endif
                && this->loadedMapNames[this->mapFileCounter][7] >= '0'
                && this->loadedMapNames[this->mapFileCounter][7] <= '9') {

                bool isMissionMap = false;
                if (this->loadedMapNames[this->mapFileCounter][7] == '1') {
                    if ((this->loadedMapNames[this->mapFileCounter][8] >= '0'
                            && this->loadedMapNames[this->mapFileCounter][8] <= '9'
                            && this->loadedMapNames[this->mapFileCounter][9] == '\0')
                        || this->loadedMapNames[this->mapFileCounter][8] == '\0') {
                        isMissionMap = true;
                    }
                } else if (this->loadedMapNames[this->mapFileCounter][7] == '2') {
                    if ((this->loadedMapNames[this->mapFileCounter][8] >= '0'
                            && this->loadedMapNames[this->mapFileCounter][8] <= '1'
                            && this->loadedMapNames[this->mapFileCounter][9] == '\0')
                        || this->loadedMapNames[this->mapFileCounter][8] == '\0') {
                        isMissionMap = true;
                    }
                } else if (this->loadedMapNames[this->mapFileCounter][7] == '3') {
                    if ((this->loadedMapNames[this->mapFileCounter][8] >= '3'
                            && this->loadedMapNames[this->mapFileCounter][8] <= '7'
                            && this->loadedMapNames[this->mapFileCounter][9] == '\0')
                        || this->loadedMapNames[this->mapFileCounter][8] == '\0') {
                        isMissionMap = true;
                    }
                } else if (this->loadedMapNames[this->mapFileCounter][8] == '\0') {
                    isMissionMap = true;
                }
                if (isMissionMap) {
                    DAT_LowLevelMemory.fillMemory_ByteValue(
                        TCHAR_BYTES(1000), 0, this->loadedMapNames[this->mapFileCounter]);
                    --this->mapFileCounter;
                }
            }

            ++this->mapFileCounter;
            if (FindNextFile(_handle, &_win32FindData)) {
                continue;
            }
            if (!_originalMaps || originalMapsScanned) {
                break;
            }
            originalMapsScanned = TRUE;

            // required, otherwise copy elision will not work
            TSTRING path(this->paths_getDocumentsMapsFolderString(TRUE));
#ifdef UNICODE
            path += TEXT(S__MAP_005A648C);
#else
            path += s__map_005a648c;
#endif

            // the first handle is overwritten without a FindClose: a leak in the original
            _handle = FindFirstFile(path.c_str(), &_win32FindData);
            if (_handle == INVALID_HANDLE_VALUE) {
                break;
            }
        }

        if (_originalMaps) {
            do {
                ++_mapIndex;
                if (!_hasSwapped) {
                    break;
                }
                _hasSwapped = FALSE;
                for (int _currentMapIndex = 0; _currentMapIndex < this->mapFileCounter - _mapIndex;
                    ++_currentMapIndex) {
                    if (this->loadedMapNames[_currentMapIndex][0] == '\0'
                        || this->loadedMapNames[_currentMapIndex + 1][0] == '\0') {
                        break;
                    }

                    // both groups are ignored; one variable for the two calls moves the stack slots
                    int nextMapDescriptionGroup;
                    TCHAR* _Str2 = Global::GetStringBasedOnHardcodedMaps(
                        this->loadedMapNames[_currentMapIndex + 1], &nextMapDescriptionGroup);
                    int mapDescriptionGroup;
                    TCHAR* _Str1 = Global::GetStringBasedOnHardcodedMaps(
                        this->loadedMapNames[_currentMapIndex], &mapDescriptionGroup);
                    if (_tcsicmp(_Str1, _Str2) > 0) {
                        this->swapMapDataWithNextMap(_currentMapIndex);
                        _hasSwapped = TRUE;
                    }
                }
            } while (_mapIndex < 500);
        } else {
            do {
                ++_mapIndex;
                if (!_hasSwapped) {
                    break;
                }
                _hasSwapped = FALSE;

                for (int _currentMapIndex = 0; _currentMapIndex < this->mapFileCounter - _mapIndex;
                    ++_currentMapIndex) {
                    if (this->loadedMapNames[_currentMapIndex][0] == '\0'
                        || this->loadedMapNames[_currentMapIndex + 1][0] == '\0') {
                        break;
                    }

                    if (_tcsicmp(
                            this->loadedMapNames[_currentMapIndex], this->loadedMapNames[_currentMapIndex + 1])
                        > 0) {
                        this->swapMapDataWithNextMap(_currentMapIndex);
                        _hasSwapped = TRUE;
                    }
                }
            } while (_mapIndex < 500);
        }
        FindClose(_handle);
    }

} // namespace IO
} // namespace OpenSHC
