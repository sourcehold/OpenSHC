#include "../TileMapState.func.hpp"

#include "OpenSHC/Map/Enums/CardinalDirection.hpp"
#include "OpenSHC/Map/LogicHelpers/MiscDisplay.hpp"
#include "OpenSHC/Map/LogicHelpers/WallOwner.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

// The towers and the gatehouses each end in their own getTotalHeightAtTile call in the original. MSVC merges the
// two identical tails, so the gatehouses' call goes through another name for the function, which the linker
// resolves to it.
namespace MatchAlias {
namespace getHeightAtTileIncludingOwnersBuildings {
    struct TileMapState {
        int getTotalHeightAtTile(int tile);
    };
}
}
#pragma comment(linker,                                                                                                \
    "/alternatename:?getTotalHeightAtTile@TileMapState@getHeightAtTileIncludingOwnersBuildings@MatchAlias@@QAEHH@Z=?getTotalHeightAtTile@TileMapState@Map@OpenSHC@@QAEHH@Z")

namespace OpenSHC {
namespace Map {

    using OpenSHC::Map::Enums::CD_EAST;
    using OpenSHC::Map::Enums::CD_NORTH;
    using OpenSHC::Map::Enums::CD_SOUTH;
    using OpenSHC::Map::Enums::CD_WEST;
    using OpenSHC::Map::LogicHelpers::L_WALL_OR_GATEHOUSE;
    using OpenSHC::Map::LogicHelpers::MD_DECORATION_ENTITY;
    using OpenSHC::Map::LogicHelpers::WO_OWNER_MASK;

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00500290
    // FUNCTION: STRONGHOLDCRUSADER 0x004FFF10
    uint TileMapState::getHeightAtTileIncludingOwnersBuildings(int tile, int playerID)
    {
        if (!DAT_TileMapState.PathConnectionLayer[tile]) {
            return 0;
        }
        if (DAT_TileMapState.MiscDisplayLayer[tile] & MD_DECORATION_ENTITY) {
            return 0;
        }

        if (DAT_TileMapState.LogicLayer[tile] & L_WALL_OR_GATEHOUSE) {
            if (playerID && (this->WallOwnerLayer[tile] & WO_OWNER_MASK) + 1 != playerID) {
                return 0;
            }
            return DAT_TileMapState.HeightLayer[tile];
        }

        if (!DAT_TileMapState.BuildingLayer[tile]) {
            return 0;
        }
        int const building = DAT_TileMapState.BuildingLayer[tile];
        if (playerID && DAT_BuildingsState.buildings[building].owner != playerID) {
            return 0;
        }

        switch (DAT_BuildingsState.buildings[building].buildingType) {
        case OpenSHC::Map::Buildings::BT_STONEKEEP:
        case OpenSHC::Map::Buildings::BT_STRONGHOLD:
        case OpenSHC::Map::Buildings::BT_KEEPFOUR:
        case OpenSHC::Map::Buildings::BT_KEEPFIVE:
        case OpenSHC::Map::Buildings::BT_TOWER1:
        case OpenSHC::Map::Buildings::BT_TOWER2:
        case OpenSHC::Map::Buildings::BT_TOWER3:
        case OpenSHC::Map::Buildings::BT_TOWER4:
        case OpenSHC::Map::Buildings::BT_TOWER5: {
            int const tileY = DAT_ViewportRenderState.tileTranslationMatrix_YComponent[tile];
            for (int direction = 0; direction < countof(DAT_TileMapState.directionTranslationMatrix[tileY]);
                direction++) {
                if (this->BuildingLayer[DAT_TileMapState.directionTranslationMatrix[tileY][direction] + tile]
                    != building) {
                    return 0;
                }
            }
            return this->getTotalHeightAtTile(tile);
        }
        case OpenSHC::Map::Buildings::BT_GATEHOUSELARGE:
        case OpenSHC::Map::Buildings::BT_GATEHOUSESMALL: {
            int firstDirection;
            int secondDirection;
            if (DAT_BuildingsState.buildings[building].buildingVariation == 80) {
                firstDirection = CD_EAST;
                secondDirection = CD_WEST;
            } else {
                firstDirection = CD_NORTH;
                secondDirection = CD_SOUTH;
            }
            int const tileY = DAT_ViewportRenderState.tileTranslationMatrix_YComponent[tile];
            if (this->BuildingLayer[DAT_TileMapState.directionTranslationMatrix[tileY][firstDirection] + tile]
                != building) {
                return 0;
            }
            if (this->BuildingLayer[DAT_TileMapState.directionTranslationMatrix[tileY][secondDirection] + tile]
                != building) {
                return 0;
            }
            return reinterpret_cast<MatchAlias::getHeightAtTileIncludingOwnersBuildings::TileMapState*>(this)
                ->getTotalHeightAtTile(tile);
        }
        default:
            return 0;
        }
    }

}
}
