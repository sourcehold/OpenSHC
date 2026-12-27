#include "../Buildings.func.hpp"

#include "OpenSHC/AI/AICState.func.hpp"
#include "OpenSHC/Audio/SFX/SFXState.func.hpp"
#include "OpenSHC/Game/GameStateStructures.func.hpp"
#include "OpenSHC/Map/Buildings/BuildingsState.func.hpp"
#include "OpenSHC/Map/TileMapState.func.hpp"
#include "OpenSHC/UI/Enums/BuildingsAndStatusMenuTabType.hpp"
#include "OpenSHC/UI/Enums/MenuViewType.hpp"

#include "OpenSHC/Globals/DAT_AICState.hpp"
#include "OpenSHC/Globals/DAT_BuildingDefinedData.hpp"
#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_CurrentBuildingID.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_SFXState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"

namespace OpenSHC {
namespace Map {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004187F0
    // FUNCTION: STRONGHOLDCRUSADER 0x00418740
    void Buildings::UpdateGoodBuildingMaypole()
    {
        int const owner = DAT_BuildingsState.buildings[DAT_CurrentBuildingID].owner;
        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].renderColorPlayerID
            = DAT_BuildingsState.buildings[DAT_CurrentBuildingID].randomSeed % 9;
        DAT_AICState.addBuildingToTargetableBuildings(DAT_CurrentBuildingID);
        DAT_GameState.addBuildingInRegistry(DAT_CurrentBuildingID);
        int const buildingID = DAT_CurrentBuildingID;
        DAT_BuildingsState.buildings[buildingID].renderBlendStrength = 0;
        DAT_BuildingsState.updateBuildingSignpostCounter(buildingID, 1);
        DAT_BuildingsState.buildings[buildingID].renderAnimation
            = DAT_GameState.playerDataArray[owner].fearFactorLevel > 0;
        // assignment via a local stack pointer is required for 100% match
        short* spriteOffetXPtr = &DAT_BuildingsState.buildings[buildingID].spriteOffetX;
        *spriteOffetXPtr = -35;
        // assignment via a local stack pointer is required for 100% match
        short* spriteOffetYPtr = &DAT_BuildingsState.buildings[buildingID].spriteOffetY;
        *spriteOffetYPtr = -79;
        if (DAT_GameState.playerDataArray[owner].popularity
            < (DAT_BuildingsState.buildings[buildingID].randomSeed & 0xff) + 5000) {
            DAT_BuildingsState.buildings[buildingID].animationFrame
                = (char)DAT_BuildingDefinedData
                      .GoodBuildingMaypoleAnimationFrames2[DAT_BuildingsState.buildings[buildingID].animationIndex]
                + 32;
            if (DAT_BuildingsState.buildings[buildingID].animationFrame <= 32) {
                // assignment via a local stack pointer is required for 100% match
                short* animationIndexPtr = &DAT_BuildingsState.buildings[buildingID].animationIndex;
                *animationIndexPtr = 0;
                DAT_BuildingsState.buildings[buildingID].animationFrame = 33;
            }
            return;
        }
        DAT_BuildingsState.buildings[buildingID].animationFrame
            = (char)DAT_BuildingDefinedData
                  .GoodBuildingMaypoleAnimationFrames1[DAT_BuildingsState.buildings[buildingID].animationIndex];
        if (DAT_BuildingsState.buildings[buildingID].animationFrame <= 0) {
            DAT_BuildingsState.buildings[buildingID].animationCycleCount += 1;
            DAT_BuildingsState.buildings[buildingID].animationIndex = 0;
            // assignment via a local stack pointer is required for 100% match
            int* animationFramePtr = &DAT_BuildingsState.buildings[buildingID].animationFrame;
            *animationFramePtr = 1;
            if ((DAT_BuildingsState.buildings[buildingID].animationCycleCount & 7) == 0) {
                DAT_SFXState.playSFXAtLocation(DAT_BuildingsState.buildings[buildingID].x,
                    DAT_BuildingsState.buildings[buildingID].y, OpenSHC::DE::SHCDE::FX_MAYPOLE);
            }
        }
    }

}
}
