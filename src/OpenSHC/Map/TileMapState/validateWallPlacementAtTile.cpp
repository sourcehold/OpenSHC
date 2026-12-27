#include "../TileMapState.func.hpp"

#include "OpenSHC/Map/Navigation/PathFindingState.func.hpp"
#include "OpenSHC/Map/TileMapStateConstants.hpp"
#include "OpenSHC/Map/Units/UnitLogicState.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_PathFindingState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace Map {

    using OpenSHC::Map::LogicHelpers::L_BORDER;
    using OpenSHC::Map::LogicHelpers::L_BUILDING;
    using OpenSHC::Map::LogicHelpers::L_FORD;
    using OpenSHC::Map::LogicHelpers::L_MARSH;
    using OpenSHC::Map::LogicHelpers::L_MOAT;
    using OpenSHC::Map::LogicHelpers::L_PLAIN1_AND_FARM;
    using OpenSHC::Map::LogicHelpers::L_RIVER;
    using OpenSHC::Map::LogicHelpers::L_ROCKY;
    using OpenSHC::Map::LogicHelpers::L_SEA;
    using OpenSHC::Map::LogicHelpers::L_WALL_OR_GATEHOUSE;

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004F9820
    // FUNCTION: STRONGHOLDCRUSADER 0x004F94A0
    void TileMapState::validateWallPlacementAtTile(int playerID, uint x, uint y, short mapperCommand)
    {
        this->illegalBuild = TRUE;
        int tile = DAT_ViewportRenderState.translationMatrix[y].addXgetTile + x;
        uint logic = this->LogicLayer[tile];
        int const building = this->BuildingLayer[tile];
        if ((logic & L_WALL_OR_GATEHOUSE) != 0 && this->DamageLayer[tile] < WRBD_MIN_DAMAGE) {
            return;
        }
        if ((logic & L_BUILDING) != 0) {
            return;
        }
        if (building != 0) {
            return;
        }
        if ((logic & (L_PLAIN1_AND_FARM | L_BORDER)) != 0) {
            return;
        }
        if ((logic & (L_SEA | L_ROCKY | L_RIVER | L_FORD | L_MARSH | L_MOAT)) != 0) {
            return;
        }
        if (DAT_PathFindingState.isEnemyUnitWithinDistance(playerID, x, y, PLED_UNIT_WALL)) {
            return;
        }
        if (DAT_PathFindingState.isEnemyStructureWithinDistance(playerID, x, y, PLED_ENEMY_STRUCTURE)) {
            return;
        }

        if (this->UnitLayer[tile] != 0 && (this->LogicLayer[tile] & L_WALL_OR_GATEHOUSE) == 0) {
            int const unitID = this->UnitLayer[tile];
            if (mapperCommand == OpenSHC::Map::M_MAPPER_CRENAL || mapperCommand == OpenSHC::Map::M_MAPPER_CRENAL2) {
                DAT_UnitsState.units[unitID].logicalState = OpenSHC::Map::Units::ULS_REMOVE;
            }
        }
        this->illegalBuild = FALSE;
    }

}
}
