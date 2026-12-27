#include "../Buildings.func.hpp"

#include "OpenSHC/Map/Buildings/BuildingsState.func.hpp"
#include "OpenSHC/Map/TileMapState.func.hpp"
#include "OpenSHC/Map/BuildingsConstants.hpp"

#include "OpenSHC/Globals/DAT_BuildingDefinedData.hpp"
#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_CurrentBuildingID.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"

namespace OpenSHC {
namespace Map {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0041E660
    // FUNCTION: STRONGHOLDCRUSADER 0x0041E650
    void Buildings::UpdateKillingPit()
    {
        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].renderAnimation = 0;
        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIncrement = 1;
        short const tileBuildingID
            = DAT_TileMapState
                  .BuildingLayer[DAT_BuildingsState.buildings[DAT_CurrentBuildingID].currentTilePositionAdjusted];
        if (tileBuildingID == 0 || tileBuildingID != DAT_CurrentBuildingID) {
            DAT_TileMapState.showNoRubbleWhenDestroyingBuilding = 1;
            DAT_BuildingsState.destroyBuilding(DAT_CurrentBuildingID);
        }
        switch (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].state) {
        case -2:
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].spriteID
                = (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].randomSeed & 7) + 1;
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].renderAnimation = 1;
            {
                int const frame = DAT_BuildingDefinedData.KillingPitAnimationFrames1
                                      [DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex];
                if (frame == -1) {
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].state = 0;
                    DAT_TileMapState.updateBuildingGraphicsLayer(DAT_CurrentBuildingID);
                    return;
                }
                // Match-driven: three identical arms, merged away by the late flow passes together with both
                // tests. Before that they are three uses of frame, which lifts it above the building ID when
                // registers are handed out: frame takes ecx and the ID edx, as in the original.
                if (DAT_TileMapState.mapLayoutChanged == 12345) {
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationFrame = frame;
                } else if (DAT_TileMapState.showNoRubbleWhenDestroyingBuilding == 23456) {
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationFrame = frame;
                } else {
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationFrame = frame;
                }
                if (frame != 0) {
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationFrame
                        = frame + (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].randomSeed & 7) * 4;
                }
            }
            DAT_TileMapState.updateBuildingGraphicsLayer(DAT_CurrentBuildingID);
            return;
        case -1:
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].spriteID
                = (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].randomSeed & 7) + 1;
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].state = -2;
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationState1 = 0;
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex = 0;
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationFrame
                = (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].randomSeed & 7) * 4 + 4;
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].renderAnimation = 1;
            DAT_TileMapState.updateBuildingGraphicsLayer(DAT_CurrentBuildingID);
            return;
        case 0:
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].spriteID
                = (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].randomSeed & 7) + 9;
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationState1 = 0;
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex = 0;
            if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationState2 == 0) {
                DAT_TileMapState.updateBuildingGraphicsLayer(DAT_CurrentBuildingID);
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationState2 = 1;
            }
            return;
        case 1:
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].spriteID
                = (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].randomSeed & 7) + 1;
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].renderAnimation = 1;
            {
                int const frame = DAT_BuildingDefinedData.KillingPitAnimationFrames2
                                      [DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex];
                if (frame == -1) {
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].state = 2;
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationState1 = 0;
                    DAT_TileMapState.updateBuildingGraphicsLayer(DAT_CurrentBuildingID);
                    return;
                }
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationFrame = frame;
                if (frame != 0) {
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationFrame
                        = frame + (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].randomSeed & 7) * 4;
                }
            }
            DAT_TileMapState.updateBuildingGraphicsLayer(DAT_CurrentBuildingID);
            return;
        case 2:
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].renderAnimation = 1;
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationState1 += 1;
            if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationState1
                >= Buildings::KPL_SPRUNG_PIT_TICKS) {
                DAT_TileMapState.showNoRubbleWhenDestroyingBuilding = 1;
                DAT_BuildingsState.destroyBuilding(DAT_CurrentBuildingID);
                return;
            }
            DAT_TileMapState.updateBuildingGraphicsLayer(DAT_CurrentBuildingID);
            return;
        }
    }

}
}
