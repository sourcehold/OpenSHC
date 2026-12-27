#include "../Buildings.func.hpp"

#include "OpenSHC/AI/AICState.func.hpp"
#include "OpenSHC/Audio/SFX/SFXState.func.hpp"
#include "OpenSHC/Game/GameStateStructures.func.hpp"
#include "OpenSHC/DE/SHCDE/eSFX.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_AICState.hpp"
#include "OpenSHC/Globals/DAT_BuildingDefinedData.hpp"
#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_CurrentBuildingID.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_SFXState.hpp"

namespace OpenSHC {
namespace Map {

    using OpenSHC::WindowsHelper::Enums::BOOLEnum;

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00410EF0
    // FUNCTION: STRONGHOLDCRUSADER 0x00410EE0
    void Buildings::UpdatePitchRig()
    {
        DAT_GameState.playerDataArray[DAT_BuildingsState.buildings[DAT_CurrentBuildingID].owner].countPitchRigs += 1;
        BOOLEnum animationDone = FALSE;
        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].renderAnimation
            = DAT_BuildingsState.buildings[DAT_CurrentBuildingID].workers[0] != 0;
        DAT_AICState.addBuildingToTargetableBuildings(DAT_CurrentBuildingID);
        DAT_GameState.addBuildingInRegistry(DAT_CurrentBuildingID);

        // PitchRigAnimationFrames2/3 are declared byte, but the original reads them signed
        if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].state == 0) {
            if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationActive != 0) {
                if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex == 3) {
                    DAT_SFXState.playSFXAtLocation(DAT_BuildingsState.buildings[DAT_CurrentBuildingID].x,
                        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].y, OpenSHC::DE::SHCDE::FX_PITCH_SCOOP);
                }
                if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex == 20) {
                    DAT_SFXState.playSFXAtLocation(DAT_BuildingsState.buildings[DAT_CurrentBuildingID].x,
                        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].y, OpenSHC::DE::SHCDE::FX_PITCH_POUR);
                }
                if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex == 1) {
                    DAT_SFXState.playSFXAtLocation(DAT_BuildingsState.buildings[DAT_CurrentBuildingID].x,
                        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].y, OpenSHC::DE::SHCDE::FX_PITCH_WATERLAP);
                }
                if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex == 10
                    || DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex == 25) {
                    DAT_SFXState.playSFXAtLocation(DAT_BuildingsState.buildings[DAT_CurrentBuildingID].x,
                        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].y, OpenSHC::DE::SHCDE::FX_MUDBUB);
                }
            }
            char const frame
                = (char)DAT_BuildingDefinedData
                      .PitchRigAnimationFrames2[DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex];
            if (frame <= 0) {
                animationDone = TRUE;
            } else {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationFrame = frame;
            }
            if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex == 0) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationFrame = 0;
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].renderBlendStrength = 31;
            } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex < 30) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].renderBlendStrength -= 1;
            } else {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].renderBlendStrength = 0;
            }
        } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].state == 1
            || DAT_BuildingsState.buildings[DAT_CurrentBuildingID].state == 2
            || DAT_BuildingsState.buildings[DAT_CurrentBuildingID].state == 3) {
            if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationActive != 0) {
                if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex == 3) {
                    DAT_SFXState.playSFXAtLocation(DAT_BuildingsState.buildings[DAT_CurrentBuildingID].x,
                        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].y, OpenSHC::DE::SHCDE::FX_PITCH_SCOOP);
                }
                if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex == 20) {
                    DAT_SFXState.playSFXAtLocation(DAT_BuildingsState.buildings[DAT_CurrentBuildingID].x,
                        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].y, OpenSHC::DE::SHCDE::FX_PITCH_POUR);
                }
                if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex == 1) {
                    DAT_SFXState.playSFXAtLocation(DAT_BuildingsState.buildings[DAT_CurrentBuildingID].x,
                        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].y, OpenSHC::DE::SHCDE::FX_PITCH_WATERLAP);
                }
                if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex == 10
                    || DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex == 25) {
                    DAT_SFXState.playSFXAtLocation(DAT_BuildingsState.buildings[DAT_CurrentBuildingID].x,
                        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].y, OpenSHC::DE::SHCDE::FX_MUDBUB);
                }
            }
            char const frame
                = DAT_BuildingDefinedData
                      .PitchRigAnimationFrames1[DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex];
            if (frame <= 0) {
                animationDone = TRUE;
            } else {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationFrame = frame;
            }
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].renderBlendStrength = 0;
        } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].state == 4) {
            if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationActive != 0) {
                if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex == 3) {
                    DAT_SFXState.playSFXAtLocation(DAT_BuildingsState.buildings[DAT_CurrentBuildingID].x,
                        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].y, OpenSHC::DE::SHCDE::FX_PITCH_SCOOP);
                }
                if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex == 20) {
                    DAT_SFXState.playSFXAtLocation(DAT_BuildingsState.buildings[DAT_CurrentBuildingID].x,
                        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].y, OpenSHC::DE::SHCDE::FX_PITCH_POUR);
                }
                if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex == 1) {
                    DAT_SFXState.playSFXAtLocation(DAT_BuildingsState.buildings[DAT_CurrentBuildingID].x,
                        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].y, OpenSHC::DE::SHCDE::FX_PITCH_WATERLAP);
                }
                if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex == 10
                    || DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex == 25) {
                    DAT_SFXState.playSFXAtLocation(DAT_BuildingsState.buildings[DAT_CurrentBuildingID].x,
                        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].y, OpenSHC::DE::SHCDE::FX_MUDBUB);
                }
            }
            char const frame
                = (char)DAT_BuildingDefinedData
                      .PitchRigAnimationFrames3[DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex];
            if (frame <= 0) {
                animationDone = TRUE;
            } else {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationFrame = frame;
            }
            if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex >= 40) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].renderBlendStrength
                    = DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex - 40;
            }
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
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationCycleCount += 1;
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationCycleCompleted = 1;
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].state = 0;
            }
        }
        if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIncrement == 0) {
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].renderBlendStrength = 0;
        } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].renderBlendStrength > 31) {
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].renderBlendStrength = 31;
        } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].renderBlendStrength < 0) {
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].renderBlendStrength = 0;
        }
        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationSprite1 = 0;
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
