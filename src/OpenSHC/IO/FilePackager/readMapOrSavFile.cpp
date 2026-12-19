#include "../FilePackager.func.hpp"

#include "OpenSHC/Audio/mss/SoundSystem.func.hpp"
#include "OpenSHC/Game/GameStateStructures.func.hpp"
#include "OpenSHC/Global.func.hpp"
#include "OpenSHC/IO/DecoderState.func.hpp"
#include "OpenSHC/IO/LowLevelMemory.func.hpp"
#include "OpenSHC/IO/ResourceManager.func.hpp"
#include "OpenSHC/OS.func.hpp"
#include "OpenSHC/Synchrony.func.hpp"

#include "OpenSHC/Globals/DAT_AICState.hpp"
#include "OpenSHC/Globals/DAT_BlendingDefinedData.hpp"
#include "OpenSHC/Globals/DAT_DecoderState.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_LowLevelMemory.hpp"
#include "OpenSHC/Globals/DAT_MapPropertiesState.hpp"
#include "OpenSHC/Globals/DAT_MinimapViewState.hpp"
#include "OpenSHC/Globals/DAT_ResourceManager.hpp"
#include "OpenSHC/Globals/DAT_SkirmishLobbySetupStructureLongMapName.hpp"
#include "OpenSHC/Globals/DAT_SoundEffectsHelperData1.hpp"
#include "OpenSHC/Globals/DAT_SoundSystemState.hpp"
#include "OpenSHC/Globals/TIME_ReceivedMessage_2.hpp"

namespace OpenSHC {
namespace IO {

