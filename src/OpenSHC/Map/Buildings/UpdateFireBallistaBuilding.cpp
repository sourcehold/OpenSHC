#include "../Buildings.func.hpp"

#include "OpenSHC/AI/AICState.func.hpp"
#include "OpenSHC/Map/Buildings/BuildingsState.func.hpp"
#include "OpenSHC/Map/Navigation/DirectionAlgorithmState.func.hpp"
#include "OpenSHC/Map/TileMapState.func.hpp"
#include "OpenSHC/Map/Units/TroopValueState.func.hpp"
#include "OpenSHC/Map/Units/UnitsState.func.hpp"
#include "OpenSHC/Synchrony/GameSynchronyState.func.hpp"
#include "OpenSHC/AI/AIUnitBehaviourType.hpp"
#include "OpenSHC/Game/Player/Enums/BuildingEntryInfoEnum.hpp"
#include "OpenSHC/Map/Buildings/BuildingLogicalState.hpp"
#include "OpenSHC/Map/Buildings/BuildingsStateConstants.hpp"
#include "OpenSHC/Map/BuildingsConstants.hpp"
#include "OpenSHC/Map/Units/States/UnitState.hpp"
#include "OpenSHC/Map/Units/UnitInstructionType.hpp"
#include "OpenSHC/Map/Units/UnitType.hpp"
#include "OpenSHC/UI/Enums/MenuViewType.hpp"

