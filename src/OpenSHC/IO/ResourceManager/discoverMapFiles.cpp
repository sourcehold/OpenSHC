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

    // FUNCTION: STRONGHOLDCRUSADER 0x00477EE0
    void ResourceManager::discoverMapFiles(char const* param_1)
    {
        BOOLEnum _hasSwapped = TRUE;
        int _mapIndex = 0;

        FILETIME_UNION filetimeBias;
        filetimeBias.ft_scalar = 0;

        BOOLEnum _missionMaps = FALSE;
        BOOLEnum _originalMaps = FALSE;
        BOOLEnum originalMapsScanned = FALSE;

        if (!OS::__stricmp(param_1, s_maps_map_005a64b0)) {
            _missionMaps = TRUE;
            _originalMaps = TRUE;
        }
        if (!OS::__stricmp(param_1, s_mapsExtreme_map_005a649c)) {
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
        DAT_LowLevelMemory.fillMemory_ByteValue(500000, 0, this->loadedMapNames);

        HANDLE _handle;

        WIN32_FIND_DATAA _win32FindData;
        _handle = FindFirstFileA(param_1, &_win32FindData);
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

            if (_missionMaps && !OS::__strnicmp(this->loadedMapNames[this->mapFileCounter], s_mission_005a6494, 7)
                && this->loadedMapNames[this->mapFileCounter][7] >= '0'
                && this->loadedMapNames[this->mapFileCounter][7] <= '9') {

                if (this->loadedMapNames[this->mapFileCounter][7] == '1') {
                    if (this->loadedMapNames[this->mapFileCounter][8] < '0'
                        || this->loadedMapNames[this->mapFileCounter][8] > '9'
                        || this->loadedMapNames[this->mapFileCounter][9] != '\0') {
                        if (this->loadedMapNames[this->mapFileCounter][8] != '\0') {
                            goto keepMap;
                        }
                    }
                } else if (this->loadedMapNames[this->mapFileCounter][7] == '2') {
                    if (this->loadedMapNames[this->mapFileCounter][8] < '0'
                        || this->loadedMapNames[this->mapFileCounter][8] > '1'
                        || this->loadedMapNames[this->mapFileCounter][9] != '\0') {
                        if (this->loadedMapNames[this->mapFileCounter][8] != '\0') {
                            goto keepMap;
                        }
                    }
                } else if (this->loadedMapNames[this->mapFileCounter][7] == '3') {
                    if (this->loadedMapNames[this->mapFileCounter][8] < '3'
                        || this->loadedMapNames[this->mapFileCounter][8] > '7'
                        || this->loadedMapNames[this->mapFileCounter][9] != '\0') {
                        if (this->loadedMapNames[this->mapFileCounter][8] != '\0') {
                            goto keepMap;
                        }
                    }
                } else {
                    if (this->loadedMapNames[this->mapFileCounter][8] != '\0') {
                        goto keepMap;
                    }
                }

                DAT_LowLevelMemory.fillMemory_ByteValue(1000, '\0', this->loadedMapNames[this->mapFileCounter]);
                --this->mapFileCounter;

            // a kept map skips the discard; a keep flag instead of the jumps: 92.9% -> 92.8%
            keepMap:;
            }

            ++this->mapFileCounter;
            if (FindNextFileA(_handle, &_win32FindData)) {
                continue;
            }
            if (!_originalMaps || originalMapsScanned) {
                break;
            }
            originalMapsScanned = TRUE;

            // required, otherwise copy elision will not work
            std::string path(this->paths_getDocumentsMapsFolderString(TRUE));
            path.append(s__map_005a648c);

            // FIXME: Assuming it did not get lost in the recomp process, since the func does not perfectly match, then
            //   this is a resource leak here. The older handle does not get closed properly

            // does this truly overwrite?
            _handle = FindFirstFileA(path.c_str(), &_win32FindData);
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

                    int receiver;
                    char* _Str2
                        = Global::GetStringBasedOnHardcodedMaps(this->loadedMapNames[_currentMapIndex + 1], &receiver);
                    char* _Str1
                        = Global::GetStringBasedOnHardcodedMaps(this->loadedMapNames[_currentMapIndex], &receiver);
                    if (OS::__stricmp(_Str1, _Str2) > 0) {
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

                    if (OS::__stricmp(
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
