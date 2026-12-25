#include "../Buildings.func.hpp"

#include "OpenSHC/AI/AICState.func.hpp"
#include "OpenSHC/Audio/SFX/SFXState.func.hpp"
#include "OpenSHC/Game/GameStateStructures.func.hpp"
#include "OpenSHC/Map/Buildings/BuildingsState.func.hpp"
#include "OpenSHC/Map/TileMapState.func.hpp"
#include "OpenSHC/DE/SHCDE/eSFX.hpp"
#include "OpenSHC/Game/Resources/ResourceType.hpp"
#include "OpenSHC/Map/Units/States/UnitState.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_AICState.hpp"
#include "OpenSHC/Globals/DAT_BuildingDefinedData.hpp"
#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_CurrentBuildingID.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_SFXState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace Map {

    using OpenSHC::WindowsHelper::Enums::BOOLEnum;

    // FUNCTION: STRONGHOLDCRUSADER 0x004140B0
    void Buildings::UpdateTannersWorkshop()
    {
        BOOLEnum animationDone = FALSE;
        BOOLEnum fadeIn = FALSE;
        short fadeStrength = 0;
        DAT_AICState.addBuildingToTargetableBuildings(DAT_CurrentBuildingID);
        DAT_GameState.addBuildingInRegistry(DAT_CurrentBuildingID);
        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].field_0x1c2 = 1;
        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].renderAnimation
            = DAT_BuildingsState.buildings[DAT_CurrentBuildingID].workers[0] != 0;
        if (((DAT_BuildingsState.buildings[DAT_CurrentBuildingID].uid + DAT_GameCore.mapTimeInTicks) & 0xff) == 0) {
            DAT_TileMapState.updateBuildingPlacementRotationPreview(
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].x,
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].y);
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].buildingVariation = DAT_TileMapState.uiBuildingRotation;
        }
        if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].state <= 6) {
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].spriteOffetX
                = DAT_BuildingDefinedData
                      .SpriteOffsets1[DAT_BuildingsState.buildings[DAT_CurrentBuildingID].buildingType][0][0]
                + 1;
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].spriteOffetY
                = DAT_BuildingDefinedData
                      .SpriteOffsets1[DAT_BuildingsState.buildings[DAT_CurrentBuildingID].buildingType][1][0]
                + 1;
        } else {
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].spriteOffetX
                = DAT_BuildingDefinedData
                      .SpriteOffsets1[DAT_BuildingsState.buildings[DAT_CurrentBuildingID].buildingType][0][0];
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].spriteOffetY
                = DAT_BuildingDefinedData
                      .SpriteOffsets1[DAT_BuildingsState.buildings[DAT_CurrentBuildingID].buildingType][1][0];
        }

        // Most of the animation tables are declared byte, but the original reads them signed
        if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].state == 0) {
            if (DAT_GameSynchronyState.currentGameMode == 0) {
                char const frame
                    = (char)DAT_BuildingDefinedData
                          .AnimTannerSolitary[DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex];
                if (frame <= 0) {
                    animationDone = TRUE;
                } else {
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationFrame = frame;
                }
            } else {
                char const frame = (char)DAT_BuildingDefinedData
                                       .AnimTanner[DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex];
                if (frame <= 0) {
                    animationDone = TRUE;
                } else {
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationFrame = frame;
                }
            }
            if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex == 0) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].renderBlendStrength = 31;
            } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].renderBlendStrength > 0) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].renderBlendStrength -= 1;
            }
        } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].state == 1
            || DAT_BuildingsState.buildings[DAT_CurrentBuildingID].state == 3
            || DAT_BuildingsState.buildings[DAT_CurrentBuildingID].state == 5) {
            if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationActive != 0) {
                if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex == 0
                    || DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex == 14
                    || DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex == 26
                    || DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex == 41) {
                    DAT_SFXState.playSFXAtLocation(DAT_BuildingsState.buildings[DAT_CurrentBuildingID].x,
                        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].y, OpenSHC::DE::SHCDE::FX_TANNER_BRUSH1);
                }
                if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex == 7
                    || DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex == 21
                    || DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex == 33
                    || DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex == 47) {
                    DAT_SFXState.playSFXAtLocation(DAT_BuildingsState.buildings[DAT_CurrentBuildingID].x,
                        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].y, OpenSHC::DE::SHCDE::FX_TANNER_BRUSH2);
                }
            }
            if (DAT_GameSynchronyState.currentGameMode == 0) {
                char const frame
                    = (char)DAT_BuildingDefinedData
                          .AnimTannerSolitary2[DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex];
                if (frame <= 0) {
                    animationDone = TRUE;
                } else {
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationFrame = frame + 12;
                }
            } else {
                char const frame = (char)DAT_BuildingDefinedData
                                       .AnimTanner2[DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex];
                if (frame <= 0) {
                    animationDone = TRUE;
                } else {
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationFrame = frame + 12;
                }
            }
        } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].state == 2
            || DAT_BuildingsState.buildings[DAT_CurrentBuildingID].state == 4) {
            char const frame = DAT_BuildingDefinedData
                                   .AnimTanner3[DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex];
            if (frame <= 0) {
                animationDone = TRUE;
            } else {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationFrame = frame;
            }
        } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].state == 6) {
            char const frame = DAT_BuildingDefinedData
                                   .AnimTanner4[DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex];
            if (frame <= 0) {
                animationDone = TRUE;
            } else {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationFrame = frame;
            }
            fadeStrength = DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex;
            fadeIn = TRUE;
        } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].state == 7) {
            if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationActive != 0
                && (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex == 15
                    || DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex == 24
                    || DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex == 30
                    || DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex == 40
                    || DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex == 46)) {
                DAT_SFXState.playSFXAtLocation(DAT_BuildingsState.buildings[DAT_CurrentBuildingID].x,
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].y, OpenSHC::DE::SHCDE::FX_TANNER_CUT);
            }
            if (DAT_GameSynchronyState.currentGameMode == 0) {
                char const frame = (char)DAT_BuildingDefinedData.TannersWorkshopAnimationFrames1
                                       [DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex];
                if (frame <= 0) {
                    animationDone = TRUE;
                } else {
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationFrame = frame + 25;
                }
            } else {
                char const frame = (char)DAT_BuildingDefinedData.TannersWorkshopAnimationFrames2
                                       [DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex];
                if (frame <= 0) {
                    animationDone = TRUE;
                } else {
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationFrame = frame + 25;
                }
            }
            if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex == 0) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].renderBlendStrength = 31;
            } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].renderBlendStrength > 0) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].renderBlendStrength -= 1;
            }
        } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].state == 8) {
            char const frame = (char)DAT_BuildingDefinedData
                                   .AnimTanner5[DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex];
            if (frame <= 0) {
                animationDone = TRUE;
            } else {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationFrame = frame + 25;
            }
            fadeStrength = DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex;
            fadeIn = TRUE;
        } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].state == 9) {
            if (DAT_GameSynchronyState.currentGameMode == 0) {
                char const frame
                    = (char)DAT_BuildingDefinedData
                          .AnimTannerSolitary4[DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex];
                if (frame <= 0) {
                    animationDone = TRUE;
                } else {
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationFrame = frame + 51;
                }
            } else {
                char const frame = (char)DAT_BuildingDefinedData
                                       .AnimTanner6[DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex];
                if (frame <= 0) {
                    animationDone = TRUE;
                } else {
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationFrame = frame + 51;
                }
            }
            if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex == 0) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].renderBlendStrength = 31;
            } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].renderBlendStrength > 0) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].renderBlendStrength -= 1;
            }
        } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].state == 10) {
            if (DAT_GameSynchronyState.currentGameMode == 0) {
                char const frame = (char)DAT_BuildingDefinedData
                                       .AnimTanner7[DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex];
                if (frame <= 0) {
                    animationDone = TRUE;
                } else {
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationFrame = frame + 51;
                }
            } else {
                animationDone = TRUE;
            }
            fadeStrength = DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex;
            fadeIn = TRUE;
        }
        // States 6, 8 and 10 fade in with their animation; the original has this store once, behind all states
        if (fadeIn) {
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].renderBlendStrength = fadeStrength;
        }
        if (animationDone) {
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex = 0;
            if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].state == 0) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].state = 1;
            } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].state == 1) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].state = 2;
            } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].state == 2) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].state = 3;
            } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].state == 3) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].state = 4;
            } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].state == 4) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].state = 5;
            } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].state == 5) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].state = 6;
            } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].state == 6) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].state = 7;
            } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].state == 7) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].state = 8;
            } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].state == 8) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].state = 9;
            } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].state == 9) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].state = 10;
            } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].state == 10) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationCycleCount += 1;
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationCycleCompleted = 1;
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].state = 0;
            }
        }
        if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].renderBlendStrength > 31) {
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].renderBlendStrength = 31;
        } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].renderBlendStrength < 0) {
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].renderBlendStrength = 0;
        }

        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].displayOwnerFlag = 0;
        int const workerID = DAT_BuildingsState.buildings[DAT_CurrentBuildingID].workerID[0];
        if (workerID != 0) {
            if (DAT_UnitsState.units[workerID].state.tanner == OpenSHC::Map::Units::States::USTN_LOADING_HIDE) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].buildingIsVisuallyActive = 1;
            } else if (DAT_UnitsState.units[workerID].state.tanner == OpenSHC::Map::Units::States::USTN_TANNING_HIDE) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].buildingIsVisuallyActive = 1;
            } else {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].buildingIsVisuallyActive = 0;
            }
        } else {
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].buildingIsVisuallyActive = 0;
        }
        DAT_BuildingsState.updateVisuallyActiveState(DAT_CurrentBuildingID);
        if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].buildingIsVisuallyActive
            != DAT_BuildingsState.buildings[DAT_CurrentBuildingID].oldVisualActiveState) {
            DAT_TileMapState.updateBuildingGraphicsLayer(DAT_CurrentBuildingID);
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].oldVisualActiveState
                = DAT_BuildingsState.buildings[DAT_CurrentBuildingID].buildingIsVisuallyActive;
        }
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
    }

}
}
