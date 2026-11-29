#include "../TileMapState.func.hpp"

#include "OpenSHC/Map/Buildings/BuildingsState.func.hpp"
#include "OpenSHC/Map/Buildings/BuildingType.hpp"
#include "OpenSHC/Map/Enums/CardinalDirection.hpp"
#include "OpenSHC/Map/Enums/OrganismLayerConstants.hpp"
#include "OpenSHC/Map/LogicHelpers/WallOwner.hpp"
#include "OpenSHC/Map/Rocks/Enums/RockType.hpp"

#include "OpenSHC/Globals/DAT_BuildingDefinedData.hpp"
#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_LandscapeState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace Map {

    using OpenSHC::Map::Enums::CD_EAST;
    using OpenSHC::Map::Enums::CD_NORTH;
    using OpenSHC::Map::Enums::CD_SOUTH;
    using OpenSHC::Map::Enums::CD_UPPER_LIMIT;
    using OpenSHC::Map::Enums::CD_WEST;
    using OpenSHC::Map::Enums::OLC_ROCK_ID_OFFSET;
    using OpenSHC::Map::LogicHelpers::L_BUILDING;
    using OpenSHC::Map::LogicHelpers::L_CRENEL;
    using OpenSHC::Map::LogicHelpers::L_CRENEL_VARIATIONUnk;
    using OpenSHC::Map::LogicHelpers::L_KEEP_NON_MANOR_HOUSE;
    using OpenSHC::Map::LogicHelpers::L_ROCKY;
    using OpenSHC::Map::LogicHelpers::L_WALL_OR_GATEHOUSE;
    using OpenSHC::Map::LogicHelpers::WO_OWNER_MASK;
    using OpenSHC::Map::Rocks::Enums::RT_3X3_A;
    using OpenSHC::Map::Rocks::Enums::RT_4X4_A;

    // FUNCTION: STRONGHOLDCRUSADER 0x004FFBA0
    int TileMapState::getTotalHeightAt(int tile, int playerID)
    {
        int extra = 0;
        BOOLEnum exposed = FALSE;
        uint const logic = this->LogicLayer[tile];
        if ((logic & L_KEEP_NON_MANOR_HOUSE) != 0) {
            int const buildingID = this->BuildingLayer[tile];
            extra = MACRO_CALL_MEMBER(OpenSHC::Map::Buildings::BuildingsState_Func::getBuildingHeightForBuildingID,
                DAT_BuildingsState::ptr)(buildingID);
            for (int i = 0; i < CD_UPPER_LIMIT; i++) {
                if (this->BuildingLayer[DAT_TileMapState::instance.directionTranslationMatrix[DAT_ViewportRenderState::
                                                instance.tileTranslationMatrix_YComponent[tile]][i]
                        + tile]
                    != buildingID) {
                    exposed = TRUE;
                    break;
                }
            }
            if (playerID != 0 && DAT_BuildingsState::instance.buildings[buildingID].owner != playerID) {
                exposed = FALSE;
            }
        } else if ((logic & L_BUILDING) != 0) {
            int const buildingID = this->BuildingLayer[tile];
            int const type = DAT_BuildingsState::instance.buildings[buildingID].buildingType;
            switch (type) {
            case OpenSHC::Map::Buildings::BT_TOWER:
            case OpenSHC::Map::Buildings::BT_TOWER1:
            case OpenSHC::Map::Buildings::BT_TOWER2:
            case OpenSHC::Map::Buildings::BT_TOWER3:
            case OpenSHC::Map::Buildings::BT_TOWER4:
            case OpenSHC::Map::Buildings::BT_TOWER5:
                extra = MACRO_CALL_MEMBER(OpenSHC::Map::Buildings::BuildingsState_Func::getBuildingHeightForBuildingID,
                            DAT_BuildingsState::ptr)(buildingID)
                    + 20;
                exposed = TRUE;
                break;
            case OpenSHC::Map::Buildings::BT_MANORHOUSE:
            case OpenSHC::Map::Buildings::BT_STONEKEEP:
            case OpenSHC::Map::Buildings::BT_STRONGHOLD:
            case OpenSHC::Map::Buildings::BT_KEEPFOUR:
            case OpenSHC::Map::Buildings::BT_KEEPFIVE:
                extra = MACRO_CALL_MEMBER(OpenSHC::Map::Buildings::BuildingsState_Func::getBuildingHeightForBuildingID,
                    DAT_BuildingsState::ptr)(buildingID);
                if (DAT_BuildingsState::instance.buildings[buildingID].buildingType
                    != OpenSHC::Map::Buildings::BT_MANORHOUSE) {
                    for (int i = 0; i < CD_UPPER_LIMIT; i++) {
                        if (this->BuildingLayer[DAT_TileMapState::instance
                                                    .directionTranslationMatrix[DAT_ViewportRenderState::instance
                                                            .tileTranslationMatrix_YComponent[tile]][i]
                                + tile]
                            != buildingID) {
                            exposed = TRUE;
                            break;
                        }
                    }
                }
                break;
            case OpenSHC::Map::Buildings::BT_GATEHOUSELARGE:
            case OpenSHC::Map::Buildings::BT_GATEHOUSESMALL:
                extra = MACRO_CALL_MEMBER(OpenSHC::Map::Buildings::BuildingsState_Func::getBuildingHeightForBuildingID,
                    DAT_BuildingsState::ptr)(buildingID);
                exposed = TRUE;
                break;
            default:
                extra = DAT_BuildingDefinedData::instance.BuildingHeights[type];
                break;
            }
            if (playerID != 0 && DAT_BuildingsState::instance.buildings[buildingID].owner != playerID) {
                exposed = FALSE;
            }
        } else if ((logic & L_ROCKY) != 0 && (logic & L_WALL_OR_GATEHOUSE) == 0) {
            int organism = this->OrganismLayer[tile];
            if (organism >= OLC_ROCK_ID_OFFSET) {
                organism -= OLC_ROCK_ID_OFFSET;
                if (DAT_LandscapeState::instance.rocks[organism].type >= RT_4X4_A) {
                    extra = 70;
                } else if (DAT_LandscapeState::instance.rocks[organism].type >= RT_3X3_A) {
                    extra = 50;
                }
            }
            if (playerID != 0 && (this->WallOwnerLayer[tile] & WO_OWNER_MASK) + 1 != playerID) {
                exposed = FALSE;
            }
        } else if ((logic & L_CRENEL_VARIATIONUnk) != 0) {
            extra = 20;
            exposed = TRUE;
            if (playerID != 0 && (this->WallOwnerLayer[tile] & WO_OWNER_MASK) + 1 != playerID) {
                exposed = FALSE;
            }
        } else if ((logic & L_CRENEL) != 0) {
            extra = 10;
            exposed = TRUE;
            if (playerID != 0 && (this->WallOwnerLayer[tile] & WO_OWNER_MASK) + 1 != playerID) {
                exposed = FALSE;
            }
        } else if (this->BuildingLayer[tile] != 0) {
            int const buildingID = this->BuildingLayer[tile];
            extra = 30;
            if (DAT_BuildingsState::instance.buildings[buildingID].buildingType
                    == OpenSHC::Map::Buildings::BT_GATEHOUSELARGE
                || DAT_BuildingsState::instance.buildings[buildingID].buildingType
                    == OpenSHC::Map::Buildings::BT_GATEHOUSESMALL) {
                int first;
                int second;
                if (DAT_BuildingsState::instance.buildings[buildingID].buildingVariation == 80) {
                    first = CD_EAST;
                    second = CD_WEST;
                } else {
                    first = CD_NORTH;
                    second = CD_SOUTH;
                }
                int const tileY = DAT_ViewportRenderState::instance.tileTranslationMatrix_YComponent[tile];
                if (this->BuildingLayer[DAT_TileMapState::instance.directionTranslationMatrix[tileY][first] + tile]
                    != buildingID) {
                    exposed = TRUE;
                }
                if (this->BuildingLayer[DAT_TileMapState::instance.directionTranslationMatrix[tileY][second] + tile]
                    != buildingID) {
                    exposed = TRUE;
                }
            }
            if (playerID != 0 && DAT_BuildingsState::instance.buildings[buildingID].owner != playerID) {
                exposed = FALSE;
            }
        }

        extra += this->HeightLayer[tile];
        if (exposed) {
            return extra;
        }
        return -1 - extra;
    }

}
}
