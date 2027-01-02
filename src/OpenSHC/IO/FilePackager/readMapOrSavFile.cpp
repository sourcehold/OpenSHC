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
#ifdef UNICODE
#include "OpenSHC/Util/WideCharMultiByteState.func.hpp"

#include "OpenSHC/Globals/DAT_WideCharMultiByteState.hpp"
#endif
#if OPENSHC_CONVERTS_ORIGINAL_FILES
#include "OpenSHC/Globals/DAT_TribesState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"
#endif

namespace OpenSHC {
namespace IO {

#if OPENSHC_CONVERTS_ORIGINAL_FILES
    // With another unit limit the sections that hold the units, the tribes and the enemy lists are larger (see
    // docs/wiki/unit-limit.md). A map or saved game of the original's limit holds them in the original's layout, and
    // they are converted as they are read. A file of a higher limit is not read.
    namespace {
        // Such a section is a row of records, each a head, one or more lists of units, unit IDs or enemies, and a tail.
        // With another limit each list is longer, its new entries empty, and there can be more records, all empty.
        struct UnitLimitSection {
            int sectionId;
            int originalRecords;
            int records;
            int headBytes;
            int lists;
            int originalListBytes;
            int listBytes;
            int tailBytes;
            char emptyEntryByte;
        };

        UnitLimitSection const unitLimitSections[] = {
            // the units
            { 1015, 1, 1, 0, 1, OPENSHC_MAX_UNITS_ORIGINAL * sizeof(DAT_UnitsState.units[0]),
                sizeof(DAT_UnitsState.units), 0, 0 },
            // the tribes and the bitmasks of their units
            { 1016, OPENSHC_MAX_TRIBES_ORIGINAL, OPENSHC_MAX_TRIBES,
                offsetof(Map::Units::Tribe, unitSelectionBitMasked), 1,
                OPENSHC_UNIT_BITMASK_WORDS_ORIGINAL * sizeof(DAT_TribesState.tribes[0].unitSelectionBitMasked[0]),
                sizeof(DAT_TribesState.tribes[0].unitSelectionBitMasked),
                sizeof(Map::Units::Tribe) - offsetof(Map::Units::Tribe, unitSelectionBitMasked)
                    - sizeof(DAT_TribesState.tribes[0].unitSelectionBitMasked),
                0 },
            // the players and the enemies each noticed
            { 1022, countof(DAT_GameState.playerDataArray), countof(DAT_GameState.playerDataArray),
                offsetof(Game::Player::PlayerData, enemyIDArray), 1,
                OPENSHC_MAX_NOTICED_ENEMIES_ORIGINAL * sizeof(DAT_GameState.playerDataArray[0].enemyIDArray[0]),
                sizeof(DAT_GameState.playerDataArray[0].enemyIDArray),
                sizeof(Game::Player::PlayerData) - offsetof(Game::Player::PlayerData, enemyIDArray)
                    - sizeof(DAT_GameState.playerDataArray[0].enemyIDArray),
                0 },
            // the map and time state, with the UIDs of those enemies
            { 1023, 1, 1, offsetof(Game::State::MapAndTimeState, playerEnemenyUnitUIDShortList),
                countof(DAT_GameState.mapAndTime.playerEnemenyUnitUIDShortList),
                OPENSHC_MAX_NOTICED_ENEMIES_ORIGINAL
                    * sizeof(DAT_GameState.mapAndTime.playerEnemenyUnitUIDShortList[0][0]),
                sizeof(DAT_GameState.mapAndTime.playerEnemenyUnitUIDShortList[0]),
                sizeof(Game::State::MapAndTimeState)
                    - offsetof(Game::State::MapAndTimeState, playerEnemenyUnitUIDShortList)
                    - sizeof(DAT_GameState.mapAndTime.playerEnemenyUnitUIDShortList),
                0 },
            // the hotkey groups, whose empty slots are -1
            { 1099, countof(DAT_GameState.hotkeyTribes), countof(DAT_GameState.hotkeyTribes), 0, 1,
                OPENSHC_MAX_UNITS_ORIGINAL * sizeof(DAT_GameState.hotkeyTribes[0].units[0]),
                sizeof(DAT_GameState.hotkeyTribes[0]), 0, (char)0xFF },
        };

