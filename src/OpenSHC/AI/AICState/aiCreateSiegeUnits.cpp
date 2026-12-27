#include "../AICState.func.hpp"

#include "OpenSHC/Map/Buildings/BuildingsState.func.hpp"
#include "OpenSHC/Map/Navigation/PathFindingState.func.hpp"
#include "OpenSHC/Map/TileMapState.func.hpp"
#include "OpenSHC/Map/Units/TribesState.func.hpp"
#include "OpenSHC/Map/Units/UnitsState.func.hpp"
#include "OpenSHC/AI/AICStateConstants.hpp"
#include "OpenSHC/AI/AIType.hpp"
#include "OpenSHC/AI/Tribes/AITribeType.hpp"
#include "OpenSHC/Game/Player/Enums/BuildingEntryInfoEnum.hpp"
#include "OpenSHC/Game/Resources/ResourceType.hpp"
#include "OpenSHC/Map/Buildings/BuildingType.hpp"
#include "OpenSHC/Map/MappersEnum.hpp"
#include "OpenSHC/Map/Units/SomeTribeBehaviorType.hpp"
#include "OpenSHC/Map/Units/UnitInstructionType.hpp"
#include "OpenSHC/Map/Units/UnitType.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_PathFindingState.hpp"
#include "OpenSHC/Globals/DAT_SkirmishDefinedData.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_TribesState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace AI {

    using OpenSHC::Map::MappersEnum;
    using OpenSHC::Map::Buildings::BuildingType;
    using OpenSHC::Map::Units::UnitType;

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004D23B0
    // FUNCTION: STRONGHOLDCRUSADER 0x004D2000
    void AICState::aiCreateSiegeUnits(int playerID)
    {
        if (DAT_GameState.playerDataArray[playerID].aiType == OpenSHC::AI::AIT_NULL)
            return;
        int aicIndex = DAT_GameState.playerDataArray[playerID].aiType - 1;
        int guildID = DAT_GameState.playerDataArray[playerID]
                          .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_ENGINEERSGUILD]
                          .id;
        if (guildID <= 0)
            return;
        if (DAT_BuildingsState.buildings[guildID].buildingType != OpenSHC::Map::Buildings::BT_ENGINEERSGUILD)
            return;
        if (!DAT_GameState.playerDataArray[playerID].canStartSpending)
            return;

        for (int siegeIndex = 0; siegeIndex < countof(DAT_SkirmishDefinedData.SiegeEngineMetaInfoArray); ++siegeIndex) {
            int siegeUnitType = DAT_SkirmishDefinedData.SiegeEngineMetaInfoArray[siegeIndex].unitType;
            int locationCount = DAT_GameState.playerDataArray[playerID].aivUnitLocationSlotLocationCount
                                    [DAT_SkirmishDefinedData.SiegeEngineMetaInfoArray[siegeIndex].slot];
            int i = 0;
            // only the slot's first locations are used
            if (locationCount > ADSE_MAX_LOCATIONS)
                locationCount = ADSE_MAX_LOCATIONS;
            else if (locationCount <= 0)
                continue;

            // a while: with the step in a for header the function loses the match
            while (i < locationCount) {
                int index = i;
                i++;
                int location
                    = DAT_GameState.playerDataArray[playerID]
                          .aivUnitLocationSlots[DAT_SkirmishDefinedData.SiegeEngineMetaInfoArray[siegeIndex].slot]
                                               [index];
                if (location <= 0)
                    continue;

                int building = DAT_TileMapState.BuildingLayer[location];
                int unitID
                    = DAT_GameState.playerDataArray[playerID].aiSiegeCreationInformation[siegeIndex][index].unitID;
                int uid = DAT_GameState.playerDataArray[playerID].aiSiegeCreationInformation[siegeIndex][index].uid;
                int buildingID
                    = DAT_GameState.playerDataArray[playerID].aiSiegeCreationInformation[siegeIndex][index].buildingID;

                if (unitID != 0 && DAT_UnitsState.units[unitID].uid != uid) {
                    DAT_GameState.playerDataArray[playerID].aiSiegeCreationInformation[siegeIndex][index].unitID = 0;
                    DAT_GameState.playerDataArray[playerID].aiSiegeCreationInformation[siegeIndex][index].uid = 0;
                    DAT_GameState.playerDataArray[playerID].aiSiegeCreationInformation[siegeIndex][index].delay = 0;
                    DAT_GameState.playerDataArray[playerID].aiSiegeCreationInformation[siegeIndex][index].unknown = 0;
                    DAT_GameState.playerDataArray[playerID].aiSiegeCreationInformation[siegeIndex][index].buildingID
                        = 0;
                    continue;
                }
                if (buildingID != 0 && DAT_BuildingsState.buildings[buildingID].uid != uid) {
                    DAT_GameState.playerDataArray[playerID].aiSiegeCreationInformation[siegeIndex][index].unitID = 0;
                    DAT_GameState.playerDataArray[playerID].aiSiegeCreationInformation[siegeIndex][index].uid = 0;
                    DAT_GameState.playerDataArray[playerID].aiSiegeCreationInformation[siegeIndex][index].delay = 0;
                    DAT_GameState.playerDataArray[playerID].aiSiegeCreationInformation[siegeIndex][index].unknown = 0;
                    DAT_GameState.playerDataArray[playerID].aiSiegeCreationInformation[siegeIndex][index].buildingID
                        = 0;
                    continue;
                }

                if (unitID == 0 && buildingID == 0) {
                    // entries 0 and 1 spawn their unit on a tower, entries 2 and 3 place a building
                    if (building != 0) {
                        if (siegeIndex >= 2)
                            continue;
                        if (DAT_BuildingsState.buildings[building].buildingType != OpenSHC::Map::Buildings::BT_TOWER4
                            && DAT_BuildingsState.buildings[building].buildingType
                                != OpenSHC::Map::Buildings::BT_TOWER5)
                            continue;
                    } else {
                        if (siegeIndex < 2)
                            continue;
                    }

                    int requiredGold
                        = DAT_BuildingsState
                              .buildingCosts[DAT_SkirmishDefinedData.SiegeEngineMetaInfoArray[siegeIndex].buildingType]
                              .requiredGold;
                    if (requiredGold
                        > DAT_GameState.playerDataArray[playerID].currentResources[Game::Resources::RT_GOLD]
                            + this->aics[aicIndex].defSiegeEngineGoldThreshold)
                        continue;
                    DAT_GameState.playerDataArray[playerID].aiSiegeCreationInformation[siegeIndex][index].delay++;
                    if (DAT_GameState.playerDataArray[playerID].aiSiegeCreationInformation[siegeIndex][index].delay
                        < this->aics[aicIndex].defSiegeEngineBuildDelay)
                        continue;

                    int y = DAT_ViewportRenderState.tileTranslationMatrix_YComponent[location];
                    int x = location - DAT_ViewportRenderState.translationMatrix[y].addXgetTile;
                    if (siegeIndex < 2) {
                        int spawnedUnitID = DAT_UnitsState.spawnUnit(playerID, playerID, x * 8 + 4, y * 8 + 4,
                            DAT_BuildingsState.buildings[building].terrainHeight, (UnitType)siegeUnitType);
                        DAT_GameState.playerDataArray[playerID].aiSiegeCreationInformation[siegeIndex][index].unitID
                            = spawnedUnitID;
                        DAT_GameState.playerDataArray[playerID].aiSiegeCreationInformation[siegeIndex][index].uid
                            = DAT_UnitsState.units[spawnedUnitID].uid;
                        DAT_GameState.playerDataArray[playerID].aiSiegeCreationInformation[siegeIndex][index].buildingID
                            = 0;
                        DAT_BuildingsState.processPlacementResourceLossForBuildingType(playerID,
                            (BuildingType)DAT_SkirmishDefinedData.SiegeEngineMetaInfoArray[siegeIndex].buildingType, 0);
                    } else {
                        DAT_TileMapState.placeBuilding(playerID, x, y,
                            (MappersEnum)(ushort)DAT_SkirmishDefinedData.SiegeEngineMetaInfoArray[siegeIndex]
                                .commandBuildingType,
                            3, 15);
                        if (!DAT_TileMapState.buildingPlacementFail) {
                            DAT_GameState.playerDataArray[playerID].currentResources[Game::Resources::RT_GOLD]
                                -= requiredGold;
                            int placedBuildingID = DAT_TileMapState.placedBuildingID;
                            DAT_GameState.playerDataArray[playerID].aiSiegeCreationInformation[siegeIndex][index].unitID
                                = 0;
                            DAT_GameState.playerDataArray[playerID].aiSiegeCreationInformation[siegeIndex][index].uid
                                = DAT_BuildingsState.buildings[placedBuildingID].uid;
                            DAT_GameState.playerDataArray[playerID]
                                .aiSiegeCreationInformation[siegeIndex][index]
                                .buildingID = placedBuildingID;
                        }
                    }
                    DAT_GameState.playerDataArray[playerID].aiSiegeCreationInformation[siegeIndex][index].delay = 0;
                    return;
                }
                if (buildingID != 0) {
                    int requiredEngineers = DAT_BuildingsState.getRequiredEngineerCountForSiegeBuilding(buildingID);
                    if (DAT_BuildingsState.buildings[buildingID].currentEmployeeCount == requiredEngineers)
                        continue;
                    if (DAT_GameState.playerDataArray[playerID].idleEngineerCount >= requiredEngineers) {
                        int tribeID = this->assignRequiredIdleEngineersToNewTribe(playerID, requiredEngineers);
                        DAT_TribesState.tribes[tribeID].tribeType = OpenSHC::AI::Tribes::AITT_ENGINEERS;
                        DAT_TribesState.tribes[tribeID].tribeBehaviorType
                            = OpenSHC::Map::Units::STBT_0x410_SIEGE_EQUIPMENT_CONSTRUCTION;
                        DAT_TribesState.giveTribeAnInstruction(tribeID,
                            OpenSHC::Map::Units::UIT_ASSIGN_ENGINEERS_TO_BUILDING, buildingID,
                            DAT_BuildingsState.buildings[buildingID].uid, 0);
                        return;
                    }
                    DAT_GameState.playerDataArray[playerID].isEngineerRequired = TRUE;
                    continue;
                }

                int remainingEngineers = DAT_UnitsState.getRemainingRequiredEngineers(unitID);
                if (remainingEngineers <= 0)
                    continue;
                if (DAT_GameState.playerDataArray[playerID].idleEngineerCount < remainingEngineers) {
                    DAT_GameState.playerDataArray[playerID].isEngineerRequired = TRUE;
                    continue;
                }
                int tribeID = this->assignRequiredIdleEngineersToNewTribe(playerID, remainingEngineers);
                int unitArea = DAT_TileMapState.PathConnectionLayer[DAT_UnitsState.units[unitID].tile];
                int targetUnitID = DAT_TribesState.tribes[tribeID].selectionTargetUnitID;
                if (targetUnitID == 0)
                    continue;
                int targetArea = DAT_TileMapState.PathConnectionLayer[DAT_UnitsState.units[targetUnitID].tile];
                if (DAT_PathFindingState.calculateCanPlayerUnitsNavigateToAreaFromArea(
                        playerID, unitArea, targetArea, 0)
                    == 0)
                    continue;
                DAT_TribesState.tribes[tribeID].tribeType = OpenSHC::AI::Tribes::AITT_ENGINEERS;
                DAT_TribesState.tribes[tribeID].tribeBehaviorType = OpenSHC::Map::Units::STBT_0x41c;
                DAT_UnitsState.relayTribeInstruction(
                    tribeID, OpenSHC::Map::Units::UIT_MAN_SIEGE_EQUIPMENT, unitID, DAT_UnitsState.units[unitID].uid, 0);
                return;
            }
        }
    }

}
}