    // FUNCTION: STRONGHOLDCRUSADER 0x00474A20
    void FilePackager::readMapOrSavFile(MapSectionAddress* mapSectionAddrArray)
    {
        RenderLoadAndSaveBar* _loadAndSaveBarFunc = this->loadAndSaveBarFunc;
        this->loadAndSaveBarFunc = NULL;

        this->tempMem = OS::_malloc(6000000);
        if (!this->tempMem) {
            return;
        }

        void* _previewOrDescriptionUnk = OS::_malloc(100000);
        if (!_previewOrDescriptionUnk) {
            return;
        }

        char* _mapName = DAT_ResourceManager.getFileNameOfCurrentActiveResource();
        int const _fileDescriptor = OS::_ucrt_open(_mapName, _O_BINARY, 0);
        if (_fileDescriptor == -1) {
            OS::_free_base(_previewOrDescriptionUnk);
            OS::_free_base(this->tempMem);
            this->tempMem = NULL;
            return;
        }

        if (DAT_SoundEffectsHelperData1.SEC_Section1079.musicState == 5) {
            DAT_SoundEffectsHelperData1.SEC_Section1079.musicState = 1;
            DAT_SoundSystemState.setSomeSoundTime();
        }

        DAT_SoundSystemState.mapLoadingAndLaunchGameRelated1();

        DAT_LowLevelMemory.fillMemory_IntegerValue(sizeof(DAT_GameState.mapAndTime), 0, &DAT_GameState.mapAndTime);

        DAT_GameCore.temporaryTextBufferOfSize1000[0] = '\0';
        DAT_GameCore.mapU4Int0 = 0;
        DAT_GameCore.mapU4Int1 = 0;

        for (int i = 0; i < 9; ++i) {
            DAT_BlendingDefinedData.PlayerSlotUnitColor[i] = DAT_BlendingDefinedData.DefaultPlayerSlotUnitColor[i];
        }

        DAT_GameState.fillWith0xFF();

        DAT_GameCore.mapU4Int3_balanced = 0;
        DAT_GameState.mapAndTime.skirmishExtremeMode = 0;
        DAT_GameState.mapAndTime.skirmishExtremeMode2 = 0;
        DAT_GameCore.isVictoryOrDefeatUnk = 0;
        DAT_GameCore.altRToggleMinimapHideWildlife = 0;

        for (int i = 0; i < 8; ++i) {
            DAT_MinimapViewState.DAT_MapU4B64.keepPositions[i].x = -1;
            DAT_MinimapViewState.DAT_MapU4B64.keepPositions[i].y = -1;
        }
        for (int i = 0; i < 9; ++i) {
            DAT_GameState.mapAndTime.playerGroupArray[i] = 0;
        }
        for (int i = 0; i < 1000; ++i) {
            DAT_AICState.tribeIDArray[i] = 0;
            DAT_AICState.tribeUIDArray[i] = 0;
        }

        OS::_ucrt_read(_fileDescriptor, &this->directorySize, sizeof(this->directorySize));
        if (this->directorySize < 0) {
            int _size;

            // preview size
            OS::_ucrt_read(_fileDescriptor, &_size, sizeof(_size));
            if (_size) {
                OS::_ucrt_read(_fileDescriptor, _previewOrDescriptionUnk, _size);

                // description size
                OS::_ucrt_read(_fileDescriptor, &_size, sizeof(_size));
                if (_size) {
                    OS::_ucrt_read(_fileDescriptor, &DAT_GameCore.descriptionUseStringTable,
                        sizeof(DAT_GameCore.descriptionUseStringTable));
                    OS::_ucrt_read(_fileDescriptor, &DAT_GameCore.descriptionStringTableIndex,
                        sizeof(DAT_GameCore.descriptionStringTableIndex));
                    OS::_ucrt_read(_fileDescriptor, _previewOrDescriptionUnk, _size - 8);
                    DAT_DecoderState.decodeData(_previewOrDescriptionUnk, DAT_GameCore.temporaryTextBufferOfSize1000);

                    // Map.u1 size
                    OS::_ucrt_read(_fileDescriptor, &_size, sizeof(_size));
                    if (_size) {
                        OS::_ucrt_read(_fileDescriptor, &DAT_GameSynchronyState.savedMapTimeInTicks,
                            sizeof(DAT_GameSynchronyState.savedMapTimeInTicks));
                        OS::_ucrt_read(_fileDescriptor, &DAT_GameSynchronyState.savedUnitsCRC32Hash,
                            sizeof(DAT_GameSynchronyState.savedUnitsCRC32Hash));

                        // Map.u2 size
                        OS::_ucrt_read(_fileDescriptor, &_size, sizeof(_size));
                        if (_size != 0) {
                            OS::_ucrt_read(_fileDescriptor, &DAT_GameCore.U2_mapType_singleOrMulti,
                                sizeof(DAT_GameCore.U2_mapType_singleOrMulti));
                            OS::_ucrt_read(
                                _fileDescriptor, &DAT_GameCore.mapU2MiddleBytes, sizeof(DAT_GameCore.mapU2MiddleBytes));
                            OS::_ucrt_read(_fileDescriptor, &DAT_GameCore.mapU2PlayersCount,
                                sizeof(DAT_GameCore.mapU2PlayersCount));

                            // Map.u3 size
                            OS::_ucrt_read(_fileDescriptor, &_size, sizeof(_size));
                            if (_size) {
                                OS::_ucrt_read(_fileDescriptor, &DAT_MapPropertiesState.scenarionMissionType,
                                    sizeof(DAT_MapPropertiesState.scenarionMissionType));

                                if (_size > 4) {
                                    OS::_ucrt_read(_fileDescriptor, &DAT_MapPropertiesState.SEC_U3_MapType2_1,
                                        sizeof(DAT_MapPropertiesState.SEC_U3_MapType2_1));

                                    if (_size > 8) {
                                        OS::_ucrt_read(_fileDescriptor, &DAT_GameCore.U3_mapLockedState,
                                            sizeof(DAT_GameCore.U3_mapLockedState));

                                        if (_size > 12) {
                                            OS::_ucrt_read(
                                                _fileDescriptor, DAT_GameCore.standaloneFilename, _size - 16);

                                            if (_size >= 93) {
                                                OS::_ucrt_read(_fileDescriptor, &DAT_GameCore.mapU3EndInt,
                                                    sizeof(DAT_GameCore.mapU3EndInt));
                                            }
                                        }
                                    }
                                }

                                OS::_ucrt_read(_fileDescriptor, &_size, sizeof(_size));
                                if (_size) {
                                    OS::_ucrt_read(
                                        _fileDescriptor, &DAT_GameCore.mapU4Int0, sizeof(DAT_GameCore.mapU4Int0));

                                    if (_size > 4) {
                                        OS::_ucrt_read(
                                            _fileDescriptor, &DAT_GameCore.mapU4Int1, sizeof(DAT_GameCore.mapU4Int1));

                                        if (_size > 8) {
                                            OS::_ucrt_read(_fileDescriptor,
                                                &DAT_GameSynchronyState.skirmishAutoSaveEveryMinutes,
                                                sizeof(DAT_GameSynchronyState.skirmishAutoSaveEveryMinutes));

                                            if (_size > 12) {
                                                OS::_ucrt_read(_fileDescriptor, &DAT_GameCore.mapU4Int3_balanced,
                                                    sizeof(DAT_GameCore.mapU4Int3_balanced));
                                                OS::_ucrt_read(_fileDescriptor, &DAT_MinimapViewState.DAT_MapU4B64,
                                                    sizeof(DAT_MinimapViewState.DAT_MapU4B64));
                                            }
                                        }
                                    }
                                    OS::_ucrt_read(_fileDescriptor, &_size, sizeof(_size));
                                }
                            }
                        }
                    }
                }
            }
            OS::_ucrt_read(_fileDescriptor, &this->directorySize, sizeof(this->directorySize));
        }

        if (this->directorySize == sizeof(this->directorySize) + sizeof(this->oldDirectory)) {
            OS::_ucrt_read(_fileDescriptor, &this->oldDirectory, sizeof(this->oldDirectory));
            this->copyFromOldToNewMapDirectory();
        } else {
            OS::_ucrt_read(_fileDescriptor, &this->directory, this->directorySize - sizeof(this->directorySize));
        }

        OS::_ucrt_read(_fileDescriptor, this->tempMem, this->directory.filePayloadSize);
        OS::_ucrt_close(_fileDescriptor);

        DAT_GameCore.descriptionUseStringTable = 0;

        // Block needed to remove referenced variable from global stack. Otherwise it would contribute to stack size.
        {
            int _hardcodedMapTextAddressUnk;
            Global::GetStringBasedOnHardcodedMaps(
                DAT_ResourceManager.getCurrentResourceCoreNameUnk(), &_hardcodedMapTextAddressUnk);
            if (_hardcodedMapTextAddressUnk) {
                DAT_GameCore.descriptionUseStringTable = 1;
                DAT_GameCore.descriptionStringTableIndex = _hardcodedMapTextAddressUnk;
            }
        }

        this->versionNumOfCurrentFileTypeUnk = this->directory.magicNumOfFileType;
        if (_loadAndSaveBarFunc) {
            (*_loadAndSaveBarFunc)(50);
        }
        this->currentlyReadFileSectionIndex = 0;
        this->directory.filePayloadSize = 0;

        MapSectionAddress* _sectionAddressListStart = mapSectionAddrArray;
        while (this->currentlyReadFileSectionIndex < this->directory.sectionCount) {
            mapSectionAddrArray = _sectionAddressListStart;

            if (this->directory.id[this->currentlyReadFileSectionIndex] == 1095
                && this->directory.uncompressedSize[this->currentlyReadFileSectionIndex] > 4) {
                ++this->currentlyReadFileSectionIndex;
                continue;
            }

            while (this->currentlyReadFileSectionIndex < 150) {
                this->currentlyReadFileSectionMemory = mapSectionAddrArray->address;
                this->currentlyReadFileSectionSize = mapSectionAddrArray->size;
                if (this->currentlyReadFileSectionMemory <= NULL
                    || this->directory.id[this->currentlyReadFileSectionIndex] == mapSectionAddrArray->sectionId) {
                    break;
                }
                ++mapSectionAddrArray;
            }

            if (this->currentlyReadFileSectionMemory > NULL && !mapSectionAddrArray->unknown) {
                if (!this->directory.isCompressed[this->currentlyReadFileSectionIndex]
                    || this->CRASHES_saveUncompressedUnk) {

                    if (mapSectionAddrArray->sectionId == 1124
                        && this->directory.uncompressedSize[this->currentlyReadFileSectionIndex]
                            == sizeof(SkirmishLobbySetupStructureLongName)) {
                        DAT_LowLevelMemory.copyData(sizeof(SkirmishLobbySetupStructureLongName),
                            (void*)((int)this->tempMem + this->directory.offset[this->currentlyReadFileSectionIndex]),
                            &DAT_SkirmishLobbySetupStructureLongMapName);
                        OpenSHC::Synchrony::VersionUpgradeOldSection1124();
                    } else {
                        DAT_LowLevelMemory.copyData(
                            this->directory.uncompressedSize[this->currentlyReadFileSectionIndex],
                            (void*)((int)this->tempMem + this->directory.offset[this->currentlyReadFileSectionIndex]),
                            this->currentlyReadFileSectionMemory);
                    }

                } else {
                    DAT_DecoderState.decodeData(
                        (void*)((int)this->tempMem + this->directory.offset[this->currentlyReadFileSectionIndex]),
                        this->currentlyReadFileSectionMemory);
                }
            }

            if (_loadAndSaveBarFunc) {
                (*_loadAndSaveBarFunc)(
                    (this->currentlyReadFileSectionIndex * 950) / (this->directory.sectionCount - 1) + 50);
            }
            ++this->currentlyReadFileSectionIndex;
        }

        OS::_free_base(this->tempMem);
        OS::_free_base(_previewOrDescriptionUnk);

        this->tempMem = NULL;
        DAT_SoundEffectsHelperData1.DAT_NegativeCountdownMin1ToMin4Becomes0 = 0;
        DAT_SoundEffectsHelperData1.field_0x50 = 0;
        DAT_SoundSystemState.currentSoundID_0x3278 = -1;
        DAT_GameCore.field_0xa0 = DAT_GameCore.mapTimeInTicks;
        if (DAT_GameCore.gameMode_2 == Game::GM_CAMPAIGN_MISSION) {
            DAT_GameCore.historicCampaignNumber = 4;

            if (DAT_GameCore.missionNumber1to20 <= 15) {
                DAT_GameCore.historicCampaignNumber = 3;
            }

            if (DAT_GameCore.missionNumber1to20 <= 10) {
                DAT_GameCore.historicCampaignNumber = 2;
            }

            if (DAT_GameCore.missionNumber1to20 <= 5) {
                DAT_GameCore.historicCampaignNumber = 1;
            }
        }

        DAT_GameCore.timeSum_2 = timeGetTime() - DAT_GameCore.gameDuration;
        TIME_ReceivedMessage_2 = 0;
    }

} // namespace IO
} // namespace OpenSHC
