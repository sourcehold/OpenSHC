#include "../Buildings.func.hpp"

#include "OpenSHC/Audio/SFX/SFXState.func.hpp"
#include "OpenSHC/Map/TileMapState.func.hpp"
#include "OpenSHC/DE/SHCDE/eSFX.hpp"

#include "OpenSHC/Globals/DAT_BuildingDefinedData.hpp"
#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_CurrentBuildingID.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_SFXState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"

namespace OpenSHC {
namespace Map {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00417C40
    // FUNCTION: STRONGHOLDCRUSADER 0x00417B90
    void Buildings::UpdateDrawBridge()
    {
        int const owner = DAT_BuildingsState.buildings[DAT_CurrentBuildingID].owner;
        int direction
            = DAT_BuildingsState.buildings[DAT_CurrentBuildingID].buildingVariation - DAT_TileMapState.mapOrientation;
        if (direction < 0) {
            direction += 8;
        }
        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].displayOwnerFlag = 0;
        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationSprite1 = 0;
        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationSprite2 = 0;
        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationSprite3 = 0;
        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationSprite4 = 0;
        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIncrement = 1;

        // DrawBridgeAnimationFrames1/2 are declared byte, but the original reads them signed
        if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].drawBridgeState1 == 0) {
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].renderAnimation = 1;
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationFrame
                = DAT_BuildingDefinedData.DrawBridgeAnimationFrames[direction / 2];
            if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].drawbridgeState2 == 10
                && !DAT_TileMapState.isUnitBlockingSizeFiveFootprint(DAT_CurrentBuildingID)) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].drawBridgeState1 = 1;
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex = 0;
                DAT_TileMapState.floodMoatUnderRemovedBuilding(DAT_CurrentBuildingID);
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].drawbridgeState2 = 12;
                DAT_GameState.playerDataArray[owner].raisedDrawbridgeCount += 1;
            }
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].displayOwnerFlag = 1;
            if (direction == 0) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationSprite1 = 79;
            } else if (direction == 2) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationSprite2 = 80;
            } else if (direction == 4) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationSprite3 = 77;
            } else if (direction == 6) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationSprite4 = 78;
            }
        } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].drawBridgeState1 == 2) {
            DAT_GameState.playerDataArray[owner].raisedDrawbridgeCount += 1;
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].renderAnimation = 1;
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationFrame
                = DAT_BuildingDefinedData.DrawBridgeAnimationFrames[direction / 2] + 7;
            if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].drawbridgeState2 == 11) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].drawBridgeState1 = 3;
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex = 0;
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].drawbridgeState2 = 12;
            }
        } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].drawBridgeState1 == 1) {
            DAT_GameState.playerDataArray[owner].raisedDrawbridgeCount += 1;
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].renderAnimation = 1;
            char const frame
                = (char)DAT_BuildingDefinedData
                      .DrawBridgeAnimationFrames1[DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex];
            if (frame <= 0) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].drawBridgeState1 = 2;
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex = 0;
            } else {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationFrame
                    = frame + DAT_BuildingDefinedData.DrawBridgeAnimationFrames[direction / 2];
                if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex == 1
                    && DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationActive != 0) {
                    DAT_SFXState.playSFXAtLocation(DAT_BuildingsState.buildings[DAT_CurrentBuildingID].x,
                        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].y,
                        OpenSHC::DE::SHCDE::FX_DRAWBRIDGE_RAISING);
                }
                if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex == 24
                    && DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationActive != 0) {
                    DAT_SFXState.playSFXAtLocation(DAT_BuildingsState.buildings[DAT_CurrentBuildingID].x,
                        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].y,
                        OpenSHC::DE::SHCDE::FX_DRAWBRIDGE_RAISED);
                }
            }
        } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].drawBridgeState1 == 3) {
            DAT_GameState.playerDataArray[owner].raisedDrawbridgeCount += 1;
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].renderAnimation = 1;
            char const frame
                = (char)DAT_BuildingDefinedData
                      .DrawBridgeAnimationFrames2[DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex];
            if (frame <= 0) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex = 0;
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].drawBridgeState1 = 0;
                DAT_TileMapState.createWaterForDrawBridge(DAT_CurrentBuildingID);
            } else {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationFrame
                    = frame + DAT_BuildingDefinedData.DrawBridgeAnimationFrames[direction / 2];
                if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex == 1
                    && DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationActive != 0) {
                    DAT_SFXState.playSFXAtLocation(DAT_BuildingsState.buildings[DAT_CurrentBuildingID].x,
                        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].y,
                        OpenSHC::DE::SHCDE::FX_DRAWBRIDGE_CONTROL);
                }
                if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex == 5
                    && DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationActive != 0) {
                    DAT_SFXState.playSFXAtLocation(DAT_BuildingsState.buildings[DAT_CurrentBuildingID].x,
                        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].y,
                        OpenSHC::DE::SHCDE::FX_DRAWBRIDGE_LOWERING);
                }
                if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex == 28
                    && DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationActive != 0) {
                    DAT_SFXState.playSFXAtLocation(DAT_BuildingsState.buildings[DAT_CurrentBuildingID].x,
                        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].y,
                        OpenSHC::DE::SHCDE::FX_DRAWBRIDGE_LOWERED);
                }
            }
        }
        if (direction == 0) {
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].spriteOffetX = -89;
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].spriteOffetY = -154;
        } else if (direction == 2) {
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].spriteOffetX = -87;
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].spriteOffetY = -152;
        } else if (direction == 4) {
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].spriteOffetX = -101;
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].spriteOffetY = -153;
        } else if (direction == 6) {
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].spriteOffetX = -98;
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].spriteOffetY = -156;
        }
    }

}
}
