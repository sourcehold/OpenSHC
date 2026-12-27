#include "../Entities.func.hpp"

#include "OpenSHC/Map/Buildings/BuildingsState.func.hpp"
#include "OpenSHC/Map/Entities/EntityState.func.hpp"
#include "OpenSHC/Map/LandscapeState.func.hpp"
#include "OpenSHC/Random/RNG.func.hpp"
#include "OpenSHC/Map/LogicHelpers/Logic1.hpp"
#include "OpenSHC/Map/MapConstants.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_EntityDefinedData.hpp"
#include "OpenSHC/Globals/DAT_EntityState.hpp"
#include "OpenSHC/Globals/DAT_LandscapeState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"
#include "OpenSHC/Globals/SEC_RNG.hpp"

namespace OpenSHC {
namespace Map {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00405140
    // FUNCTION: STRONGHOLDCRUSADER 0x00405130
    uint Entities::IgniteBoilingOilFire(int playerID, int x, int y, int height, int fireStrength)
    {
        int const random = SEC_RNG.currentNumber2;
        SEC_RNG.nextRandomNumber2();
        x += DAT_EntityDefinedData.XYOffsetsInAllDirections[random & 0x3f][0];
        y += DAT_EntityDefinedData.XYOffsetsInAllDirections[random & 0x3f][1];
        uint const tileX = x / 8;
        uint const tileY = y / 8;
        bool const onMap = DAT_ViewportRenderState.xyAreValid(tileX, tileY);
        if (!onMap) {
            return 0;
        }
        int const tile = DAT_ViewportRenderState.translationMatrix[tileY].addXgetTile + tileX;
        int const logic = DAT_TileMapState.LogicLayer[tile];
        if (logic
            & (LogicHelpers::L_SEA | LogicHelpers::L_BORDER | LogicHelpers::L_BORDER_EDGE
                | LogicHelpers::L_WALL_OR_GATEHOUSE | LogicHelpers::L_RIVER | LogicHelpers::L_FORD
                | LogicHelpers::L_KEEP_NON_MANOR_HOUSE)) {
            return 0;
        }
        short const buildingID = DAT_TileMapState.BuildingLayer[tile];
        if (buildingID != 0) {
            int const buildingType = DAT_BuildingsState.buildings[buildingID].buildingType;
            if (buildingType != Buildings::BT_TUNNEL && buildingType != Buildings::BT_KILLINGPIT
                && buildingType != Buildings::BT_TUNNEL_CONSTRUCTION) {
                DAT_BuildingsState.lightUpBuilding(buildingID, playerID, 0);
                return 0;
            }
        }
        int const fireID = DAT_EntityState.getFireEntityIDAtTile(tile);
        if (fireID != 0) {
            DAT_EntityState.entityArray[fireID].firePhase_OR_flagState = 0;
            if (fireStrength > DAT_EntityState.entityArray[fireID].fireStrength) {
                DAT_EntityState.entityArray[fireID].fireStrength = fireStrength;
            }
            DAT_EntityState.entityArray[fireID].animationFrame = 0;
            return 0;
        }
        if (logic & LogicHelpers::L_TREE) {
            DAT_LandscapeState.lightUpTree(tile, playerID);
        }
        uint const newFireID
            = DAT_EntityState.spawnProjectileEntity(0, playerID, 0, x, y, height, 0, 0, 0, Entities::ET_FIRE, 0);
        if (fireStrength >= 3 && (DAT_TileMapState.RandomLayer[tile] & 3) == 0) {
            DAT_EntityState.spawnProjectileEntity(0, playerID, 0, x, y, height, 0, 0, 0, Entities::ET_EXPLOSION, 0);
        }
        if (newFireID != 0) {
            DAT_EntityState.entityArray[newFireID].fireStrength = fireStrength;
        }
        return newFireID;
    }

}
}
