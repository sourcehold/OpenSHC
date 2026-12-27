#include "../Buildings.func.hpp"

#include "OpenSHC/Audio/SFX/SFXState.func.hpp"
#include "OpenSHC/Game/GameStateStructures.func.hpp"
#include "OpenSHC/Map/Buildings/BuildingsState.func.hpp"
#include "OpenSHC/Map/Navigation/PathFindingState.func.hpp"
#include "OpenSHC/DE/SHCDE/eSFX.hpp"

#include "OpenSHC/Globals/DAT_BuildingDefinedData.hpp"
#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_CurrentBuildingID.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_PathFindingState.hpp"
#include "OpenSHC/Globals/DAT_SFXState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"

namespace OpenSHC {
namespace Map {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004238C0
    // FUNCTION: STRONGHOLDCRUSADER 0x004238B0
    void Buildings::UpdateGateHouseLarge()
    {
        DAT_GameState.addBuildingInRegistry(DAT_CurrentBuildingID);
        int variation = DAT_BuildingsState.buildings[DAT_CurrentBuildingID].buildingVariation;
        DAT_BuildingsState.updateGateDrawBridgeOpenCloseLogic();
        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].defensePointX
            = DAT_BuildingsState.buildings[DAT_CurrentBuildingID].x + 4;
        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].defensePointY
            = DAT_BuildingsState.buildings[DAT_CurrentBuildingID].y + 2;
        if (DAT_TileMapState.mapOrientation == 2 || DAT_TileMapState.mapOrientation == 6) {
            variation += 1;
        }
        if (variation > 81) {
            variation = 80;
        }
        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].renderAnimation = 0;
        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].displayOwnerFlag = 1;
        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationSprite1 = 0;
        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationSprite2 = 0;
        if (variation == 80) {
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationSprite1 = 44;
        } else {
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationSprite2 = 45;
        }
        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationSprite3 = 0;
        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationSprite4 = 0;
        if (variation == 80) {
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationSprite3 = 13;
        } else {
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationSprite4 = 14;
        }
        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraOverlayImage5 = 0;
        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraOverlayImage6 = 0;
        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraOverlayImage7 = 0;
        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraOverlayImage8 = 0;
        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraOverlayImage9 = 0;
        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].flagSlot.overlayImage = 0;
        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].overlayImageID = 0;
        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraOverlayImage10 = 0;
        int damage[4] = { 0 };
        int cracks = 5
            - DAT_BuildingsState.buildings[DAT_CurrentBuildingID].currentHealth * 5
                / DAT_BuildingsState.buildings[DAT_CurrentBuildingID].maxHealth;
        if (cracks > 4) {
            cracks = 4;
        }
        if (cracks != 0) {
            for (int i = 0; i < cracks; ++i) {
                damage[((DAT_BuildingsState.buildings[DAT_CurrentBuildingID].randomSeed >> 8) + i) & 3]
                    = ((DAT_BuildingsState.buildings[DAT_CurrentBuildingID].randomSeed + i) & 0xf) + 1;
            }
            if (variation == 80) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraOverlayImage5 = damage[0];
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraOverlayImage6 = damage[1];
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraOverlayImage7 = damage[2];
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraOverlayImage8 = damage[3];
            } else {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraOverlayImage9 = damage[0];
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].flagSlot.overlayImage = damage[1];
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].overlayImageID = damage[2];
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraOverlayImage10 = damage[3];
            }
        }
        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraOverlayImage1 = 0;
        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraOverlayImage2 = 0;
        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIncrement = 1;
        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].renderAnimation = 1;

        // GateHouse*AnimationFrames are declared byte, but the original reads them signed
        if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].gatePhase == OpenSHC::Map::Buildings::Enums::GP_OPEN) {
            if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].gateCommand
                == OpenSHC::Map::Buildings::Enums::GC_CLOSE) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].gatePhase
                    = OpenSHC::Map::Buildings::Enums::GP_CLOSING;
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].gateCommand
                    = OpenSHC::Map::Buildings::Enums::GC_NONE;
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex = 0;
            }
            return;
        }
        if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].gatePhase
            == OpenSHC::Map::Buildings::Enums::GP_CLOSED) {
            if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].gateCommand
                == OpenSHC::Map::Buildings::Enums::GC_OPEN) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].gatePhase
                    = OpenSHC::Map::Buildings::Enums::GP_OPENING;
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].gateCommand
                    = OpenSHC::Map::Buildings::Enums::GC_NONE;
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex = 0;
            }
            if (variation == 80) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraOverlayImage1 = 12;
            } else {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraOverlayImage2 = 6;
            }
            return;
        }
        if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].gatePhase
            == OpenSHC::Map::Buildings::Enums::GP_CLOSING) {
            if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationActive != 0) {
                if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex == 1) {
                    DAT_SFXState.playSFXAtLocation(DAT_BuildingsState.buildings[DAT_CurrentBuildingID].x,
                        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].y, OpenSHC::DE::SHCDE::FX_PC_DROP);
                }
                if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex == 20) {
                    DAT_SFXState.playSFXAtLocation(DAT_BuildingsState.buildings[DAT_CurrentBuildingID].x,
                        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].y, OpenSHC::DE::SHCDE::FX_PC_SLAM);
                }
            }
            char const frame = (char)DAT_BuildingDefinedData.GateHouseOverlayAnimationFrames
                                   [DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex];
            if (frame <= 0) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].gatePhase
                    = OpenSHC::Map::Buildings::Enums::GP_CLOSED;
                DAT_PathFindingState.updateGatePassagePathLinkage(DAT_CurrentBuildingID);
                if (variation == 80) {
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraOverlayImage1 = 12;
                } else {
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraOverlayImage2 = 6;
                }
                return;
            }
            if (variation == 80) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraOverlayImage1 = frame + 6;
            } else {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraOverlayImage2 = frame;
            }
            return;
        }
        if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].gatePhase
            == OpenSHC::Map::Buildings::Enums::GP_OPENING) {
            if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationActive != 0
                && DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex == 1) {
                DAT_SFXState.playSFXAtLocation(DAT_BuildingsState.buildings[DAT_CurrentBuildingID].x,
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].y, OpenSHC::DE::SHCDE::FX_PC_LIFT);
            }
            char const frame = (char)DAT_BuildingDefinedData.GateHouseLargeAnimationFrames
                                   [DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex];
            if (frame <= 0) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].gatePhase = OpenSHC::Map::Buildings::Enums::GP_OPEN;
                DAT_PathFindingState.updateGatePassagePathLinkage(DAT_CurrentBuildingID);
                return;
            }
            if (variation == 80) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraOverlayImage1 = frame + 6;
            } else {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraOverlayImage2 = frame;
            }
        }
    }

}
}
