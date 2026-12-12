#include "../PathFindingState.func.hpp"

#include "OpenSHC/Map/Entities/EntityType.hpp"
#include "OpenSHC/Map/LogicHelpers/Logic1.hpp"
#include "OpenSHC/Map/LogicHelpers/WallOwner.hpp"
#include "OpenSHC/Map/Units/States/UnitState.hpp"
#include "OpenSHC/Map/Units/UnitType.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_ClimbLogicDefinedData.hpp"
#include "OpenSHC/Globals/DAT_EntityState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Navigation {

        using OpenSHC::Map::Entities::ET_FIRE;
        using OpenSHC::Map::LogicHelpers::L_BORDER;
        using OpenSHC::Map::LogicHelpers::L_BORDER_EDGE;
        using OpenSHC::Map::LogicHelpers::L_BUILDING;
        using OpenSHC::Map::LogicHelpers::L_CRENEL_VARIATIONUnk;
        using OpenSHC::Map::LogicHelpers::L_FARM_FIELD_DAIRY;
        using OpenSHC::Map::LogicHelpers::L_FARM_FIELD_HOP;
        using OpenSHC::Map::LogicHelpers::L_MOAT;
        using OpenSHC::Map::LogicHelpers::L_RIVER;
        using OpenSHC::Map::LogicHelpers::L_ROCKY;
        using OpenSHC::Map::LogicHelpers::L_SEA;
        using OpenSHC::Map::LogicHelpers::L_TREE;
        using OpenSHC::Map::LogicHelpers::L_WALL_OR_GATEHOUSE;
        using OpenSHC::Map::LogicHelpers::WO_OWNER_MASK;
        using OpenSHC::Map::Units::UT_A_ASSASSIN;
        using OpenSHC::Map::Units::States::US_ASSASSIN_START_CLIMBING_DOWN;
        using OpenSHC::Map::Units::States::US_ASSASSIN_THROWING_HOOK;

        using OpenSHC::WindowsHelper::Enums::BOOLEnum;

        // FUNCTION: STRONGHOLDCRUSADER 0x00497280
        BOOLEnum PathFindingState::doMoveFromTileToTile(
            int unitID, int tileUnk, int y, int direction, int moveRelatedFlag, int ignoreAssassinClimbing)
        {
            uint const _blocked = L_SEA | L_BORDER | L_BORDER_EDGE | L_ROCKY | L_BUILDING | L_TREE | L_RIVER
                | L_CRENEL_VARIATIONUnk | L_FARM_FIELD_HOP | L_FARM_FIELD_DAIRY | L_MOAT;
            // moveRelatedFlag is the unit's moveRelatedFlag: 0 checks the full walk rules, 1 only borders and sea
            if (moveRelatedFlag == 0) {
                // no path linkage in that direction: only assassins climb and moat tiles are entered
                if ((DAT_TileMapState::instance.PathLinkageLayer[tileUnk]
                        & DAT_ClimbLogicDefinedData::instance.BitFlagHelperForPathLinkage[direction])
                    == 0) {
                    int const _targetTile
                        = DAT_TileMapState::instance.directionTranslationMatrix[y][direction] + tileUnk;
                    if (!ignoreAssassinClimbing) {
                        if (DAT_UnitsState::instance.units[unitID].unitType == UT_A_ASSASSIN) {
                            uint const _targetLogic = DAT_TileMapState::instance.LogicLayer[_targetTile];
                            if ((_targetLogic & _blocked) != 0) {
                                return FALSE;
                            }
                            // climb onto or down from a wall, never along it
                            if ((DAT_TileMapState::instance.LogicLayer[tileUnk] & L_WALL_OR_GATEHOUSE) != 0
                                && (_targetLogic & L_WALL_OR_GATEHOUSE) != 0) {
                                return FALSE;
                            }
                            if ((DAT_TileMapState::instance.LogicLayer[tileUnk] & L_WALL_OR_GATEHOUSE) == 0
                                && (_targetLogic & L_WALL_OR_GATEHOUSE) == 0) {
                                return FALSE;
                            }
                            DAT_UnitsState::instance.units[unitID].animationCycleNumber = 0;
                            DAT_UnitsState::instance.units[unitID].field_0x418 = 0;
                            if ((DAT_TileMapState::instance.LogicLayer[tileUnk] & L_WALL_OR_GATEHOUSE) != 0) {
                                DAT_UnitsState::instance.units[unitID].state.generic = US_ASSASSIN_START_CLIMBING_DOWN;
                                DAT_UnitsState::instance.units[unitID].assassinHeightDifference
                                    = DAT_TileMapState::instance.HeightLayer[tileUnk]
                                    - DAT_TileMapState::instance.HeightLayer[_targetTile];
                                DAT_UnitsState::instance.units[unitID].assassinClimbingUpUnk_OR_previousFacingDirection
                                    = 0;
                            } else {
                                DAT_UnitsState::instance.units[unitID].state.generic = US_ASSASSIN_THROWING_HOOK;
                                DAT_UnitsState::instance.units[unitID].assassinHeightDifference
                                    = DAT_TileMapState::instance.HeightLayer[_targetTile]
                                    - DAT_TileMapState::instance.HeightLayer[tileUnk];
                                DAT_UnitsState::instance.units[unitID].assassinClimbingUpUnk_OR_previousFacingDirection
                                    = 1;
                                DAT_UnitsState::instance.units[unitID].ownerOfAssassinScaledObject
                                    = (DAT_TileMapState::instance.WallOwnerLayer[_targetTile] & WO_OWNER_MASK) + 1;
                            }
                            if (DAT_UnitsState::instance.units[unitID].assassinHeightDifference < 0) {
                                DAT_UnitsState::instance.units[unitID].assassinHeightDifference = 0;
                            }
                            return TRUE;
                        }
                        return FALSE;
                    }
                    uint const _targetLogic = DAT_TileMapState::instance.LogicLayer[_targetTile];
                    if ((_targetLogic & L_MOAT) != 0) {
                        return TRUE;
                    }
                    if ((DAT_TileMapState::instance.LogicLayer[tileUnk] & L_MOAT) != 0
                        && (_targetLogic & _blocked) == 0) {
                        return (_targetLogic & L_WALL_OR_GATEHOUSE) == 0;
                    }
                    return FALSE;
                }
                // a unit does not walk into a fire from a tile that is not burning, unless it already waited
                if (DAT_EntityState::instance.fireCount != 0
                    && DAT_UnitsState::instance.units[unitID].field_0x40a == 0) {
                    int _entity = DAT_TileMapState::instance
                                      .EntityLayer[DAT_TileMapState::instance.directionTranslationMatrix[y][direction]
                                          + tileUnk];
                    if (_entity == 0 || DAT_EntityState::instance.entityArray[_entity].entityType != ET_FIRE) {
                        return TRUE;
                    }
                    _entity = DAT_TileMapState::instance.EntityLayer[tileUnk];
                    if (_entity != 0 && DAT_EntityState::instance.entityArray[_entity].entityType == ET_FIRE) {
                        return TRUE;
                    }
                    DAT_UnitsState::instance.units[unitID].counter++;
                    DAT_UnitsState::instance.units[unitID].field_0x3f4 = 5;
                    DAT_UnitsState::instance.units[unitID].field_0x40a = 1;
                    return FALSE;
                }
                DAT_UnitsState::instance.units[unitID].counter = 0;
            } else if (moveRelatedFlag == 1) {
                int const _targetTile = DAT_TileMapState::instance.directionTranslationMatrix[y][direction] + tileUnk;
                if ((DAT_TileMapState::instance.LogicLayer[_targetTile] & (L_BORDER | L_BORDER_EDGE)) != 0) {
                    return FALSE;
                }
                if ((DAT_TileMapState::instance.LogicLayer[_targetTile] & L_SEA) != 0) {
                    return FALSE;
                }
            }
            return TRUE;
        }

    }
}
}
