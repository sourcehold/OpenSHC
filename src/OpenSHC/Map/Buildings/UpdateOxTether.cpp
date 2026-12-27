#include "../Buildings.func.hpp"

#include "OpenSHC/AI/AICState.func.hpp"
#include "OpenSHC/Game/GameStateStructures.func.hpp"
#include "OpenSHC/Map/Buildings/BuildingsState.func.hpp"
#include "OpenSHC/Map/TileMapState.func.hpp"
#include "OpenSHC/Map/Units/UnitsState.func.hpp"
#include "OpenSHC/Game/Resources/ResourceType.hpp"
#include "OpenSHC/Map/BuildingsConstants.hpp"
#include "OpenSHC/Map/Units/UnitType.hpp"

#include "OpenSHC/Globals/DAT_AICState.hpp"
#include "OpenSHC/Globals/DAT_BuildingDefinedData.hpp"
#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_CurrentBuildingID.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace Map {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0041CA10
    // FUNCTION: STRONGHOLDCRUSADER 0x0041CA00
    void Buildings::UpdateOxTether()
    {
        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].renderAnimation = 0;
        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].spriteID
            = DAT_BuildingDefinedData
                  .Building_Sprite_ID_Array_1[DAT_BuildingsState.buildings[DAT_CurrentBuildingID].buildingType]
            + DAT_BuildingsState.buildings[DAT_CurrentBuildingID].resources[OpenSHC::Game::Resources::RT_STONE] * 4;
        if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].spriteID
            != DAT_BuildingsState.buildings[DAT_CurrentBuildingID].oldVisualActiveState) {
            DAT_TileMapState.updateBuildingGraphicsLayer(DAT_CurrentBuildingID);
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].oldVisualActiveState
                = DAT_BuildingsState.buildings[DAT_CurrentBuildingID].spriteID;
        }
        DAT_AICState.addBuildingToTargetableBuildings(DAT_CurrentBuildingID);
        DAT_GameState.addBuildingInRegistry(DAT_CurrentBuildingID);
        if (DAT_GameSynchronyState.currentGameMode != 0) {
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].displayOwnerFlag = 1;
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].flagSlot.overlayImage += 1;
            if (DAT_BuildingDefinedData.SharedOverlayAnimationFrames
                    [DAT_BuildingsState.buildings[DAT_CurrentBuildingID].flagSlot.overlayImage / 2]
                <= 0) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].flagSlot.overlayImage = 0;
            }
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].overlayImageID
                = DAT_BuildingDefinedData.SharedOverlayAnimationFrames
                      [DAT_BuildingsState.buildings[DAT_CurrentBuildingID].flagSlot.overlayImage / 2];
        } else {
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].overlayImageID = 0;
        }
        if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].actionTimer > 0) {
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].actionTimer -= 1;
            return;
        }
        if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].oxTetherRelatedUnitID <= 0) {
            if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].workerID[0] == 0) {
                return;
            }
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationTickCounter += 1;
            if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationTickCounter
                < Buildings::OTT_TICKS_BEFORE_NEW_OX) {
                return;
            }
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationTickCounter = 0;
            DAT_BuildingsState.setBuildingInitialEntryTileTry(DAT_CurrentBuildingID, 1);
            DAT_BuildingsState.determineBuildingEntranceFromKeepArea(DAT_CurrentBuildingID, 1, 1);
            if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].buildingEntryX != 0
                && DAT_BuildingsState.buildings[DAT_CurrentBuildingID].buildingEntryY != 0) {
                int const unitID = DAT_UnitsState.spawnUnit(DAT_BuildingsState.buildings[DAT_CurrentBuildingID].owner,
                    0, DAT_BuildingsState.buildings[DAT_CurrentBuildingID].buildingEntryX * 8,
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].buildingEntryY * 8,
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].terrainHeight,
                    OpenSHC::Map::Units::UT_QUARRYOX);
                if (unitID != 0) {
                    DAT_UnitsState.units[unitID].workplaceBuildingID_1 = DAT_CurrentBuildingID;
                    DAT_UnitsState.units[unitID].workplaceBuildingUID
                        = DAT_BuildingsState.buildings[DAT_CurrentBuildingID].uid;
                    DAT_UnitsState.units[unitID].targetX_2
                        = DAT_BuildingsState.buildings[DAT_CurrentBuildingID].buildingEntryX;
                    DAT_UnitsState.units[unitID].targetY_2
                        = DAT_BuildingsState.buildings[DAT_CurrentBuildingID].buildingEntryY;
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].oxTetherRelatedUnitID = unitID;
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].oxTetherRelatedUnitUID
                        = DAT_UnitsState.units[unitID].uid;
                }
            }
            DAT_BuildingsState.setBuildingInitialEntryTileTry(DAT_CurrentBuildingID, 0);
            DAT_BuildingsState.determineBuildingEntranceFromKeepArea(DAT_CurrentBuildingID, 1, 0);
            return;
        }
        // An ox is already out: forget it once its unit slot was reused, and wait a while when it burns
        if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].oxTetherRelatedUnitUID
            != DAT_UnitsState.units[DAT_BuildingsState.buildings[DAT_CurrentBuildingID].oxTetherRelatedUnitID].uid) {
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].oxTetherRelatedUnitID = 0;
            return;
        }
        if (DAT_UnitsState.units[DAT_BuildingsState.buildings[DAT_CurrentBuildingID].oxTetherRelatedUnitID].unitType
            == OpenSHC::Map::Units::UT_BURNING_ANIMAL_BIG) {
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].actionTimer = Buildings::OTT_TICKS_AFTER_OX_BURNED;
        }
    }

}
}
