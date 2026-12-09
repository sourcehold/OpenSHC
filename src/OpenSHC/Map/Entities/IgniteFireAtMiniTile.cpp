#include "../Entities.func.hpp"

#include "OpenSHC/Map/Buildings/BuildingsState.func.hpp"
#include "OpenSHC/Map/Entities/EntityState.func.hpp"
#include "OpenSHC/Map/LandscapeState.func.hpp"
#include "OpenSHC/Random/RNG.func.hpp"
#include "OpenSHC/Map/Entities/EntityType.hpp"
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

    // FUNCTION: STRONGHOLDCRUSADER 0x004052E0
    uint Entities::IgniteFireAtMiniTile(
        int playerID, int miniTileX, int miniTileY, int tileHeightMin8, int fireParameter, int fireIntensity)
    {
        uint const randomJitter = SEC_RNG::instance.currentNumber2;
        MACRO_CALL_MEMBER(Random::RNG_Func::nextRandomNumber2, SEC_RNG::ptr)();
        miniTileX += DAT_EntityDefinedData::instance.XYOffsetsInAllDirections[randomJitter & 0x3f][0];
        miniTileY += DAT_EntityDefinedData::instance.XYOffsetsInAllDirections[randomJitter & 0x3f][1];
        uint const x = miniTileX / 8;
        uint const y = miniTileY / 8;
        if (x > MC_MAP_XY_LIMIT_INCLUSIVE || y > MC_MAP_XY_LIMIT_INCLUSIVE) {
            return 0;
        }
        if (DAT_ViewportRenderState::instance.DAT_BinaryTileMap400x400[y * MC_MAP_XY_LIMIT + x] == 0) {
            return 0;
        }
        int const tile = DAT_ViewportRenderState::instance.translationMatrix[y].addXgetTile + x;
        if (!(DAT_TileMapState::instance.LogicLayer[tile]
                & (LogicHelpers::L_SEA | LogicHelpers::L_BORDER | LogicHelpers::L_BORDER_EDGE
                    | LogicHelpers::L_WALL_OR_GATEHOUSE | LogicHelpers::L_RIVER | LogicHelpers::L_FORD
                    | LogicHelpers::L_KEEP_NON_MANOR_HOUSE))) {
            short const buildingID = DAT_TileMapState::instance.BuildingLayer[tile];
            if (buildingID) {
                switch (DAT_BuildingsState::instance.buildings[buildingID].buildingType) {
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
            int const fireID
                = MACRO_CALL_MEMBER(Map::Entities::EntityState_Func::getFireEntityIDAtTile, DAT_EntityState::ptr)(tile);
            if (fireID) {
                DAT_EntityState::instance.entityArray[fireID].someTracker = 0;
                if (fireParameter > DAT_EntityState::instance.entityArray[fireID].fireParameter_0xb6) {
                    DAT_EntityState::instance.entityArray[fireID].fireParameter_0xb6 = fireParameter;
                }
                DAT_EntityState::instance.entityArray[fireID].unknownAnimationFrameRelated = 0;
                return 0;
            }
            if (buildingID) {
                MACRO_CALL_MEMBER(Map::Buildings::BuildingsState_Func::lightUpBuilding, DAT_BuildingsState::ptr)(
                    buildingID, playerID, fireIntensity);
            }
            if (DAT_TileMapState::instance.LogicLayer[tile] & LogicHelpers::L_TREE) {
                MACRO_CALL_MEMBER(Map::LandscapeState_Func::lightUpTree, DAT_LandscapeState::ptr)(tile, playerID);
            }
            uint const entityID
                = MACRO_CALL_MEMBER(Map::Entities::EntityState_Func::spawnProjectileEntity, DAT_EntityState::ptr)(
                    0, playerID, 0, miniTileX, miniTileY, tileHeightMin8, 0, 0, 0, Map::Entities::ET_FIRE, 0);
            if (fireParameter >= 3 && !(DAT_TileMapState::instance.RandomLayer[tile] & 3)) {
                MACRO_CALL_MEMBER(Map::Entities::EntityState_Func::spawnProjectileEntity, DAT_EntityState::ptr)(0,
                    playerID, 0, miniTileX, miniTileY, tileHeightMin8, 0, 0, 0,
                    Map::Entities::EntityTypeInt__ET_EXPLOSION, 0);
            }
            if (entityID) {
                DAT_EntityState::instance.entityArray[entityID].fireParameter_0xb6 = fireParameter;
                DAT_EntityState::instance.entityArray[entityID].fireIntensity = fireIntensity;
            }
            return entityID;
        }
        return 0;
    }

}
}
