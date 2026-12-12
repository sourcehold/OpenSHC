#include "../MapPropertiesState.func.hpp"

#include "OpenSHC/AI/AICState.func.hpp"
#include "OpenSHC/Audio/MSS/SoundSystem.func.hpp"
#include "OpenSHC/Game/GameCore.func.hpp"
#include "OpenSHC/Game/GameStateStructures.func.hpp"
#include "OpenSHC/IO/FilePackager.func.hpp"
#include "OpenSHC/IO/ResourceManager.func.hpp"
#include "OpenSHC/Map/TileMapState.func.hpp"
#include "OpenSHC/Map/Units/TribesState.func.hpp"
#include "OpenSHC/Map/Units/TroopValueState.func.hpp"
#include "OpenSHC/Map/Units/UnitsState.func.hpp"
#include "OpenSHC/Rendering/Bink/AIMessageQueue.func.hpp"
#include "OpenSHC/AI/Siege/SiegeUnitCounts.hpp"
#include "OpenSHC/Game/GameMode2.hpp"
#include "OpenSHC/Game/GameMode2Int.hpp"
#include "OpenSHC/Game/Resources/ResourceType.hpp"
#include "OpenSHC/IO/FileResourceType.hpp"
#include "OpenSHC/Map/Units/UnitLogicState.hpp"
#include "OpenSHC/Map/Units/UnitType.hpp"
#include "OpenSHC/Map/Units/UnitTypeShort.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_AICState.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_MapDefinedData.hpp"
#include "OpenSHC/Globals/DAT_MapPropertiesState.hpp"
#include "OpenSHC/Globals/DAT_ResourceManager.hpp"
#include "OpenSHC/Globals/DAT_SoundSystemState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_TribesState.hpp"
#include "OpenSHC/Globals/DAT_TroopValueState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"
#include "OpenSHC/Globals/DAT_VideoBikQueue.hpp"
#include "OpenSHC/Globals/FilePackagerObj.hpp"
#include "OpenSHC/Globals/TIME_ReceivedMessage_2.hpp"

namespace OpenSHC {
namespace Map {

    using Game::GameMode2Int;