#include "OpenSHC/Globals/DAT_AICState.hpp"
#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_CurrentBuildingID.hpp"
#include "OpenSHC/Globals/DAT_DirectionAlgorithmState.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_TroopValueState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace Map {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0041E250
    // FUNCTION: STRONGHOLDCRUSADER 0x0041E240
    void Buildings::UpdateFireBallistaBuilding()
    {
        int const owner = DAT_BuildingsState.buildings[DAT_CurrentBuildingID].owner;
        // nof_tribes is declared byte, but the original reads it signed
        if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].attackWave > 0
            && DAT_GameSynchronyState.currentGameMode == 0
            && (char)DAT_TroopValueState.attackInfo
                    .nof_tribes[DAT_BuildingsState.buildings[DAT_CurrentBuildingID].attackWave]
                <= 0) {
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].logicalState = OpenSHC::Map::Buildings::BLS_REMOVE;
        }
        if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].oldVisualActiveState == -1) {
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].buildingIsVisuallyActive = 1;
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].renderColorPlayerID
                = DAT_BuildingsState.buildings[DAT_CurrentBuildingID].owner;
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].renderAnimation = 1;
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].displayOwnerFlag = 0;
            if (DAT_GameSynchronyState.currentPlayerFullIDArray[owner] != -1) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationFrame = 1;
            } else if (DAT_GameSynchronyState.getLordTypeForPlayer(owner) == 0) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationFrame = 3;
            } else {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationFrame = 2;
            }
            DAT_TileMapState.updateBuildingGraphicsLayer(DAT_CurrentBuildingID);
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].oldVisualActiveState = 0;
        }
        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].buildingProgress
            += DAT_BuildingsState.buildings[DAT_CurrentBuildingID].currentEmployeeCount;
        if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].buildingProgress <= Buildings::SEBT_FIRE_BALLISTA) {
            return;
        }
        int const unitID = DAT_UnitsState.spawnUnit(DAT_BuildingsState.buildings[DAT_CurrentBuildingID].owner,
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].owner,
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].x * 8,
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].y * 8,
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].terrainHeight, OpenSHC::Map::Units::UT_S_FBALLISTA);
        if (unitID == 0) {
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].buildingProgress
                -= DAT_BuildingsState.buildings[DAT_CurrentBuildingID].currentEmployeeCount;
            return;
        }
        DAT_AICState.generateSiegeCreationInformation(
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].owner, DAT_CurrentBuildingID, unitID);
        if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].currentEmployeeCount != Buildings::SECR_FIRE_BALLISTA) {
            for (int i = 0; i < DAT_BuildingsState.buildings[DAT_CurrentBuildingID].currentEmployeeCount; ++i) {
                int const workerID = DAT_BuildingsState.buildings[DAT_CurrentBuildingID].workerID[i];
                DAT_UnitsState.units[workerID].state.generic = OpenSHC::Map::Units::States::US_FADE_IN_OR_OUT;
                DAT_UnitsState.units[workerID].disappearFadeAlphaCountdown = 32;
                DAT_UnitsState.units[workerID].engineerManningSiegeStateRef_checkType = 254;
                DAT_UnitsState.units[workerID].cachedState.generic = 0;
                DAT_UnitsState.units[workerID].totalSizeOfPathPlan = 0;
                DAT_UnitsState.units[workerID].movementCooldown = 0;
                DAT_UnitsState.resetUnitMovementState(workerID);
                DAT_UnitsState.units[workerID].targetingType = OpenSHC::Map::Units::UIT_MAN_SIEGE_EQUIPMENT;
                DAT_UnitsState.units[workerID].targetedUnitID__OR__engineerMannedSiegeEngineRef = unitID;
                if (DAT_UnitsState.units[workerID].aiUnitBehaviourType == OpenSHC::AI::AIUBT_HARASS_SIEGE) {
                    DAT_UnitsState.units[unitID].aiUnitBehaviourType = OpenSHC::AI::AIUBT_SIEGE_01;
                }
            }
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].currentEmployeeCount = 0;
        } else {
            if (DAT_UnitsState.units[DAT_BuildingsState.buildings[DAT_CurrentBuildingID].workerID[0]]
                    .aiUnitBehaviourType
                == OpenSHC::AI::AIUBT_HARASS_SIEGE) {
                DAT_UnitsState.units[unitID].aiUnitBehaviourType = OpenSHC::AI::AIUBT_SIEGE_01;
            }
            for (int i = 0; i != Buildings::SECR_FIRE_BALLISTA; ++i) {
                DAT_UnitsState.units[DAT_BuildingsState.buildings[DAT_CurrentBuildingID].workerID[i]].state.engineer
                    = OpenSHC::Map::Units::States::USEN_CREWING_SIEGE_ENGINE;
            }
        }
        DAT_DirectionAlgorithmState.calculatePreferredRelativeOrientation(DAT_UnitsState.units[unitID].x,
            DAT_UnitsState.units[unitID].y,
            DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_CAMPGROUND]
                .xEntry,
            DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_CAMPGROUND]
                .yEntry);
        if (DAT_GameSynchronyState.currentPlayerFullIDArray[owner] == -1
            && DAT_GameSynchronyState.currentAIArray[owner] == 0) {
            DAT_UnitsState.units[unitID].facingDirection = DAT_DirectionAlgorithmState.orientation;
        } else {
            DAT_UnitsState.units[unitID].facingDirection = 0;
            if (DAT_GameState.playerDataArray[owner].buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_KEEP].id
                == 0) {
                DAT_GameState.playerDataArray[owner].availableCows += 2;
            }
        }
        // AI tribe type 24 and unit logic state 5 have no constants.
        DAT_TroopValueState.addUnitToNewTribe(unitID, DAT_BuildingsState.buildings[DAT_CurrentBuildingID].attackWave,
            (OpenSHC::AI::Tribes::AITribeType)24, owner);
        DAT_UnitsState.units[unitID].logicalState = 5;
        DAT_UnitsState.units[unitID].unknownSiegeTentRelated02
            = DAT_BuildingsState.buildings[DAT_CurrentBuildingID].unknownSiegeTentRelated01 + 1;
        short const employeeCount = DAT_BuildingsState.buildings[DAT_CurrentBuildingID].currentEmployeeCount;
        for (int i = 0; i < employeeCount; ++i) {
            DAT_UnitsState.units[unitID].manningEngineerRef[i]
                = DAT_BuildingsState.buildings[DAT_CurrentBuildingID].workerID[i];
            DAT_UnitsState.units[unitID].manningEngineerUIDRef[i]
                = DAT_BuildingsState.buildings[DAT_CurrentBuildingID].workerUID[i];
        }
        DAT_UnitsState.units[unitID].digTileX__OR__countCurrentlyManningEnginers__OR__forCowsRandomBelow300
            = employeeCount;
        if (DAT_GameCore.currentMenuViewType == OpenSHC::UI::Enums::MVT_BUILDING_AND_STATUS_MENU
            && DAT_CurrentBuildingID == DAT_BuildingsState.menuSelectedBuildingID) {
            DAT_BuildingsState.selectBuiltSiegeEngineCountdown = 2;
            DAT_BuildingsState.builtSiegeEngineUnitID = unitID;
        }
        DAT_TileMapState.showNoRubbleWhenDestroyingBuilding = 1;
        DAT_BuildingsState.destroyBuilding(DAT_CurrentBuildingID);
    }

}
}
