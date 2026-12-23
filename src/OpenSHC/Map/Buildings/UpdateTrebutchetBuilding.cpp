#include "../Buildings.func.hpp"

#include "OpenSHC/AI/AICState.func.hpp"
#include "OpenSHC/Map/Buildings/BuildingsState.func.hpp"
#include "OpenSHC/Map/Navigation/DirectionAlgorithmState.func.hpp"
#include "OpenSHC/Map/Navigation/PathFindingState.func.hpp"
#include "OpenSHC/Map/TileMapState.func.hpp"
#include "OpenSHC/Map/Units/TroopValueState.func.hpp"
#include "OpenSHC/Map/Units/UnitsState.func.hpp"
#include "OpenSHC/Random/RNG.func.hpp"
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
#include "OpenSHC/Globals/DAT_AttackInfoDefinedData.hpp"
#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_CurrentBuildingID.hpp"
#include "OpenSHC/Globals/DAT_DirectionAlgorithmState.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_PathFindingState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_TroopValueState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"
#include "OpenSHC/Globals/SEC_RNG.hpp"

namespace OpenSHC {
namespace Map {

    using OpenSHC::Game::Player::Enums::BEIE_CAMPGROUND;
    using OpenSHC::Game::Player::Enums::BEIE_KEEP;

    // FUNCTION: STRONGHOLDCRUSADER 0x0041F7C0
    void Buildings::UpdateTrebutchetBuilding()
    {
        int const owner = DAT_BuildingsState.buildings[DAT_CurrentBuildingID].owner;
        // nof_tribes is declared byte, but the original reads it signed
        int const attackWave = DAT_BuildingsState.buildings[DAT_CurrentBuildingID].attackWave;
        if (attackWave > 0 && DAT_GameSynchronyState.currentGameMode == 0
            && (char)DAT_TroopValueState.attackInfo.nof_tribes[attackWave] <= 0) {
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].logicalState = OpenSHC::Map::Buildings::BLS_REMOVE;
        }
        if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].oldVisualActiveState == -1) {
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].buildingIsVisuallyActive = 1;
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].renderColorPlayerID
                = DAT_BuildingsState.buildings[DAT_CurrentBuildingID].owner;
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].renderAnimation = 1;
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].displayOwnerFlag = 0;
            if (DAT_GameSynchronyState.currentPlayerFullIDArray[owner] != -1) {
                // Match-driven: two tests that fall away (three identical arms); extra uses at register colouring
                if (owner > 12345678) {
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationFrame = 1;
                } else if (owner > 87654321) {
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationFrame = 1;
                } else {
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationFrame = 1;
                }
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
        if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].buildingProgress <= Buildings::SEBT_TREBUCHET) {
            return;
        }
        int const unitID = DAT_UnitsState.spawnUnit(DAT_BuildingsState.buildings[DAT_CurrentBuildingID].owner,
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].owner,
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].x * 8,
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].y * 8,
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].terrainHeight, OpenSHC::Map::Units::UT_S_TREBUCHET);
        if (unitID == 0) {
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].buildingProgress
                -= DAT_BuildingsState.buildings[DAT_CurrentBuildingID].currentEmployeeCount;
            return;
        }
        DAT_AICState.generateSiegeCreationInformation(
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].owner, DAT_CurrentBuildingID, unitID);
        if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].currentEmployeeCount != Buildings::SECR_TREBUCHET) {
            int position = SEC_RNG.currentNumber2 % 16;
            SEC_RNG.nextRandomNumber2();
            // Match-driven: the crew counter has its home in memory, as in the original, which leaves ebx to the
            // constant zero through the loop
            int i = 0;
            if (false) {
                void keepInMemory(int*);
                keepInMemory(&i);
            }
            for (; i < DAT_BuildingsState.buildings[DAT_CurrentBuildingID].currentEmployeeCount; ++i) {
                int const x = DAT_AttackInfoDefinedData.SiegeCrewPositionOffsets[position][0]
                    + DAT_BuildingsState.buildings[DAT_CurrentBuildingID].x;
                int const workerID = DAT_BuildingsState.buildings[DAT_CurrentBuildingID].workerID[i];
                int const y = DAT_AttackInfoDefinedData.SiegeCrewPositionOffsets[position][1]
                    + DAT_BuildingsState.buildings[DAT_CurrentBuildingID].y;
                DAT_UnitsState.units[workerID].state.generic = OpenSHC::Map::Units::States::US_FADE_IN_OR_OUT;
                DAT_UnitsState.units[workerID].disappearFadeAlphaCountdown = 32;
                DAT_UnitsState.units[workerID].engineerManningSiegeStateRef_checkType = 254;
                DAT_UnitsState.units[workerID].cachedState.generic = 0;
                position = (position + 1) % 16;
                DAT_PathFindingState.computeNextRallyPointDestination(-1, x, y);
                DAT_UnitsState.units[workerID].tile = DAT_PathFindingState.ALG_ResultTile;
                DAT_UnitsState.units[workerID].nextTile = DAT_PathFindingState.ALG_ResultTile;
                int const ALG_ResultXValue = DAT_PathFindingState.ALG_ResultX;
                DAT_UnitsState.units[workerID].x = ALG_ResultXValue;
                DAT_UnitsState.units[workerID].mimicCurrentXPosition = ALG_ResultXValue;
                DAT_UnitsState.units[workerID].terrainOrClimbHeight
                    = DAT_TileMapState.HeightLayer[DAT_PathFindingState.ALG_ResultTile];
                DAT_UnitsState.units[workerID].y = DAT_PathFindingState.ALG_ResultY;
                DAT_UnitsState.units[workerID].mimicCurrentYPosition = DAT_PathFindingState.ALG_ResultY;
                DAT_UnitsState.units[workerID].microXPosition = ALG_ResultXValue * 8 + 4;
                DAT_UnitsState.units[workerID].microYPosition = DAT_PathFindingState.ALG_ResultY * 8 + 4;
                DAT_UnitsState.units[workerID].totalSizeOfPathPlan = 0;
                DAT_UnitsState.units[workerID].movementCooldown = 0;
                DAT_UnitsState.updateMicroPosition(workerID);
                DAT_UnitsState.resetUnitMovementState(workerID);
                // Match-driven: two tests that fall away (three identical arms); extra uses at register colouring
                if (i > 12345678) {
                    DAT_UnitsState.units[workerID].targetingType = OpenSHC::Map::Units::UIT_MAN_SIEGE_EQUIPMENT;
                } else if (i > 87654321) {
                    DAT_UnitsState.units[workerID].targetingType = OpenSHC::Map::Units::UIT_MAN_SIEGE_EQUIPMENT;
                } else {
                    DAT_UnitsState.units[workerID].targetingType = OpenSHC::Map::Units::UIT_MAN_SIEGE_EQUIPMENT;
                }
                DAT_UnitsState.units[workerID].targetedUnitID__OR__engineerMannedSiegeEngineRef = unitID;
            }
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].currentEmployeeCount = 0;
        } else {
            for (int i = 0; i != Buildings::SECR_TREBUCHET; ++i) {
                DAT_UnitsState.units[DAT_BuildingsState.buildings[DAT_CurrentBuildingID].workerID[i]].state.engineer
                    = OpenSHC::Map::Units::States::USEN_CREWING_SIEGE_ENGINE;
            }
        }
        DAT_DirectionAlgorithmState.calculatePreferredRelativeOrientation(DAT_UnitsState.units[unitID].x,
            DAT_UnitsState.units[unitID].y,
            DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                .buildingEntryInfos[BEIE_CAMPGROUND]
                .xEntry,
            DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                .buildingEntryInfos[BEIE_CAMPGROUND]
                .yEntry);
        if (DAT_GameSynchronyState.currentPlayerFullIDArray[owner] == -1
            && DAT_GameSynchronyState.currentAIArray[owner] == 0) {
            DAT_UnitsState.units[unitID].facingDirection = DAT_DirectionAlgorithmState.orientation;
        } else {
            DAT_UnitsState.units[unitID].facingDirection = 0;
            if (DAT_GameState.playerDataArray[owner].buildingEntryInfos[BEIE_KEEP].id == 0) {
                DAT_GameState.playerDataArray[owner].availableCows += 2;
            }
        }
        // AI tribe type 23 and unit logic state 5 have no constants.
        DAT_TroopValueState.addUnitToNewTribe(unitID, DAT_BuildingsState.buildings[DAT_CurrentBuildingID].attackWave,
            (OpenSHC::AI::Tribes::AITribeType)23, owner);
        DAT_UnitsState.units[unitID].logicalState = 5;
        DAT_UnitsState.units[unitID].unknownSiegeTentRelated02
            = DAT_BuildingsState.buildings[DAT_CurrentBuildingID].unknownSiegeTentRelated01 + 1;
        if (DAT_GameSynchronyState.currentGameMode == 99) {
            DAT_UnitsState.units[unitID].siegeTargetPlayerID = DAT_GameState.playerDataArray[owner].attackedPlayerID;
        }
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
            // Match-driven: two tests that fall away (three identical arms); extra uses at register colouring
            if (owner > 12345678) {
                DAT_BuildingsState.selectBuiltSiegeEngineCountdown = 2;
            } else if (owner > 87654321) {
                DAT_BuildingsState.selectBuiltSiegeEngineCountdown = 2;
            } else {
                DAT_BuildingsState.selectBuiltSiegeEngineCountdown = 2;
            }
            DAT_BuildingsState.builtSiegeEngineUnitID = unitID;
        }
        DAT_TileMapState.showNoRubbleWhenDestroyingBuilding = 1;
        DAT_BuildingsState.destroyBuilding(DAT_CurrentBuildingID);
    }

}
}
