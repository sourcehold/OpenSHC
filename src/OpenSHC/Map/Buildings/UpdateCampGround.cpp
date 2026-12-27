#include "../Buildings.func.hpp"

#include "OpenSHC/Audio/SFX/SFXState.func.hpp"
#include "OpenSHC/Map/Units/TribesState.func.hpp"
#include "OpenSHC/DE/SHCDE/eSFX.hpp"

#include "OpenSHC/Globals/DAT_BuildingDefinedData.hpp"
#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_CurrentBuildingID.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_SFXState.hpp"
#include "OpenSHC/Globals/DAT_SFX_Interval_Campfire.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_TribesState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace Map {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004181B0
    // FUNCTION: STRONGHOLDCRUSADER 0x00418100
    void Buildings::UpdateCampGround()
    {
        // CampGroundAnimationFrames is declared byte, but the original reads it signed
        int const owner = DAT_BuildingsState.buildings[DAT_CurrentBuildingID].owner;
        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIncrement = 1;
        if ((char)DAT_BuildingDefinedData
                .CampGroundAnimationFrames[DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex]
            <= 0) {
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex = 0;
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationCycleCount += 1;
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationCycleCompleted = 1;
            DAT_SFX_Interval_Campfire += 1;
            if ((int)DAT_SFX_Interval_Campfire >= 1) {
                DAT_SFX_Interval_Campfire = 0;
                DAT_SFXState.playSFXAtLocation(DAT_BuildingsState.buildings[DAT_CurrentBuildingID].x,
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].y, OpenSHC::DE::SHCDE::FX_CAMPFIRE);
            }
        }
        if (DAT_ViewportRenderState.viewportState.mouseAtomRefFloorTile != 0
            && DAT_TileMapState.BuildingLayer[DAT_ViewportRenderState.viewportState.mouseAtomRefFloorTile]
                == DAT_CurrentBuildingID) {
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].displayOwnerFlag = 1;
        } else {
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].displayOwnerFlag = 0;
        }

        // The fire burns according to the owner's popularity clock
        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].stateAnimationFrame
            = DAT_GameState.playerDataArray[owner].vclock;
        if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].stateAnimationFrame < 0) {
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].stateAnimationFrame = 0;
        } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].stateAnimationFrame > 4000) {
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].stateAnimationFrame = 4000;
        }
        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].stateAnimationFrame
            = DAT_BuildingsState.buildings[DAT_CurrentBuildingID].stateAnimationFrame / 40 - 50;
        if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].stateAnimationFrame < 0) {
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationSprite1
                = DAT_BuildingDefinedData.CampfireSpritesLowVclock[-DAT_BuildingsState.buildings[DAT_CurrentBuildingID]
                          .stateAnimationFrame]
                + 51;
        } else {
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationSprite1
                = DAT_BuildingDefinedData.CampfireSpritesHighVclock[DAT_BuildingsState.buildings[DAT_CurrentBuildingID]
                        .stateAnimationFrame];
        }

        if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].seatedPeasantCount != 0) {
            if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].renderAnimation == 0) {
                if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraOverlayImage10 >= 40) {
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].renderAnimation = 1;
                }
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraOverlayImage10 += 1;
            } else {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraOverlayImage10 = 40;
            }
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationFrame
                = (char)DAT_BuildingDefinedData
                      .CampGroundAnimationFrames[DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex]
                + 11;
        } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].arrivingPeasantCount != 0) {
            if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].renderAnimation == 0) {
                if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraOverlayImage10 >= 40) {
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].renderAnimation = 1;
                }
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraOverlayImage10 += 1;
            } else {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraOverlayImage10 = 40;
            }
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationFrame
                = (char)DAT_BuildingDefinedData
                      .CampGroundAnimationFrames[DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex]
                + 11;
        } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].renderAnimation != 0) {
            if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraOverlayImage10 <= 0) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].renderAnimation = 0;
            }
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraOverlayImage10 -= 1;
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationFrame
                = (char)DAT_BuildingDefinedData
                      .CampGroundAnimationFrames[DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex]
                + 11;
        } else {
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraOverlayImage10 = 0;
        }

        if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].seatedPeasantCount <= 1) {
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].campStage = 1;
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].campStagePrevious = 1;
        } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].seatedPeasantCount <= 4) {
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].campStage = 3;
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].campStagePrevious = 3;
        } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].campStage == 3) {
            if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].timeAlive > 1000) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].timeAlive = 0;
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].campStagePrevious
                    = DAT_BuildingsState.buildings[DAT_CurrentBuildingID].campStage;
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].campStage = 5;
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].buildingProgress = 0;
            }
        } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].campStage == 2) {
            if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].timeAlive > 200) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].timeAlive = 0;
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].campStagePrevious
                    = DAT_BuildingsState.buildings[DAT_CurrentBuildingID].campStage;
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].campStage = 4;
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].buildingProgress = 0;
            }
        } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].campStage == 4) {
            if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].timeAlive > 600) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].timeAlive = 0;
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].campStagePrevious
                    = DAT_BuildingsState.buildings[DAT_CurrentBuildingID].campStage;
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].campStage = 3;
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].buildingProgress = 0;
            }
        } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].campStage == 5) {
            if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].timeAlive == 1) {
                DAT_TribesState.updatePeasantSeatingAtBuilding(
                    DAT_CurrentBuildingID, DAT_BuildingsState.buildings[DAT_CurrentBuildingID].seatedPeasantCount, 1);
            } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].timeAlive > 300) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].timeAlive = 0;
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].buildingProgress += 1;
                int nextStage;
                if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].buildingProgress > 5) {
                    nextStage = 6;
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].buildingProgress = 0;
                } else {
                    nextStage = DAT_BuildingsState.buildings[DAT_CurrentBuildingID].campStage;
                }
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].campStagePrevious
                    = DAT_BuildingsState.buildings[DAT_CurrentBuildingID].campStage;
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].campStage = nextStage;
            }
        } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].campStage == 6) {
            if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].timeAlive == 1) {
                DAT_TribesState.updatePeasantSeatingAtBuilding(
                    DAT_CurrentBuildingID, DAT_BuildingsState.buildings[DAT_CurrentBuildingID].seatedPeasantCount, 100);
            } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].timeAlive > 80) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].timeAlive = 0;
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].buildingProgress += 1;
                int nextStage;
                if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].buildingProgress > 12) {
                    nextStage = 2;
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].buildingProgress = 0;
                } else {
                    nextStage = DAT_BuildingsState.buildings[DAT_CurrentBuildingID].campStage;
                }
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].campStagePrevious
                    = DAT_BuildingsState.buildings[DAT_CurrentBuildingID].campStage;
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].campStage = nextStage;
            }
        }
        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].seatedPeasantCount = 0;
        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].arrivingPeasantCount = 0;
    }

}
}