        UnitLimitSection const* findUnitLimitSection(int sectionId)
        {
            for (int i = 0; i < countof(unitLimitSections); ++i) {
                if (unitLimitSections[i].sectionId == sectionId) {
                    return &unitLimitSections[i];
                }
            }
            return NULL;
        }

        int originalSectionBytes(UnitLimitSection const& section)
        {
            return section.originalRecords
                * (section.headBytes + section.lists * section.originalListBytes + section.tailBytes);
        }

        int sectionBytes(UnitLimitSection const& section)
        {
            return section.records * (section.headBytes + section.lists * section.listBytes + section.tailBytes);
        }

        // Whether each of these sections a file holds fits this build's. One that does not is from a file of a higher
        // limit. A smaller one that is not the original's size is read as it is, as the original reads it: the maps of
        // versions below 169 hold smaller tribes, which upgradeTribeArrayLayoutForMapVersion widens after reading.
        bool fitsUnitLimit(DirectoryStructNew const& directory)
        {
            for (int i = 0; i < directory.sectionCount; ++i) {
                UnitLimitSection const* const section = findUnitLimitSection(directory.id[i]);
                if (section != NULL && directory.uncompressedSize[i] > sectionBytes(*section)) {
                    return false;
                }
            }
            return true;
        }

        // Spreads the original's records, read to the start of memory, out to this build's layout. Every piece moves
        // to an address at or after its own, so working back from the end overwrites nothing that has yet to move.
        void expandOriginalUnitLimitSection(UnitLimitSection const& section, char* memory)
        {
            int const originalRecordBytes
                = section.headBytes + section.lists * section.originalListBytes + section.tailBytes;
            int const recordBytes = section.headBytes + section.lists * section.listBytes + section.tailBytes;
            for (int record = section.originalRecords - 1; record >= 0; --record) {
                char* const source = memory + record * originalRecordBytes;
                char* const destination = memory + record * recordBytes;
                OS::_memmove(destination + section.headBytes + section.lists * section.listBytes,
                    source + section.headBytes + section.lists * section.originalListBytes, section.tailBytes);
                for (int list = section.lists - 1; list >= 0; --list) {
                    char* const listDestination = destination + section.headBytes + list * section.listBytes;
                    OS::_memmove(listDestination, source + section.headBytes + list * section.originalListBytes,
                        section.originalListBytes);
                    DAT_LowLevelMemory.fillMemory_ByteValue(section.listBytes - section.originalListBytes,
                        section.emptyEntryByte, listDestination + section.originalListBytes);
                }
                OS::_memmove(destination, source, section.headBytes);
            }
            int const convertedBytes = section.originalRecords * recordBytes;
            DAT_LowLevelMemory.fillMemory_ByteValue(sectionBytes(section) - convertedBytes, 0, memory + convertedBytes);
        }

        // Reads a section of the original's unit limit that is larger in this build. Returns false for any other
        // section, which is read as it is.
        bool readOriginalUnitLimitSection(int sectionId, void* memory, void* data, int dataSize, bool isCompressed)
        {
            UnitLimitSection const* const section = findUnitLimitSection(sectionId);
            if (section == NULL || dataSize == sectionBytes(*section) || dataSize != originalSectionBytes(*section)) {
                return false;
            }
            if (isCompressed) {
                DAT_DecoderState.decodeData(data, memory);
            } else {
                DAT_LowLevelMemory.copyData(dataSize, data, memory);
            }
            expandOriginalUnitLimitSection(*section, (char*)memory);
            return true;
        }
    }
#endif

