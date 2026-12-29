#include "../FilePackager.func.hpp"

#include "OpenSHC/Global.func.hpp"
#include "OpenSHC/IO/DecoderState.func.hpp"
#include "OpenSHC/IO/ResourceManager.func.hpp"
#include "OpenSHC/OS.func.hpp"
#include "OpenSHC/UI/MinimapViewState.func.hpp"

#include "OpenSHC/Globals/DAT_DecoderState.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_MapPropertiesState.hpp"
#include "OpenSHC/Globals/DAT_MinimapViewState.hpp"
#include "OpenSHC/Globals/DAT_ResourceManager.hpp"

#ifdef UNICODE
#include "OpenSHC/Util/WideCharMultiByteState.func.hpp"

#include "OpenSHC/Globals/DAT_WideCharMultiByteState.hpp"
#endif

namespace OpenSHC {
namespace IO {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004754B0
    // FUNCTION: STRONGHOLDCRUSADER 0x004752D0
    void FilePackager::readMapHeader(BOOLEnum loadPreviewUnk)
    {
        void* _dynamicHeaderBuffer = NULL;
        if (loadPreviewUnk) {
            _dynamicHeaderBuffer = OS::_malloc(100000);
            if (!_dynamicHeaderBuffer) {
                return;
            }
            OS::_memset(DAT_MinimapViewState.loadedMiniMap, 0, sizeof(DAT_MinimapViewState.loadedMiniMap));
        }

        TCHAR_CLEAR(DAT_GameCore.mapDescription);
        DAT_GameCore.mapType = 0;
        DAT_GameCore.savedMapLocked = Map::MLS_EDITABLE;
        DAT_GameCore.mapU4Int0_2 = 0;
        DAT_GameCore.mapU4Int1_2 = 0;
        DAT_GameCore.savedMapBalance = 0;
        DAT_GameCore.savedMapEndInt2 = 0;

        for (int i = 0; i < 8; i++) {
            DAT_GameCore.keepPositions[i].x = -1;
            DAT_GameCore.keepPositions[i].y = -1;
        }

#ifdef UNICODE
        // the name is fetched after the other arguments are pushed
        int _fileHandle = OS::_ucrt_wopen(DAT_ResourceManager.getWideFileNameOfCurrentActiveResource(), _O_BINARY, 0);
#else
        char* _nameOfActiveResource = DAT_ResourceManager.getFileNameOfCurrentActiveResource();
        int _fileHandle = OS::_ucrt_open(_nameOfActiveResource, _O_BINARY, 0);
#endif
        if (_fileHandle == -1) {
            if (_dynamicHeaderBuffer) {
                OS::_free_base(_dynamicHeaderBuffer);
            }
            this->tempMem = NULL;
            return;
        }

        // General logic of this formats seems to be "size of content" -> "content" -> "size of content" -> etc.
        // The last element in this line is a "size of content" == 0, indicating the end of the structure.

        OS::_ucrt_read(_fileHandle, &this->directorySize, sizeof(this->directorySize));
        if (this->directorySize < 0) {
            int _dataLength;

            OS::_ucrt_read(_fileHandle, &_dataLength, sizeof(_dataLength));
            if (_dataLength) {

                if (loadPreviewUnk) {
                    OS::_ucrt_read(_fileHandle, _dynamicHeaderBuffer, _dataLength);
                    DAT_DecoderState.decodeData(_dynamicHeaderBuffer, DAT_MinimapViewState.loadedMiniMap);
                    DAT_MinimapViewState.convertLoadedMinimapColors();
                } else {
                    OS::_ucrt_lseek(_fileHandle, _dataLength, FILE_CURRENT);
                }

                OS::_ucrt_read(_fileHandle, &_dataLength, sizeof(_dataLength));
                if (_dataLength) {
                    OS::_ucrt_read(
                        _fileHandle, &DAT_GameCore.mapDescUseStringTable, sizeof(DAT_GameCore.mapDescUseStringTable));
                    OS::_ucrt_read(_fileHandle, &DAT_GameCore.mapDescUseStringTableIndex,
                        sizeof(DAT_GameCore.mapDescUseStringTableIndex));

                    char _compressedDescriptionBuffer[1100];
                    OS::_ucrt_read(_fileHandle, _compressedDescriptionBuffer,
                        _dataLength - sizeof(DAT_GameCore.mapDescUseStringTable)
                            - sizeof(DAT_GameCore.mapDescUseStringTableIndex));
                    if (loadPreviewUnk) {
                        DAT_DecoderState.decodeData(_compressedDescriptionBuffer, DAT_GameCore.mapDescription);
                    }

                    OS::_ucrt_read(_fileHandle, &_dataLength, sizeof(_dataLength));
                    if (_dataLength) {
                        OS::_ucrt_read(_fileHandle, &DAT_GameSynchronyState.savedMapTimeInTicks,
                            sizeof(DAT_GameSynchronyState.savedMapTimeInTicks));
                        OS::_ucrt_read(_fileHandle, &DAT_GameSynchronyState.savedUnitsCRC32Hash,
                            sizeof(DAT_GameSynchronyState.savedUnitsCRC32Hash));

                        OS::_ucrt_read(_fileHandle, &_dataLength, sizeof(_dataLength));
                        if (_dataLength) {
                            OS::_ucrt_read(_fileHandle, &DAT_GameCore.mapType, sizeof(DAT_GameCore.mapType));
                            OS::_ucrt_read(_fileHandle, DAT_GameCore.sh1MapKeeps, sizeof(DAT_GameCore.sh1MapKeeps));
                            OS::_ucrt_read(
                                _fileHandle, &DAT_GameCore.mapPlayerCount, sizeof(DAT_GameCore.mapPlayerCount));

                            OS::_ucrt_read(_fileHandle, &_dataLength, sizeof(_dataLength));
                            if (_dataLength) {
                                OS::_ucrt_read(_fileHandle, &DAT_MapPropertiesState.scenarionMissionType,
                                    sizeof(DAT_MapPropertiesState.scenarionMissionType));

                                if (_dataLength > 4) {
                                    OS::_ucrt_read(_fileHandle, &DAT_MapPropertiesState.scenarioMissionSiegeOrInvasion,
                                        sizeof(DAT_MapPropertiesState.scenarioMissionSiegeOrInvasion));

                                    if (_dataLength > 8) {
                                        OS::_ucrt_read(_fileHandle, &DAT_GameCore.savedMapLocked,
                                            sizeof(DAT_GameCore.savedMapLocked));

                                        if (_dataLength > 12) {
#ifdef UNICODE
                                            // read into a buffer of its own, but the name is made from the one the
                                            // map file read left
                                            OS::_ucrt_read(
                                                _fileHandle, DAT_GameCore.standaloneFilenameOfHeader, _dataLength - 16);
                                            DAT_WideCharMultiByteState.multiByteToWideCharacter(
                                                DAT_GameCore.standaloneFilename,
                                                DAT_GameCore.standaloneFilenameMultiByte);
#else
                                            OS::_ucrt_read(
                                                _fileHandle, DAT_GameCore.standaloneFilename, _dataLength - 16);
#endif

                                            // different then similar structure in readMapOrSavFile (_size >= 93)
                                            if (_dataLength > 93) {
                                                OS::_ucrt_read(_fileHandle, &DAT_GameCore.savedMapEndInt2,
                                                    sizeof(DAT_GameCore.savedMapEndInt2));
                                            }
                                        }
                                    }
                                }

                                OS::_ucrt_read(_fileHandle, &_dataLength, sizeof(_dataLength));
                                if (_dataLength) {
                                    OS::_ucrt_read(
                                        _fileHandle, &DAT_GameCore.mapU4Int0_2, sizeof(DAT_GameCore.mapU4Int0_2));

                                    if (_dataLength > 4) {
                                        OS::_ucrt_read(
                                            _fileHandle, &DAT_GameCore.mapU4Int1_2, sizeof(DAT_GameCore.mapU4Int1_2));

                                        if (_dataLength > 8) {
                                            OS::_ucrt_read(_fileHandle, &DAT_GameSynchronyState.DAT_MapU4Int2_2,
                                                sizeof(DAT_GameSynchronyState.DAT_MapU4Int2_2));

                                            if (_dataLength > 12) {
                                                OS::_ucrt_read(_fileHandle, &DAT_GameCore.savedMapBalance,
                                                    sizeof(DAT_GameCore.savedMapBalance));

                                                OS::_ucrt_read(_fileHandle, &DAT_GameCore.keepPositions,
                                                    sizeof(DAT_GameCore.keepPositions));
                                            }
                                        }
                                    }

                                    OS::_ucrt_read(_fileHandle, &_dataLength, sizeof(_dataLength));
                                }
                            }
                        }
                    }
                }
            }
        }
        OS::_ucrt_close(_fileHandle);
        DAT_GameCore.mapDescUseStringTable = 0;

        {
            int _hardcodedMapTextAddressUnk;
            Global::GetStringBasedOnHardcodedMaps(
                DAT_ResourceManager.getCurrentResourceBaseName(), &_hardcodedMapTextAddressUnk);
        }

        if (_dynamicHeaderBuffer) {
            OS::_free_base(_dynamicHeaderBuffer);
        }
    }

} // namespace IO
} // namespace OpenSHC
