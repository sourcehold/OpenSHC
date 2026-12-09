#include "../UnitsState.func.hpp"

#include "OpenSHC/Map/LogicHelpers/Logic1.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_TileMapState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        using OpenSHC::WindowsHelper::Enums::BOOLEnum;

        // FUNCTION: STRONGHOLDCRUSADER 0x0052F5B0
        BOOLEnum UnitsState::ifAnyUnitOnSameTileIsLadderInRightDirection(int tile, int y)
        {
            // written out per direction, the wall bit tested apart (a loop, and one mask, lose the match)
            int _neighbourTile = DAT_TileMapState::instance.directionTranslationMatrix[y][0] + tile;
            if ((DAT_TileMapState::instance.LogicLayer[_neighbourTile]
                    & (LogicHelpers::L_SEA | LogicHelpers::L_BORDER | LogicHelpers::L_BORDER_EDGE
                        | LogicHelpers::L_ROCKY | LogicHelpers::L_BUILDING | LogicHelpers::L_TREE
                        | LogicHelpers::L_RIVER | LogicHelpers::L_CRENEL_VARIATIONUnk | LogicHelpers::L_FARM_FIELD_HOP
                        | LogicHelpers::L_FARM_FIELD_DAIRY | LogicHelpers::L_MOAT))
                    == 0
                && (DAT_TileMapState::instance.LogicLayer[_neighbourTile] & LogicHelpers::L_WALL_OR_GATEHOUSE) == 0
                && DAT_TileMapState::instance.UnitLayer[_neighbourTile] != 0
                && MACRO_CALL_MEMBER(OpenSHC::Map::Units::UnitsState_Func::ifAnyUnitOnSameTileIsLadder, this)(
                    _neighbourTile)) {
                return TRUE;
            }
            _neighbourTile = DAT_TileMapState::instance.directionTranslationMatrix[y][2] + tile;
            if ((DAT_TileMapState::instance.LogicLayer[_neighbourTile]
                    & (LogicHelpers::L_SEA | LogicHelpers::L_BORDER | LogicHelpers::L_BORDER_EDGE
                        | LogicHelpers::L_ROCKY | LogicHelpers::L_BUILDING | LogicHelpers::L_TREE
                        | LogicHelpers::L_RIVER | LogicHelpers::L_CRENEL_VARIATIONUnk | LogicHelpers::L_FARM_FIELD_HOP
                        | LogicHelpers::L_FARM_FIELD_DAIRY | LogicHelpers::L_MOAT))
                    == 0
                && (DAT_TileMapState::instance.LogicLayer[_neighbourTile] & LogicHelpers::L_WALL_OR_GATEHOUSE) == 0
                && DAT_TileMapState::instance.UnitLayer[_neighbourTile] != 0
                && MACRO_CALL_MEMBER(OpenSHC::Map::Units::UnitsState_Func::ifAnyUnitOnSameTileIsLadder, this)(
                    _neighbourTile)) {
                return TRUE;
            }
            _neighbourTile = DAT_TileMapState::instance.directionTranslationMatrix[y][4] + tile;
            if ((DAT_TileMapState::instance.LogicLayer[_neighbourTile]
                    & (LogicHelpers::L_SEA | LogicHelpers::L_BORDER | LogicHelpers::L_BORDER_EDGE
                        | LogicHelpers::L_ROCKY | LogicHelpers::L_BUILDING | LogicHelpers::L_TREE
                        | LogicHelpers::L_RIVER | LogicHelpers::L_CRENEL_VARIATIONUnk | LogicHelpers::L_FARM_FIELD_HOP
                        | LogicHelpers::L_FARM_FIELD_DAIRY | LogicHelpers::L_MOAT))
                    == 0
                && (DAT_TileMapState::instance.LogicLayer[_neighbourTile] & LogicHelpers::L_WALL_OR_GATEHOUSE) == 0
                && DAT_TileMapState::instance.UnitLayer[_neighbourTile] != 0
                && MACRO_CALL_MEMBER(OpenSHC::Map::Units::UnitsState_Func::ifAnyUnitOnSameTileIsLadder, this)(
                    _neighbourTile)) {
                return TRUE;
            }
            _neighbourTile = DAT_TileMapState::instance.directionTranslationMatrix[y][6] + tile;
            if ((DAT_TileMapState::instance.LogicLayer[_neighbourTile]
                    & (LogicHelpers::L_SEA | LogicHelpers::L_BORDER | LogicHelpers::L_BORDER_EDGE
                        | LogicHelpers::L_ROCKY | LogicHelpers::L_BUILDING | LogicHelpers::L_TREE
                        | LogicHelpers::L_RIVER | LogicHelpers::L_CRENEL_VARIATIONUnk | LogicHelpers::L_FARM_FIELD_HOP
                        | LogicHelpers::L_FARM_FIELD_DAIRY | LogicHelpers::L_MOAT))
                    == 0
                && (DAT_TileMapState::instance.LogicLayer[_neighbourTile] & LogicHelpers::L_WALL_OR_GATEHOUSE) == 0
                && DAT_TileMapState::instance.UnitLayer[_neighbourTile] != 0
                && MACRO_CALL_MEMBER(OpenSHC::Map::Units::UnitsState_Func::ifAnyUnitOnSameTileIsLadder, this)(
                    _neighbourTile)) {
                return TRUE;
            }
            return FALSE;
        }

    }
}
}