    // FUNCTION: STRONGHOLDCRUSADER 0x00474A20
    void FilePackager::readMapOrSavFile(MapSectionAddress* mapSectionAddrArray)
    {
        RenderLoadAndSaveBar* _loadAndSaveBarFunc = this->loadAndSaveBarFunc;
        this->loadAndSaveBarFunc = NULL;

        this->tempMem = OS::_malloc(OPENSHC_FILE_BUFFER_SIZE);
        if (!this->tempMem) {
            return;
        }

        void* _previewOrDescriptionUnk = OS::_malloc(100000);
        if (!_previewOrDescriptionUnk) {
            return;
        }

#ifdef UNICODE
        // the name is fetched after the other arguments are pushed
        int const _fileDescriptor
            = OS::_ucrt_wopen(DAT_ResourceManager.getWideFileNameOfCurrentActiveResource(), _O_BINARY, 0);
#else
        char* _mapName = DAT_ResourceManager.getFileNameOfCurrentActiveResource();
        int const _fileDescriptor = OS::_ucrt_open(_mapName, _O_BINARY, 0);
#endif
        if (_fileDescriptor == -1) {
            OS::_free_base(_previewOrDescriptionUnk);
            OS::_free_base(this->tempMem);
            this->tempMem = NULL;
            return;
        }

#ifdef UNICODE
        // a file that leaves the marker had only the narrow statistics: the wide ones are made from them below
        DAT_GameSynchronyState.finalResults.finalGold[0] = OPENSHC_NO_WIDE_RESULTS_MARKER;
#endif
        if (DAT_SoundEffectsHelperData1.SEC_Section1079.musicState == 5) {
            DAT_SoundEffectsHelperData1.SEC_Section1079.musicState = 1;
            DAT_SoundSystemState.fadeOutMusic();
        }

        DAT_SoundSystemState.resetBattleMusicState();

        DAT_LowLevelMemory.fillMemory_IntegerValue(sizeof(DAT_GameState.mapAndTime), 0, &DAT_GameState.mapAndTime);

        TCHAR_CLEAR(DAT_GameCore.temporaryTextBufferOfSize1000);
        DAT_GameCore.mapU4Int0 = 0;
        DAT_GameCore.mapU4Int1 = 0;

        for (int i = 0; i < 9; ++i) {
            DAT_BlendingDefinedData.PlayerSlotUnitColor[i] = DAT_BlendingDefinedData.DefaultPlayerSlotUnitColor[i];
        }

        DAT_GameState.fillWith0xFF();

        DAT_GameCore.mapU4Int3_balanced = 0;
        DAT_GameState.mapAndTime.skirmishExtremeMode = 0;
        DAT_GameState.mapAndTime.skirmishExtremeMode2 = 0;
        DAT_GameCore.isVictoryPending = 0;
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
#ifdef UNICODE
                                            OS::_ucrt_read(
                                                _fileDescriptor, DAT_GameCore.standaloneFilenameMultiByte, _size - 16);
                                            DAT_WideCharMultiByteState.multiByteToWideCharacter(
                                                DAT_GameCore.standaloneFilename,
                                                DAT_GameCore.standaloneFilenameMultiByte);
#else
                                            OS::_ucrt_read(
                                                _fileDescriptor, DAT_GameCore.standaloneFilename, _size - 16);
#endif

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

#if OPENSHC_CONVERTS_ORIGINAL_FILES
        // a file of a higher unit limit is not read, as one that cannot be opened
        if (!fitsUnitLimit(this->directory)) {
            OS::_ucrt_close(_fileDescriptor);
            OS::_free_base(_previewOrDescriptionUnk);
            OS::_free_base(this->tempMem);
            this->tempMem = NULL;
            return;
        }
#endif

        OS::_ucrt_read(_fileDescriptor, this->tempMem, this->directory.filePayloadSize);
        OS::_ucrt_close(_fileDescriptor);

        DAT_GameCore.descriptionUseStringTable = 0;

        // Block needed to remove referenced variable from global stack. Otherwise it would contribute to stack size.
        {
            int _hardcodedMapTextAddressUnk;
            Global::GetStringBasedOnHardcodedMaps(
                DAT_ResourceManager.getCurrentResourceBaseName(), &_hardcodedMapTextAddressUnk);
            if (_hardcodedMapTextAddressUnk) {
                DAT_GameCore.descriptionUseStringTable = 1;
                DAT_GameCore.descriptionStringTableIndex = _hardcodedMapTextAddressUnk;
            }
        }

        this->loadedFileVersion = this->directory.magicNumOfFileType;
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

#if OPENSHC_CONVERTS_ORIGINAL_FILES
            if (this->currentlyReadFileSectionMemory > NULL && !mapSectionAddrArray->isSkipped
                && !readOriginalUnitLimitSection(mapSectionAddrArray->sectionId, this->currentlyReadFileSectionMemory,
                    (void*)((int)this->tempMem + this->directory.offset[this->currentlyReadFileSectionIndex]),
                    this->directory.uncompressedSize[this->currentlyReadFileSectionIndex],
                    this->directory.isCompressed[this->currentlyReadFileSectionIndex]
                        && !this->isCompressionDisabled)) {
#else
            if (this->currentlyReadFileSectionMemory > NULL && !mapSectionAddrArray->isSkipped) {
#endif
                if (!this->directory.isCompressed[this->currentlyReadFileSectionIndex] || this->isCompressionDisabled) {

#ifdef OPENSHC_EXTREME
                    // Crusader Extreme no longer upgrades the lobby settings of the old, shorter map names
                    DAT_LowLevelMemory.copyData(this->directory.uncompressedSize[this->currentlyReadFileSectionIndex],
                        (void*)((int)this->tempMem + this->directory.offset[this->currentlyReadFileSectionIndex]),
                        this->currentlyReadFileSectionMemory);
#else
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
#endif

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
#ifdef UNICODE
        if (DAT_GameSynchronyState.finalResults.finalGold[0] == OPENSHC_NO_WIDE_RESULTS_MARKER) {
            for (int player = 0; player < countof(DAT_GameSynchronyState.finalResults.names); ++player) {
                DAT_WideCharMultiByteState.multiByteToWideCharacter(DAT_GameSynchronyState.finalResults.names[player],
                    DAT_GameSynchronyState.finalResultsMultiByte.names[player]);
                DAT_GameSynchronyState.finalResults.active[player]
                    = DAT_GameSynchronyState.finalResultsMultiByte.active[player];
                DAT_GameSynchronyState.finalResults.finalGold[player]
                    = DAT_GameSynchronyState.finalResultsMultiByte.finalGold[player];
                DAT_GameSynchronyState.finalResults.finalMaxPopulation[player]
                    = DAT_GameSynchronyState.finalResultsMultiByte.finalMaxPopulation[player];
                DAT_GameSynchronyState.finalResults.finalMaxGoodThings[player]
                    = DAT_GameSynchronyState.finalResultsMultiByte.finalMaxGoodThings[player];
                DAT_GameSynchronyState.finalResults.finalTimeAlive[player]
                    = DAT_GameSynchronyState.finalResultsMultiByte.finalTimeAlive[player];
                for (int other = 0; other < countof(DAT_GameSynchronyState.finalResults.finalKillMatrix[player]);
                    ++other) {
                    DAT_GameSynchronyState.finalResults.finalKillMatrix[player][other]
                        = DAT_GameSynchronyState.finalResultsMultiByte.finalKillMatrix[player][other];
                }
                DAT_GameSynchronyState.finalResults.finalBuildingsBurned[player]
                    = DAT_GameSynchronyState.finalResultsMultiByte.finalBuildingsBurned[player];
                DAT_GameSynchronyState.finalResults.finalFoodProduced[player]
                    = DAT_GameSynchronyState.finalResultsMultiByte.finalFoodProduced[player];
                DAT_GameSynchronyState.finalResults.finalIronProduced[player]
                    = DAT_GameSynchronyState.finalResultsMultiByte.finalIronProduced[player];
                DAT_GameSynchronyState.finalResults.finalStoneProduced[player]
                    = DAT_GameSynchronyState.finalResultsMultiByte.finalStoneProduced[player];
                DAT_GameSynchronyState.finalResults.finalWoodProduced[player]
                    = DAT_GameSynchronyState.finalResultsMultiByte.finalWoodProduced[player];
                DAT_GameSynchronyState.finalResults.finalPitchProduced[player]
                    = DAT_GameSynchronyState.finalResultsMultiByte.finalPitchProduced[player];
                DAT_GameSynchronyState.finalResults.finalMaxBadThings[player]
                    = DAT_GameSynchronyState.finalResultsMultiByte.finalMaxBadThings[player];
                DAT_GameSynchronyState.finalResults.finalKilledLords[player]
                    = DAT_GameSynchronyState.finalResultsMultiByte.finalKilledLords[player];
                DAT_GameSynchronyState.finalResults.finalWeaponsProduced[player]
                    = DAT_GameSynchronyState.finalResultsMultiByte.finalWeaponsProduced[player];
                DAT_GameSynchronyState.finalResults.finalBuidingsDestroyed[player]
                    = DAT_GameSynchronyState.finalResultsMultiByte.finalBuidingsDestroyed[player];
                DAT_GameSynchronyState.finalResults.finalTroopsKilledWeighted[player]
                    = DAT_GameSynchronyState.finalResultsMultiByte.finalTroopsKilledWeighted[player];
                DAT_GameSynchronyState.finalResults.finalBuildingsDestroyedWeighted[player]
                    = DAT_GameSynchronyState.finalResultsMultiByte.finalBuildingsDestroyedWeighted[player];
                DAT_GameSynchronyState.finalResults.finalTroopsProduced[player]
                    = DAT_GameSynchronyState.finalResultsMultiByte.finalTroopsProduced[player];
                DAT_GameSynchronyState.finalResults.finalGoodsRecieved[player]
                    = DAT_GameSynchronyState.finalResultsMultiByte.finalGoodsRecieved[player];
                DAT_GameSynchronyState.finalResults.finalGoodsSent[player]
                    = DAT_GameSynchronyState.finalResultsMultiByte.finalGoodsSent[player];
                DAT_GameSynchronyState.finalResults.unknownShortArray1[player]
                    = DAT_GameSynchronyState.finalResultsMultiByte.unknownShortArray1[player];
                DAT_GameSynchronyState.finalResults.unknownShortArray2[player]
                    = DAT_GameSynchronyState.finalResultsMultiByte.unknownShortArray2[player];
                DAT_GameSynchronyState.finalResults.finalDateOfDeathInMonths[player]
                    = DAT_GameSynchronyState.finalResultsMultiByte.finalDateOfDeathInMonths[player];
                DAT_GameSynchronyState.finalResults.tail.tail2.field_0x0[player]
                    = DAT_GameSynchronyState.finalResultsMultiByte.tail.tail2.field_0x0[player];
                DAT_GameSynchronyState.finalResults.tail.tail2.field_0x24[player]
                    = DAT_GameSynchronyState.finalResultsMultiByte.tail.tail2.field_0x24[player];
                DAT_GameSynchronyState.finalResults.tail.tail2.field_0x48[player]
                    = DAT_GameSynchronyState.finalResultsMultiByte.tail.tail2.field_0x48[player];
            }
        }
#endif
        DAT_SoundEffectsHelperData1.oudTracksRemaining = 0;
        DAT_SoundEffectsHelperData1.fluteTracksRemaining = 0;
        DAT_SoundSystemState.pendingMusicID = -1;
        DAT_GameCore.mapTimeInTicksAtLoad = DAT_GameCore.mapTimeInTicks;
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
