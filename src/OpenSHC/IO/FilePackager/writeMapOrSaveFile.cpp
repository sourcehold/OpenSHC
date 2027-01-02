#include "../FilePackager.func.hpp"

#include "OpenSHC/IO/DecoderState.func.hpp"
#include "OpenSHC/IO/LowLevelMemory.func.hpp"
#include "OpenSHC/IO/ResourceManager.func.hpp"
#include "OpenSHC/OS.func.hpp"
#include "OpenSHC/Synchrony/GameSynchronyState.func.hpp"
#include "OpenSHC/UI/MinimapViewState.func.hpp"
#ifdef UNICODE
#include "OpenSHC/Util/WideCharMultiByteState.func.hpp"

#include "OpenSHC/Globals/DAT_WideCharMultiByteState.hpp"
#endif

#include "OpenSHC/Globals/DAT_DecoderState.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_LowLevelMemory.hpp"
#include "OpenSHC/Globals/DAT_MapPropertiesState.hpp"
#include "OpenSHC/Globals/DAT_MinimapViewState.hpp"
#include "OpenSHC/Globals/DAT_ResourceManager.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"

namespace OpenSHC {
namespace IO {

    // FUNCTION: STRONGHOLDCRUSADER 0x00474480
    void FilePackager::writeMapOrSaveFile(MapSectionAddress* mapSectionAddressArray)
    {
        RenderLoadAndSaveBar* const loadAndSaveBarFunc = this->loadAndSaveBarFunc;
        this->loadAndSaveBarFunc = NULL;

        int _rawSize = 0;
        int _secSizeSumUnk = 0;

        this->currentlyReadFileSectionIndex = 0;
        this->directory.sectionCount = 0;
        this->directory.filePayloadSize = 0;

        // FIXME?: This one can leak memory, but it could also mean that the game is broken in this case anyway.

        this->tempMem = OS::_malloc(OPENSHC_FILE_BUFFER_SIZE);
        if (!this->tempMem) {
            return;
        }

        void* _tempMem2 = OS::_malloc(100000); // 0x186A0
        if (!_tempMem2) {
            return;
        }
#ifdef UNICODE
        // the file holds the statistics with narrow names, as the English versions write them
        for (int player = 0; player < countof(DAT_GameSynchronyState.finalResults.names); ++player) {
            DAT_WideCharMultiByteState.wideCharToMultiByteComplete(
                DAT_GameSynchronyState.finalResultsMultiByte.names[player],
                DAT_GameSynchronyState.finalResults.names[player]);
            DAT_GameSynchronyState.finalResultsMultiByte.active[player]
                = DAT_GameSynchronyState.finalResults.active[player];
            DAT_GameSynchronyState.finalResultsMultiByte.finalGold[player]
                = DAT_GameSynchronyState.finalResults.finalGold[player];
            DAT_GameSynchronyState.finalResultsMultiByte.finalMaxPopulation[player]
                = DAT_GameSynchronyState.finalResults.finalMaxPopulation[player];
            DAT_GameSynchronyState.finalResultsMultiByte.finalMaxGoodThings[player]
                = DAT_GameSynchronyState.finalResults.finalMaxGoodThings[player];
            DAT_GameSynchronyState.finalResultsMultiByte.finalTimeAlive[player]
                = DAT_GameSynchronyState.finalResults.finalTimeAlive[player];
            for (int other = 0; other < countof(DAT_GameSynchronyState.finalResults.finalKillMatrix[player]); ++other) {
                DAT_GameSynchronyState.finalResultsMultiByte.finalKillMatrix[player][other]
                    = DAT_GameSynchronyState.finalResults.finalKillMatrix[player][other];
            }
            DAT_GameSynchronyState.finalResultsMultiByte.finalBuildingsBurned[player]
                = DAT_GameSynchronyState.finalResults.finalBuildingsBurned[player];
            DAT_GameSynchronyState.finalResultsMultiByte.finalFoodProduced[player]
                = DAT_GameSynchronyState.finalResults.finalFoodProduced[player];
            DAT_GameSynchronyState.finalResultsMultiByte.finalIronProduced[player]
                = DAT_GameSynchronyState.finalResults.finalIronProduced[player];
            DAT_GameSynchronyState.finalResultsMultiByte.finalStoneProduced[player]
                = DAT_GameSynchronyState.finalResults.finalStoneProduced[player];
            DAT_GameSynchronyState.finalResultsMultiByte.finalWoodProduced[player]
                = DAT_GameSynchronyState.finalResults.finalWoodProduced[player];
            DAT_GameSynchronyState.finalResultsMultiByte.finalPitchProduced[player]
                = DAT_GameSynchronyState.finalResults.finalPitchProduced[player];
            DAT_GameSynchronyState.finalResultsMultiByte.finalMaxBadThings[player]
                = DAT_GameSynchronyState.finalResults.finalMaxBadThings[player];
            DAT_GameSynchronyState.finalResultsMultiByte.finalKilledLords[player]
                = DAT_GameSynchronyState.finalResults.finalKilledLords[player];
            DAT_GameSynchronyState.finalResultsMultiByte.finalWeaponsProduced[player]
                = DAT_GameSynchronyState.finalResults.finalWeaponsProduced[player];
            DAT_GameSynchronyState.finalResultsMultiByte.finalBuidingsDestroyed[player]
                = DAT_GameSynchronyState.finalResults.finalBuidingsDestroyed[player];
            DAT_GameSynchronyState.finalResultsMultiByte.finalTroopsKilledWeighted[player]
                = DAT_GameSynchronyState.finalResults.finalTroopsKilledWeighted[player];
            DAT_GameSynchronyState.finalResultsMultiByte.finalBuildingsDestroyedWeighted[player]
                = DAT_GameSynchronyState.finalResults.finalBuildingsDestroyedWeighted[player];
            DAT_GameSynchronyState.finalResultsMultiByte.finalTroopsProduced[player]
                = DAT_GameSynchronyState.finalResults.finalTroopsProduced[player];
            DAT_GameSynchronyState.finalResultsMultiByte.finalGoodsRecieved[player]
                = DAT_GameSynchronyState.finalResults.finalGoodsRecieved[player];
            DAT_GameSynchronyState.finalResultsMultiByte.finalGoodsSent[player]
                = DAT_GameSynchronyState.finalResults.finalGoodsSent[player];
            DAT_GameSynchronyState.finalResultsMultiByte.unknownShortArray1[player]
                = DAT_GameSynchronyState.finalResults.unknownShortArray1[player];
            DAT_GameSynchronyState.finalResultsMultiByte.unknownShortArray2[player]
                = DAT_GameSynchronyState.finalResults.unknownShortArray2[player];
            DAT_GameSynchronyState.finalResultsMultiByte.finalDateOfDeathInMonths[player]
                = DAT_GameSynchronyState.finalResults.finalDateOfDeathInMonths[player];
            DAT_GameSynchronyState.finalResultsMultiByte.tail.tail2.field_0x0[player]
                = DAT_GameSynchronyState.finalResults.tail.tail2.field_0x0[player];
            DAT_GameSynchronyState.finalResultsMultiByte.tail.tail2.field_0x24[player]
                = DAT_GameSynchronyState.finalResults.tail.tail2.field_0x24[player];
            DAT_GameSynchronyState.finalResultsMultiByte.tail.tail2.field_0x48[player]
                = DAT_GameSynchronyState.finalResults.tail.tail2.field_0x48[player];
        }
#endif
        MapSectionAddress* tempSectionAddress = mapSectionAddressArray;
        for (; this->currentlyReadFileSectionIndex < 150 && mapSectionAddressArray->address > 0;
            ++mapSectionAddressArray) {
            _rawSize += mapSectionAddressArray->size;
            ++this->currentlyReadFileSectionIndex;
        }
        this->currentlyReadFileSectionIndex = 0;

        DAT_GameCore.gameDuration = timeGetTime() - DAT_GameCore.timeSum_2;

        mapSectionAddressArray = tempSectionAddress;
        for (; this->currentlyReadFileSectionIndex < 150 && mapSectionAddressArray->address > 0;
            ++mapSectionAddressArray) {
            if (mapSectionAddressArray->isSkipped) {
                continue;
            }

            _secSizeSumUnk += mapSectionAddressArray->size;
            this->directory.uncompressedSize[this->currentlyReadFileSectionIndex] = mapSectionAddressArray->size;
            this->directory.id[this->currentlyReadFileSectionIndex] = mapSectionAddressArray->sectionId;
            this->directory.isCompressed[this->currentlyReadFileSectionIndex] = mapSectionAddressArray->compressed;
            this->directory.compressedSize[this->currentlyReadFileSectionIndex]
                = this->directory.uncompressedSize[this->currentlyReadFileSectionIndex];
            this->directory.offset[this->currentlyReadFileSectionIndex] = this->directory.filePayloadSize;

            if (!this->directory.isCompressed[this->currentlyReadFileSectionIndex] || this->isCompressionDisabled) {
                DAT_LowLevelMemory.copyData(this->directory.uncompressedSize[this->currentlyReadFileSectionIndex],
                    mapSectionAddressArray->address, (void*)((int)this->tempMem + this->directory.filePayloadSize));
                this->directory.filePayloadSize
                    += this->directory.uncompressedSize[this->currentlyReadFileSectionIndex];
            } else {
                this->directory.compressedSize[this->currentlyReadFileSectionIndex]
                    = DAT_DecoderState.encodeData(this->directory.uncompressedSize[this->currentlyReadFileSectionIndex],
                        (unsigned char*)mapSectionAddressArray->address,
                        (unsigned char*)((int)this->tempMem + this->directory.filePayloadSize));
                this->directory.filePayloadSize += this->directory.compressedSize[this->currentlyReadFileSectionIndex];
            }

            if (loadAndSaveBarFunc) {
                (*loadAndSaveBarFunc)((int)(((long long)_secSizeSumUnk * 1000) / _rawSize));
            }

            if (DAT_GameSynchronyState.currentGameMode != Game::GM_SOLITARY
                && DAT_GameSynchronyState.currentGameMode != Game::GM_SKIRMISH_SINGLE_PLAYER
                && this->currentlyReadFileSectionIndex % 10 == 0) {
                DAT_GameSynchronyState.sendPeriodicSyncMessages();
            }
            ++this->directory.sectionCount;
            ++this->currentlyReadFileSectionIndex;
        }

#ifdef UNICODE
        // the name is fetched after the other arguments are pushed
        int _fileDescriptor = OS::_ucrt_wopen(DAT_ResourceManager.getWideFileNameOfCurrentActiveResource(),
            _O_BINARY | _O_TRUNC | _O_CREAT | _O_WRONLY, _S_IREAD | _S_IWRITE);
#else
        char* _filename = DAT_ResourceManager.getFileNameOfCurrentActiveResource();

        int _fileDescriptor
            = OS::_ucrt_open(_filename, _O_BINARY | _O_TRUNC | _O_CREAT | _O_WRONLY, _S_IREAD | _S_IWRITE);
#endif
        if (_fileDescriptor == -1) {
            return;
        }

        // Blocks required to not enlarge stack (maybe they were helper methods?)
        // Size variable names not binding: Only guesses based on usage here
        {
            int magicByteHolder = -1;
            OpenSHC::OS::_ucrt_write(_fileDescriptor, &magicByteHolder, sizeof(magicByteHolder));

            switch (DAT_TileMapState.mapSize) {
            case 100:
                DAT_MinimapViewState.renderMiniMapForSaving(50, 50, DAT_TileMapState.mapSize, DAT_TileMapState.mapSize);
                break;
            case 160:
                DAT_MinimapViewState.renderMiniMapForSaving(20, 20, DAT_TileMapState.mapSize, DAT_TileMapState.mapSize);
                break;
            case 200:
                DAT_MinimapViewState.renderMiniMapForSaving(0, 0, DAT_TileMapState.mapSize, DAT_TileMapState.mapSize);
                break;
            case 300:
                DAT_MinimapViewState.renderMiniMapForSaving(25, 25, 150, 150);
                break;
            default:
                DAT_MinimapViewState.renderMiniMapForSaving(0, 0, 200, 200);
                break;
            }
            int mapWriteSize = DAT_MinimapViewState.generateMinimapImage();
            mapWriteSize = DAT_DecoderState.encodeData(
                mapWriteSize, (unsigned char*)DAT_MinimapViewState.loadedMiniMap, (unsigned char*)_tempMem2);
            OS::_ucrt_write(_fileDescriptor, &mapWriteSize, sizeof(mapWriteSize));
            OS::_ucrt_write(_fileDescriptor, _tempMem2, mapWriteSize);
        }
        {
            int textSize = DAT_DecoderState.encodeData(sizeof(DAT_GameCore.temporaryTextBufferOfSize1000),
                (unsigned char*)DAT_GameCore.temporaryTextBufferOfSize1000, (unsigned char*)_tempMem2);
            textSize
                += sizeof(DAT_GameCore.descriptionUseStringTable) + sizeof(DAT_GameCore.descriptionStringTableIndex);
            OpenSHC::OS::_ucrt_write(_fileDescriptor, &textSize, sizeof(textSize));
            OpenSHC::OS::_ucrt_write(_fileDescriptor, &DAT_GameCore.descriptionUseStringTable,
                sizeof(DAT_GameCore.descriptionUseStringTable));
            OpenSHC::OS::_ucrt_write(_fileDescriptor, &DAT_GameCore.descriptionStringTableIndex,
                sizeof(DAT_GameCore.descriptionStringTableIndex));
            OpenSHC::OS::_ucrt_write(_fileDescriptor, _tempMem2, textSize - sizeof(int) * 2);
        }
        {
            int ticksAndHashSize = sizeof(DAT_GameSynchronyState.savedMapTimeInTicks)
                + sizeof(DAT_GameSynchronyState.savedUnitsCRC32Hash);
            OpenSHC::OS::_ucrt_write(_fileDescriptor, &ticksAndHashSize, sizeof(ticksAndHashSize));
            OpenSHC::OS::_ucrt_write(_fileDescriptor, &DAT_GameSynchronyState.savedMapTimeInTicks,
                sizeof(DAT_GameSynchronyState.savedMapTimeInTicks));
            OpenSHC::OS::_ucrt_write(_fileDescriptor, &DAT_GameSynchronyState.savedUnitsCRC32Hash,
                sizeof(DAT_GameSynchronyState.savedUnitsCRC32Hash));
        }
        {
            int playerDataSize = sizeof(DAT_GameCore.U2_mapType_singleOrMulti) + sizeof(DAT_GameCore.mapU2MiddleBytes)
                + sizeof(DAT_GameCore.mapU2PlayersCount);
            OpenSHC::OS::_ucrt_write(_fileDescriptor, &playerDataSize, sizeof(playerDataSize));
            OpenSHC::OS::_ucrt_write(
                _fileDescriptor, &DAT_GameCore.U2_mapType_singleOrMulti, sizeof(DAT_GameCore.U2_mapType_singleOrMulti));
            OpenSHC::OS::_ucrt_write(
                _fileDescriptor, &DAT_GameCore.mapU2MiddleBytes, sizeof(DAT_GameCore.mapU2MiddleBytes));
            OpenSHC::OS::_ucrt_write(
                _fileDescriptor, &DAT_GameCore.mapU2PlayersCount, sizeof(DAT_GameCore.mapU2PlayersCount));
        }
        {
            int scenarioDataSize = sizeof(DAT_MapPropertiesState.scenarionMissionType)
                + sizeof(DAT_MapPropertiesState.SEC_U3_MapType2_1) + sizeof(DAT_GameCore.U3_mapLockedState)
#ifdef UNICODE
                + sizeof(DAT_GameCore.standaloneFilenameMultiByte) + sizeof(DAT_GameCore.mapU3EndInt);
#else
                + sizeof(DAT_GameCore.standaloneFilename) + sizeof(DAT_GameCore.mapU3EndInt);
#endif
            OpenSHC::OS::_ucrt_write(_fileDescriptor, &scenarioDataSize, sizeof(scenarioDataSize));
            OpenSHC::OS::_ucrt_write(_fileDescriptor, &DAT_MapPropertiesState.scenarionMissionType,
                sizeof(DAT_MapPropertiesState.scenarionMissionType));
            OpenSHC::OS::_ucrt_write(_fileDescriptor, &DAT_MapPropertiesState.SEC_U3_MapType2_1,
                sizeof(DAT_MapPropertiesState.SEC_U3_MapType2_1));
            OpenSHC::OS::_ucrt_write(
                _fileDescriptor, &DAT_GameCore.U3_mapLockedState, sizeof(DAT_GameCore.U3_mapLockedState));
#ifdef UNICODE
            DAT_WideCharMultiByteState.wideCharToMultiByteComplete(
                DAT_GameCore.standaloneFilenameMultiByte, DAT_GameCore.standaloneFilename);
            OpenSHC::OS::_ucrt_write(_fileDescriptor, DAT_GameCore.standaloneFilenameMultiByte,
                sizeof(DAT_GameCore.standaloneFilenameMultiByte));
#else
            OpenSHC::OS::_ucrt_write(
                _fileDescriptor, DAT_GameCore.standaloneFilename, sizeof(DAT_GameCore.standaloneFilename));
#endif
            OpenSHC::OS::_ucrt_write(_fileDescriptor, &DAT_GameCore.mapU3EndInt, sizeof(DAT_GameCore.mapU3EndInt));
        }
        {
            int skirmishDataSize = sizeof(DAT_GameCore.mapU4Int0) + sizeof(DAT_GameCore.mapU4Int1)
                + sizeof(DAT_GameSynchronyState.skirmishAutoSaveEveryMinutes) + sizeof(DAT_GameCore.mapU4Int3_balanced)
                + sizeof(DAT_MinimapViewState.DAT_MapU4B64);
            OpenSHC::OS::_ucrt_write(_fileDescriptor, &skirmishDataSize, sizeof(skirmishDataSize));
            OpenSHC::OS::_ucrt_write(_fileDescriptor, &DAT_GameCore.mapU4Int0, sizeof(DAT_GameCore.mapU4Int0));
            OpenSHC::OS::_ucrt_write(_fileDescriptor, &DAT_GameCore.mapU4Int1, sizeof(DAT_GameCore.mapU4Int1));
            OpenSHC::OS::_ucrt_write(_fileDescriptor, &DAT_GameSynchronyState.skirmishAutoSaveEveryMinutes,
                sizeof(DAT_GameSynchronyState.skirmishAutoSaveEveryMinutes));
            OpenSHC::OS::_ucrt_write(
                _fileDescriptor, &DAT_GameCore.mapU4Int3_balanced, sizeof(DAT_GameCore.mapU4Int3_balanced));
            OpenSHC::OS::_ucrt_write(
                _fileDescriptor, &DAT_MinimapViewState.DAT_MapU4B64, sizeof(DAT_MinimapViewState.DAT_MapU4B64));
        }
        {
            int unknownSize = 0;
            OpenSHC::OS::_ucrt_write(_fileDescriptor, &unknownSize, sizeof(unknownSize));
        }

        this->directorySize = sizeof(this->directorySize) + sizeof(this->directory);
        this->directory.magicNumOfFileType = 172;
        OpenSHC::OS::_ucrt_write(_fileDescriptor, &this->directorySize, sizeof(this->directorySize));
        OpenSHC::OS::_ucrt_write(_fileDescriptor, &this->directory, sizeof(this->directory));

        OpenSHC::OS::_ucrt_write(_fileDescriptor, this->tempMem, this->directory.filePayloadSize);
        OpenSHC::OS::_ucrt_close(_fileDescriptor);
        OpenSHC::OS::_free_base(this->tempMem);
        OpenSHC::OS::_free_base(_tempMem2);
        this->tempMem = NULL;
    }

} // namespace IO
} // namespace OpenSHC