    // FUNCTION: STRONGHOLDCRUSADER 0x004C62C0
    void MapPropertiesState::loadMap(char* mapName)
    {
        // reading the map overwrites these, so they are kept across it
        GameMode2Int const gameMode = DAT_GameCore::instance.gameMode_2;
        int const missionNumber = DAT_GameCore::instance.missionNumber1to20;
        int const difficulty = DAT_GameState::instance.mapAndTime.difficulty;
        int const playerSlotID = DAT_GameSynchronyState::instance.currentPlayerSlotID;
        int const xbowProducible = DAT_GameCore::instance.xbowProducible_logic;
        int const pikeProducible = DAT_GameCore::instance.pikeProducible_logic;
        int const swordProducible = DAT_GameCore::instance.swordProducible_logic;
        int const bowProducible = DAT_GameCore::instance.bowProducible_logic;
        int const spearProducible = DAT_GameCore::instance.spearProducible_logic;
        int const maceProducible = DAT_GameCore::instance.maceProducible_logic;
        int const jester = DAT_GameState::instance.mapAndTime.unitJesterRelated;
        int const lady = DAT_GameState::instance.mapAndTime.unitLadyRelated;
        // a byte buffer: the original has a security cookie, and these two sit right under it
        char savedFields[8];
        memcpy(savedFields, DAT_GameState::instance.mapAndTime.hintRevealed, sizeof(savedFields));
        MACRO_CALL_MEMBER(Game::GameStateStructures_Func::resetTeams, DAT_GameState::ptr)();
        MACRO_CALL_MEMBER(Map::TileMapState_Func::setupAllMapSections, DAT_TileMapState::ptr)();
        MACRO_CALL_MEMBER(IO::ResourceManager_Func::resolveResourceFileName, DAT_ResourceManager::ptr)(
            IO::FRT_MAPS, mapName);
        MACRO_CALL_MEMBER(IO::FilePackager_Func::readMapOrSavFile, FilePackagerObj::ptr)(
            DAT_MapDefinedData::instance.MapSectionAddressArray);
        MACRO_CALL_MEMBER(Audio::MSS::SoundSystem_Func::mapLoadingAndLaunchGameRelated1, DAT_SoundSystemState::ptr)();
        DAT_GameCore::instance.gameMode_2 = gameMode;
        DAT_GameCore::instance.mapTimeInTicks = 1;
        DAT_GameCore::instance.section1127 = 1;
        DAT_GameCore::instance.missionNumber1to20 = missionNumber;
        DAT_GameState::instance.mapAndTime.difficulty = difficulty;
        DAT_GameCore::instance.xbowProducible_logic = xbowProducible;
        DAT_GameCore::instance.pikeProducible_logic = pikeProducible;
        DAT_GameCore::instance.swordProducible_logic = swordProducible;
        DAT_GameCore::instance.bowProducible_logic = bowProducible;
        DAT_GameCore::instance.spearProducible_logic = spearProducible;
        DAT_GameCore::instance.maceProducible_logic = maceProducible;
        if (missionNumber == 1) {
            // the first mission hands up to eight of the player's archers to player 3
            int left = 8;
            for (int i = 1; i < countof(DAT_UnitsState::instance.units); i++) {
                if (DAT_UnitsState::instance.units[i].logicalState != Map::Units::ULS_INVISIBLE
                    && DAT_UnitsState::instance.units[i].unitType == Map::Units::UT_E_ARCHER
                    && DAT_UnitsState::instance.units[i].owner == 1) {
                    --left;
                    DAT_UnitsState::instance.units[i].calculatedOwnerPlayerIndex = 3;
                    if (left == 0) {
                        break;
                    }
                }
            }
        }
        DAT_GameState::instance.mapAndTime.unitJesterRelated = (short)jester;
        DAT_GameState::instance.mapAndTime.unitLadyRelated = (short)lady;
        for (int i = 0; i < countof(DAT_GameSynchronyState::instance.currentPlayerFullIDArray); i++) {
            DAT_GameSynchronyState::instance.currentPlayerFullIDArray[i] = -1;
        }
        DAT_GameSynchronyState::instance.currentPlayerSlotID = playerSlotID;
        // restored in two halves around the slot write, as the original orders the stores
        memcpy(&DAT_GameState::instance.mapAndTime.hintRevealed[0], &savedFields[0], sizeof(savedFields) / 2);
        DAT_GameSynchronyState::instance.currentPlayerFullIDArray[playerSlotID] = 1;
        memcpy(&DAT_GameState::instance.mapAndTime.hintRevealed[4], &savedFields[4], sizeof(savedFields) / 2);
        for (int i = 1; i < countof(DAT_GameState::instance.playerDataArray); i++) {
            DAT_GameState::instance.playerDataArray[i].tacticalPowersBarLevel = 0;
        }
        DAT_GameCore::instance.isTimeHalted = FALSE;
        DAT_GameCore::instance.section1095 = 0;
        strcpy((char*)this->SEC_Section1089, mapName);
        if (DAT_GameCore::instance.gameMode_2 == Game::GM_CAMPAIGN_MISSION) {
            MACRO_CALL_MEMBER(Game::GameCore_Func::removeJesterAndLadyUnitsInCertainMissions, DAT_GameCore::ptr)();
        } else if (DAT_GameCore::instance.gameMode_2 == Game::GM_ECONOMIC_CAMPAIGN_SH1) {
            MACRO_CALL_MEMBER(Game::GameCore_Func::removeLadyAndJester, DAT_GameCore::ptr)();
        }
        for (int event = 0; event < countof(this->SEC_EventsExtra); event++) {
            for (int condition = 0; condition < countof(this->SEC_EventsExtra[event].conditionIsTrue); condition++) {
                this->SEC_EventsExtra[event].conditionIsTrue[condition] = 0;
            }
        }
        DAT_GameState::instance.mapAndTime.month = this->SEC_StartingMonth;
        DAT_GameState::instance.mapAndTime.year = this->SEC_StartingYear;
        if (DAT_GameCore::instance.missionNumber1to20 >= 16 && DAT_GameCore::instance.missionNumber1to20 <= 20) {
            MACRO_CALL_MEMBER(Map::MapPropertiesState_Func::adjustEventMonthAndYearForSection1047, this)();
        }
        // the start goods only apply when the events left the start date alone
        if (DAT_GameState::instance.mapAndTime.month == this->SEC_StartingMonth
            && DAT_GameState::instance.mapAndTime.year == this->SEC_StartingYear) {
            for (int i = 0; i < countof(DAT_GameState::instance.mapAndTime.startGoods); i++) {
                DAT_GameState::instance.mapAndTime.startGoods[i] = this->SEC_StartingResources[i];
            }
            DAT_GameState::instance.mapAndTime.startGoods[Game::Resources::RT_PITCH]
                = DAT_GameState::instance.mapAndTime.startGoods[Game::Resources::RT_PARTIALPITCH];
            DAT_GameState::instance.mapAndTime.startGoods[Game::Resources::RT_PARTIALPITCH] = 0;
            // SiegeUnitCounts names the 20 ints of the map's siege information; they are copied as one array
            int* const siegeInformation = (int*)&DAT_GameState::instance.mapAndTime.siegeInformation;
            for (int i = 0; i < countof(this->SEC_SiegeInformation); i++) {
                siegeInformation[i] = this->SEC_SiegeInformation[i];
            }
            DAT_GameState::instance.mapAndTime.startingPopularity = this->SEC_StartingPopularity * 10;
            MACRO_CALL_MEMBER(Game::GameStateStructures_Func::setMonthAndYear, DAT_GameState::ptr)(
                this->SEC_StartingMonth, this->SEC_StartingYear);
        }
        this->SEC_Section1080 = 0;
        this->SEC_Section1081 = FALSE;
        MACRO_CALL_MEMBER(Map::Units::TribesState_Func::countDeerEfficiently, DAT_TribesState::ptr)();
        MACRO_CALL_MEMBER(Map::TileMapState_Func::prepareMap, DAT_TileMapState::ptr)();
        MACRO_CALL_MEMBER(Game::GameStateStructures_Func::clearEnemyRelatedStructures, DAT_GameState::ptr)();
        DAT_UnitsState::instance.lastSelectedUnitID = 0;
        MACRO_CALL_MEMBER(Map::Units::UnitsState_Func::deselectAllUnitsOneByOne, DAT_UnitsState::ptr)();
        MACRO_CALL_MEMBER(Map::Units::UnitsState_Func::clearSelectionCountsAndPlayerIDs, DAT_UnitsState::ptr)();
        // the original reads the global instance here rather than this
        DAT_GameState::instance.mapAndTime.euroRecruitable[0]
            = DAT_MapPropertiesState::instance.barracksRecruitability.recruitability.archers;
        DAT_GameState::instance.mapAndTime.euroRecruitable[1]
            = DAT_MapPropertiesState::instance.barracksRecruitability.recruitability.crossbowmen;
        DAT_GameState::instance.mapAndTime.euroRecruitable[2]
            = DAT_MapPropertiesState::instance.barracksRecruitability.recruitability.spearmen;
        DAT_GameState::instance.mapAndTime.euroRecruitable[3]
            = DAT_MapPropertiesState::instance.barracksRecruitability.recruitability.pikemen;
        DAT_GameState::instance.mapAndTime.euroRecruitable[4]
            = DAT_MapPropertiesState::instance.barracksRecruitability.recruitability.macemen;
        DAT_GameState::instance.mapAndTime.euroRecruitable[5]
            = DAT_MapPropertiesState::instance.barracksRecruitability.recruitability.swordsmen;
        DAT_GameState::instance.mapAndTime.euroRecruitable[6]
            = DAT_MapPropertiesState::instance.barracksRecruitability.recruitability.knights;
        for (int i = 0; i < countof(DAT_MapPropertiesState::instance.SEC_MercRecruitable); i++) {
            DAT_GameState::instance.mapAndTime.mercRecruitable[i]
                = DAT_MapPropertiesState::instance.SEC_MercRecruitable[i];
        }
        DAT_GameState::instance.mapAndTime.euroRecruitableCopy_index_0 = 0;
        DAT_GameState::instance.mapAndTime.euroRecruitableCopy_index_1_b = 0;
        DAT_GameState::instance.mapAndTime.euroRecruitableCopy_index_2 = 0;
        DAT_GameState::instance.mapAndTime.euroRecruitableCopy_index_3_b = 0;
        DAT_GameState::instance.mapAndTime.euroRecruitableCopy_index_4 = 0;
        DAT_GameState::instance.mapAndTime.euroRecruitableCopy_index_6_a = 0;
        DAT_GameState::instance.mapAndTime.euroRecruitableCopy_index_1_a = 0;
        DAT_GameState::instance.mapAndTime.euroRecruitableCopy_index_3_a_and_6_b = 0;
        DAT_GameState::instance.mapAndTime.euroRecruitableCopy_index_6_c = 0;
        if (DAT_GameState::instance.mapAndTime.euroRecruitable[0] != 0) {
            DAT_GameState::instance.mapAndTime.euroRecruitableCopy_index_0 = 1;
        }
        if (DAT_GameState::instance.mapAndTime.euroRecruitable[1] != 0) {
            DAT_GameState::instance.mapAndTime.euroRecruitableCopy_index_1_b = 1;
            DAT_GameState::instance.mapAndTime.euroRecruitableCopy_index_1_a = 1;
        }
        if (DAT_GameState::instance.mapAndTime.euroRecruitable[2] != 0) {
            DAT_GameState::instance.mapAndTime.euroRecruitableCopy_index_2 = 1;
        }
        if (DAT_GameState::instance.mapAndTime.euroRecruitable[3] != 0) {
            DAT_GameState::instance.mapAndTime.euroRecruitableCopy_index_3_b = 1;
            DAT_GameState::instance.mapAndTime.euroRecruitableCopy_index_3_a_and_6_b = 1;
        }
        if (DAT_GameState::instance.mapAndTime.euroRecruitable[4] != 0) {
            DAT_GameState::instance.mapAndTime.euroRecruitableCopy_index_4 = 1;
            DAT_GameState::instance.mapAndTime.euroRecruitableCopy_index_1_a = 1;
        }
        if (DAT_GameState::instance.mapAndTime.euroRecruitable[5] != 0) {
            DAT_GameState::instance.mapAndTime.euroRecruitableCopy_index_6_a = 1;
            DAT_GameState::instance.mapAndTime.euroRecruitableCopy_index_3_a_and_6_b = 1;
        }
        if (DAT_GameState::instance.mapAndTime.euroRecruitable[6] != 0) {
            DAT_GameState::instance.mapAndTime.euroRecruitableCopy_index_6_a = 1;
            DAT_GameState::instance.mapAndTime.euroRecruitableCopy_index_3_a_and_6_b = 1;
            DAT_GameState::instance.mapAndTime.euroRecruitableCopy_index_6_c = 1;
        }
        DAT_GameState::instance.mapAndTime.countUpTo201 = 0;
        DAT_GameState::instance.mapAndTime.cathedralRelated1 = 0;
        MACRO_CALL_MEMBER(Map::MapPropertiesState_Func::importTradingCosts, this)();
        MACRO_CALL_MEMBER(Map::Units::TroopValueState_Func::clearAttackInfo, DAT_TroopValueState::ptr)();
        MACRO_CALL_MEMBER(AI::AICState_Func::recomputeAIZonerLayer, DAT_AICState::ptr)();
        MACRO_CALL_MEMBER(Map::TileMapState_Func::setSignpostDistanceForCampaignMission, DAT_TileMapState::ptr)();
        MACRO_CALL_MEMBER(Rendering::Bink::AIMessageQueue_Func::playNextStoredBinkVideo, DAT_VideoBikQueue::ptr)();
        DAT_GameCore::instance.xbowProducible_logic = DAT_MapPropertiesState::instance.SEC_XbowProducible_save;
        DAT_GameCore::instance.bowProducible_logic = DAT_MapPropertiesState::instance.SEC_BowProducible_save;
        DAT_GameCore::instance.pikeProducible_logic = DAT_MapPropertiesState::instance.SEC_PikeProducible_save;
        DAT_GameCore::instance.spearProducible_logic = DAT_MapPropertiesState::instance.SEC_SpearProducible_save;
        DAT_GameCore::instance.swordProducible_logic = DAT_MapPropertiesState::instance.SEC_SwordProducible_save;
        DAT_GameCore::instance.maceProducible_logic = DAT_MapPropertiesState::instance.SEC_MaceProducible_save;
        DAT_GameCore::instance.timeSum_2 = timeGetTime();
        DAT_GameCore::instance.gameDuration = 0;
        TIME_ReceivedMessage_2::instance = 0;
    }

}
}
