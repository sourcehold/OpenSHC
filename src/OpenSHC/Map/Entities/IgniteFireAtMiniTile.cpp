#include "../Entities.func.hpp"

#include "OpenSHC/Map.func.hpp"
#include "OpenSHC/Map/Buildings/BuildingsState.func.hpp"
#include "OpenSHC/Map/Entities/EntityState.func.hpp"
#include "OpenSHC/Map/LandscapeState.func.hpp"
#include "OpenSHC/Random/RNG.func.hpp"
#include "OpenSHC/Map/Entities/EntityType.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_EntityDefinedData.hpp"
#include "OpenSHC/Globals/DAT_EntityState.hpp"
#include "OpenSHC/Globals/DAT_LandscapeState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"
#include "OpenSHC/Globals/SEC_RNG.hpp"

namespace OpenSHC {
namespace Map {

    using Map::Entities::EntityType;

    // FUNCTION: STRONGHOLDCRUSADER 0x004052E0
    uint Entities::IgniteFireAtMiniTile(
        int playerID, int miniTileX, int miniTileY, int tileHeightMin8, int two, int fireIntensity)
    {
        uint const randomJitter = (uint)SEC_RNG.currentNumber2;
        SEC_RNG.nextRandomNumber2();
        miniTileX += DAT_EntityDefinedData.XYOffsetsInAllDirections[randomJitter & 0x3f][0];
        miniTileY += DAT_EntityDefinedData.XYOffsetsInAllDirections[randomJitter & 0x3f][1];
        uint const x = miniTileX / 8;
        uint const y = miniTileY / 8;
        if (x > 399 || y > 399) {
            return 0;
        }
        if (DAT_ViewportRenderState.DAT_BinaryTileMap400x400[y * 400 + x] == 0) {
            return 0;
        }
        int const tile = DAT_ViewportRenderState.translationMatrix[y].addXgetTile + x;
        if (!(DAT_TileMapState.LogicLayer[tile] & 0x10300131U)) {
            short const buildingID = DAT_TileMapState.BuildingLayer[tile];
            if (buildingID) {
                switch (DAT_BuildingsState.buildings[buildingID].buildingType) {
                case Map::Buildings::BT_GATEHOUSELARGE:
                case Map::Buildings::BT_GATEHOUSESMALL:
                case Map::Buildings::BT_TOWER1:
                case Map::Buildings::BT_TOWER2:
                case Map::Buildings::BT_TOWER3:
                case Map::Buildings::BT_TOWER4:
                case Map::Buildings::BT_TOWER5:
                    return 0;
                }
            }
            int const fireID = DAT_EntityState.getFireEntityIDAtTile(tile);
            if (fireID) {
                DAT_EntityState.entityArray[fireID].someTracker = 0;
                if (two > DAT_EntityState.entityArray[fireID].fireParameter_0xb6) {
                    DAT_EntityState.entityArray[fireID].fireParameter_0xb6 = (short)two;
                }
                DAT_EntityState.entityArray[fireID].unknownAnimationFrameRelated = 0;
                return 0;
            }
            if (buildingID) {
                DAT_BuildingsState.lightUpBuilding(buildingID, playerID, fireIntensity);
            }
            if (DAT_TileMapState.LogicLayer[tile] & 0x1000U) {
                DAT_LandscapeState.lightUpTree(tile, playerID);
            }
            uint const entityID = DAT_EntityState.spawnProjectileEntity(
                0, playerID, 0, miniTileX, miniTileY, tileHeightMin8, 0, 0, 0, Map::Entities::ET_FIRE, 0);
            if (two >= 3 && !(DAT_TileMapState.RandomLayer[tile] & 3)) {
                DAT_EntityState.spawnProjectileEntity(0, playerID, 0, miniTileX, miniTileY, tileHeightMin8, 0, 0, 0,
                    Map::Entities::EntityTypeInt__ET_EXPLOSION, 0);
            }
            if (entityID) {
                DAT_EntityState.entityArray[entityID].fireParameter_0xb6 = (short)two;
                DAT_EntityState.entityArray[entityID].fireIntensity = (short)fireIntensity;
            }
            return entityID;
        }
        return 0;
    }

}
}
