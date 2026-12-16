#include "../Entities.func.hpp"

#include "OpenSHC/Map/Buildings/BuildingsState.func.hpp"
#include "OpenSHC/Map/Entities/EntityState.func.hpp"
#include "OpenSHC/Map/LandscapeState.func.hpp"
#include "OpenSHC/Random/RNG.func.hpp"
#include "OpenSHC/Map/LogicHelpers/Logic1.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_EntityDefinedData.hpp"
#include "OpenSHC/Globals/DAT_EntityState.hpp"
#include "OpenSHC/Globals/DAT_LandscapeState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"
#include "OpenSHC/Globals/SEC_RNG.hpp"

namespace OpenSHC {
namespace Map {

    // FUNCTION: STRONGHOLDCRUSADER 0x004054E0
    void Entities::AFireSpreadFunction(int playerID, int x, int y, int height, int fireStrength, int fireIntensity)
    {
        int const random = SEC_RNG.currentNumber2;
        SEC_RNG.nextRandomNumber2();
        x += DAT_EntityDefinedData.XYOffsetsInAllDirections[random & 0x3f][0];
        y += DAT_EntityDefinedData.XYOffsetsInAllDirections[random & 0x3f][1];
        uint const tileX = x / 8;
        uint const tileY = y / 8;
        if (tileX > 399 || tileY > 399 || DAT_ViewportRenderState.DAT_BinaryTileMap400x400[tileY * 400 + tileX] == 0) {
            return;
        }
        int const tile = DAT_ViewportRenderState.translationMatrix[tileY].addXgetTile + tileX;
        int const fireID = DAT_EntityState.getFireEntityIDAtTile(tile);
        if (fireID != 0) {
            DAT_EntityState.entityArray[fireID].someTracker = 0;
            if (fireStrength > DAT_EntityState.entityArray[fireID].fireParameter_0xb6) {
                DAT_EntityState.entityArray[fireID].fireParameter_0xb6 = fireStrength;
            }
            DAT_EntityState.entityArray[fireID].unknownAnimationFrameRelated = 0;
            return;
        }
        if (DAT_TileMapState.LogicLayer[tile]
            & (LogicHelpers::L_SEA | LogicHelpers::L_BORDER | LogicHelpers::L_BORDER_EDGE | LogicHelpers::L_ROCKY
                | LogicHelpers::L_WALL_OR_GATEHOUSE | LogicHelpers::L_RIVER | LogicHelpers::L_FORD
                | LogicHelpers::L_CRENEL_VARIATIONUnk | LogicHelpers::L_FARM_FIELD_HOP
                | LogicHelpers::L_FARM_FIELD_DAIRY | LogicHelpers::L_KEEP_NON_MANOR_HOUSE)) {
            return;
        }
        short const buildingID = DAT_TileMapState.BuildingLayer[tile];
        if (buildingID != 0 && !DAT_BuildingsState.lightUpBuilding(buildingID, playerID, fireIntensity)) {
            return;
        }
        if ((DAT_TileMapState.LogicLayer[tile] & LogicHelpers::L_TREE)
            && !DAT_LandscapeState.lightUpTree(tile, playerID)) {
            return;
        }
        uint const newFireID
            = DAT_EntityState.spawnProjectileEntity(0, playerID, 0, x, y, height, 0, 0, 0, Entities::ET_FIRE, 0);
        if (newFireID != 0) {
            DAT_EntityState.entityArray[newFireID].fireParameter_0xb6 = fireStrength;
            DAT_EntityState.entityArray[newFireID].fireIntensity = fireIntensity;
        }
        if (fireStrength >= 3 && (DAT_TileMapState.RandomLayer[tile] & 3) == 0) {
            DAT_EntityState.spawnProjectileEntity(
                0, playerID, 0, x, y, height, 0, 0, 0, Entities::EntityTypeInt__ET_EXPLOSION, 0);
        }
    }

}
}
