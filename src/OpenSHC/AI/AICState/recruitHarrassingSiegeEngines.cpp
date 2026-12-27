#include "../AICState.func.hpp"

#include "OpenSHC/AI/AIVState.func.hpp"
#include "OpenSHC/Map/TileMapState.func.hpp"
#include "OpenSHC/Map/Units/TribesState.func.hpp"
#include "OpenSHC/Map/Units/UnitsState.func.hpp"
#include "OpenSHC/AI/AICStateConstants.hpp"
#include "OpenSHC/AI/AIType.hpp"
#include "OpenSHC/AI/AIUnitBehaviourType.hpp"
#include "OpenSHC/AI/Tribes/AITribeIndex.hpp"
#include "OpenSHC/AI/Tribes/AITribeType.hpp"
#include "OpenSHC/Game/Player/Enums/BuildingEntryInfoEnum.hpp"
#include "OpenSHC/Game/Resources/ResourceType.hpp"
#include "OpenSHC/Map/Buildings/BuildingType.hpp"
#include "OpenSHC/Map/Enums/MapOrientation.hpp"
#include "OpenSHC/Map/MappersEnum.hpp"
#include "OpenSHC/Map/Units/SomeTribeBehaviorType.hpp"
#include "OpenSHC/Map/Units/Unit.hpp"
#include "OpenSHC/Map/Units/UnitInstructionType.hpp"
#include "OpenSHC/Map/Units/UnitLogicState.hpp"
#include "OpenSHC/Map/Units/UnitType.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_AIVState.hpp"
#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_TribesState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace AI {

    using OpenSHC::Map::MappersEnum;
    using OpenSHC::WindowsHelper::Enums::BOOLEnum;

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004CD4F0
    // FUNCTION: STRONGHOLDCRUSADER 0x004CD2A0
    void AICState::recruitHarrassingSiegeEngines(int playerID)
    {
        int aiType = DAT_GameState.playerDataArray[playerID].aiType;
        int engineersGuildID = DAT_GameState.playerDataArray[playerID]
                                   .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_ENGINEERSGUILD]
                                   .id;

        if (aiType == OpenSHC::AI::AIT_NULL) {
            return;
        }
        if (DAT_GameState.playerDataArray[playerID].currentResources[OpenSHC::Game::Resources::RT_GOLD]
            < AHSE_MIN_GOLD) {
            return;
        }

        int aicIndex = aiType - 1;
        int harrassingSiegeEnginesMax = this->aics[aicIndex].HarassingSiegeEnginesMax;
        if (harrassingSiegeEnginesMax <= 0) {
            return;
        }

        if (DAT_GameState.playerDataArray[playerID].harrasingEngineRecruitTimeout != 0) {
            --DAT_GameState.playerDataArray[playerID].harrasingEngineRecruitTimeout;
            return;
        }

        if (DAT_GameState.playerDataArray[playerID].harassingSiegeEnginesCount >= harrassingSiegeEnginesMax) {
            return;
        }
        if (DAT_GameState.playerDataArray[playerID].harassingSiegeEngineerCount >= AHSE_MAX_ENGINEERS) {
            return;
        }

        int tribeID
            = DAT_GameState.playerDataArray[playerID].aiTribeIDs[OpenSHC::AI::Tribes::AITI_HARASS_SIEGE_ENGINES];
        BOOLEnum hasEngineers = FALSE;
        if (tribeID != 0
            && DAT_TribesState.tribes[tribeID].uid
                == DAT_GameState.playerDataArray[playerID].aiTribeUIDs[OpenSHC::AI::Tribes::AITI_HARASS_SIEGE_ENGINES]
            && DAT_TribesState.tribes[tribeID].size >= AHSE_ENGINEERS_NEEDED)
            hasEngineers = TRUE;
        if (!hasEngineers) {
            // Not enough engineers yet: recruit one at the engineers guild
            if (!DAT_GameState.playerDataArray[playerID].canStartSpending
                || DAT_GameState.playerDataArray[playerID].currentResources[OpenSHC::Game::Resources::RT_GOLD]
                    < AIER_MIN_GOLD
                || engineersGuildID <= 0
                || DAT_BuildingsState.buildings[engineersGuildID].buildingType
                    != OpenSHC::Map::Buildings::BT_ENGINEERSGUILD) {
                return;
            }

            int unitID
                = DAT_UnitsState.nonEuroRecruit(OpenSHC::Map::Units::UT_E_ENGINEER, engineersGuildID, playerID, 0);
            if (unitID == 0) {
                return;
            }

            // two tests with a call each: one || test loses the match
            if (tribeID == 0) {
                tribeID = DAT_TribesState.createTribeForPlayer(playerID);
            } else if (DAT_TribesState.tribes[tribeID].uid
                != DAT_GameState.playerDataArray[playerID]
                    .aiTribeUIDs[OpenSHC::AI::Tribes::AITI_HARASS_SIEGE_ENGINES]) {
                tribeID = DAT_TribesState.createTribeForPlayer(playerID);
            }

            DAT_GameState.playerDataArray[playerID].aiTribeIDs[OpenSHC::AI::Tribes::AITI_HARASS_SIEGE_ENGINES]
                = tribeID;
            DAT_GameState.playerDataArray[playerID].aiTribeUIDs[OpenSHC::AI::Tribes::AITI_HARASS_SIEGE_ENGINES]
                = DAT_TribesState.tribes[tribeID].uid;
            DAT_TribesState.addUnitToTribe(unitID, tribeID);
            DAT_UnitsState.units[unitID].aiUnitBehaviourType = OpenSHC::AI::AIUBT_HARASS_SIEGE;
        } else {
            // Enough engineers: pick the next siege engine from the AIC list and place its tent
            // the AIC lists eight harassing siege engines, HarassingSiegeEngine1 to HarassingSiegeEngine8
            if (DAT_GameState.playerDataArray[playerID].harrassingSiegeEnginesIndex >= 8) {
                DAT_GameState.playerDataArray[playerID].harrassingSiegeEnginesIndex = 0;
            }
            if ((&this->aics[aicIndex]
                        .HarassingSiegeEngine1)[DAT_GameState.playerDataArray[playerID].harrassingSiegeEnginesIndex]
                == 0) {
                DAT_GameState.playerDataArray[playerID].harrassingSiegeEnginesIndex = 0;
            }

            int engineIndex = DAT_GameState.playerDataArray[playerID].harrassingSiegeEnginesIndex;
            MappersEnum siegeEngineToBuild = (MappersEnum)(&this->aics[aicIndex].HarassingSiegeEngine1)[engineIndex];
            DAT_GameState.playerDataArray[playerID].harrassingSiegeEnginesIndex = engineIndex + 1;

            if (DAT_AIVState.findSpotNearEngineersGuild(playerID) == 0) {
                return;
            }

            DAT_TribesState.tribes[tribeID].tribeType = OpenSHC::AI::Tribes::AITT_ENGINEERS;
            DAT_TribesState.tribes[tribeID].tribeBehaviorType
                = OpenSHC::Map::Units::STBT_0x410_SIEGE_EQUIPMENT_CONSTRUCTION;

            // Place the siege tent (building size 3) at the AIV grid spot; a grid cell is 5 tiles
            DAT_TileMapState.placeBuilding(playerID, DAT_AIVState.buildingApproriateGridXPosition * 5,
                DAT_AIVState.buildingAppropriateGridYPosition * 5, siegeEngineToBuild, 3, OpenSHC::Map::Enums::MO_NONE);
            if (DAT_TileMapState.buildingPlacementFail) {
                return;
            }

            int buildingID = DAT_TileMapState.placedBuildingID;
            DAT_BuildingsState.buildings[buildingID].attackWave = 0;
            DAT_BuildingsState.buildings[buildingID].unknownSiegeTentRelated01 = 2;
            DAT_TribesState.giveTribeAnInstruction(tribeID, OpenSHC::Map::Units::UIT_ASSIGN_ENGINEERS_TO_BUILDING,
                buildingID, DAT_BuildingsState.buildings[buildingID].uid, 0);
        }

        // Point all harassing siege engines at the currently attacked player
        for (int unitID = 1; unitID < DAT_UnitsState.maxUnitCount; unitID++) {
            if (DAT_UnitsState.units[unitID].logicalState != OpenSHC::Map::Units::ULS_INVISIBLE
                && DAT_UnitsState.units[unitID].dying == 0
                && (DAT_UnitsState.units[unitID].unitType == OpenSHC::Map::Units::UT_S_CATAPULT
                    || DAT_UnitsState.units[unitID].unitType == OpenSHC::Map::Units::UT_S_FBALLISTA)
                && DAT_UnitsState.units[unitID].aiUnitBehaviourType == OpenSHC::AI::AIUBT_SIEGE_01) {
                DAT_UnitsState.units[unitID].siegeTargetPlayerID
                    = DAT_GameState.playerDataArray[playerID].attackedPlayerID;
            }
        }

        DAT_GameState.playerDataArray[playerID].harrasingEngineRecruitTimeout = AHSE_RECRUIT_TIMEOUT;
    }

}
}
