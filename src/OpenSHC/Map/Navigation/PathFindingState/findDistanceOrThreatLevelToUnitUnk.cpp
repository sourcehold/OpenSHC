#include "../PathFindingState.func.hpp"

#include "OpenSHC/IO/LowLevelMemory.func.hpp"
#include "OpenSHC/Map/Enums/CardinalDirection.hpp"
#include "OpenSHC/Map/LogicHelpers/Logic1.hpp"
#include "OpenSHC/Map/MapConstants.hpp"
#include "OpenSHC/Map/Navigation/Enums/PathFindingConstants.hpp"
#include "OpenSHC/Map/Units/UnitLogicState.hpp"

#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_LowLevelMemory.hpp"
#include "OpenSHC/Globals/DAT_TerrainDefinedData.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Navigation {

        using OpenSHC::Map::Enums::CD_UPPER_LIMIT;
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
        using OpenSHC::Map::Units::ULS_INVISIBLE;
        using OpenSHC::Map::Units::UT_A_ARCHER;
        using OpenSHC::Map::Units::UT_A_ASSASSIN;
        using OpenSHC::Map::Units::UT_A_FIRETHROWER;
        using OpenSHC::Map::Units::UT_A_HARCHER;
        using OpenSHC::Map::Units::UT_A_SLAVE;
        using OpenSHC::Map::Units::UT_A_SLINGER;
        using OpenSHC::Map::Units::UT_A_SWORDSMAN;
        using OpenSHC::Map::Units::UT_E_ARCHER;
        using OpenSHC::Map::Units::UT_E_ENGINEER;
        using OpenSHC::Map::Units::UT_E_KNIGHT;
        using OpenSHC::Map::Units::UT_E_LADDER;
        using OpenSHC::Map::Units::UT_E_MACE;
        using OpenSHC::Map::Units::UT_E_MONK;
        using OpenSHC::Map::Units::UT_E_PIKE;
        using OpenSHC::Map::Units::UT_E_SPEAR;
        using OpenSHC::Map::Units::UT_E_SWORD;
        using OpenSHC::Map::Units::UT_E_XBOW;
        using OpenSHC::Map::Units::UT_LORD;
        using OpenSHC::Map::Units::UT_S_BALLISTA;
        using OpenSHC::Map::Units::UT_S_BATTERINGRAM;
        using OpenSHC::Map::Units::UT_S_CATAPULT;
        using OpenSHC::Map::Units::UT_S_FBALLISTA;
        using OpenSHC::Map::Units::UT_S_MANGONEL;
        using OpenSHC::Map::Units::UT_S_SHIELD;
        using OpenSHC::Map::Units::UT_S_TOWER;
        using OpenSHC::Map::Units::UT_S_TREBUCHET;

        // FUNCTION: STRONGHOLDCRUSADER 0x004A0B20
        int PathFindingState::findDistanceOrThreatLevelToUnitUnk(int playerID, int startX, int startY, int maxDistance)
        {
            int _bestUnitID = 0;
            int _bestThreat = 0;
            // fixme: not initialised in the original either. A unit type the switch below does not name is rated with
            // the threat of the unit rated before it, and the very first one with the value of startY, whose stack slot
            // it shares
            int _threat;
            this->calculations++;
            this->searchGeneration++;
            if (this->searchGeneration > Enums::PFC_SEARCH_GENERATION_LIMIT) {
                this->searchGeneration = 1;
                MACRO_CALL_MEMBER(OpenSHC::IO::LowLevelMemory_Func::fillMemory_ByteValue, DAT_LowLevelMemory::ptr)(
                    sizeof(DAT_TileMapState::instance.WalkLayer), 0, DAT_TileMapState::instance.WalkLayer);
            }
            this->searchQueue.yQueue[0] = (short)startY;
            this->searchQueue.readIndex = 0;
            this->searchQueue.writeIndex = 1;
            this->searchQueue.currentDistance = 1;
            this->searchQueue.tilesQueue[0]
                = DAT_ViewportRenderState::instance.translationMatrix[startY].addXgetTile + startX;
            DAT_TileMapState::instance.CertainPathLayer[this->searchQueue.tilesQueue[0]]
                = (short)this->searchQueue.currentDistance;
            DAT_TileMapState::instance.WalkLayer[this->searchQueue.tilesQueue[0]] = (short)this->searchGeneration;
            for (; this->searchQueue.readIndex != this->searchQueue.writeIndex;) {
                uint const _tile = this->searchQueue.tilesQueue[this->searchQueue.readIndex];
                if (_tile > MC_MAP_TILES_COUNT_MIN_1) {
                    break;
                }
                int const _y = this->searchQueue.yQueue[this->searchQueue.readIndex];
                this->searchQueue.currentDistance = DAT_TileMapState::instance.CertainPathLayer[_tile];
                if (this->searchQueue.currentDistance > MC_MAP_TILES_COUNT) {
                    break;
                }
                if (this->searchQueue.currentDistance > maxDistance) {
                    break;
                }
                for (int _direction = 0; _direction < CD_UPPER_LIMIT; _direction++) {
                    int const _next = DAT_TileMapState::instance.directionTranslationMatrix[_y][_direction] + _tile;
                    if ((DAT_TileMapState::instance.LogicLayer[_next]
                            & (L_SEA | L_BORDER | L_BORDER_EDGE | L_ROCKY | L_BUILDING | L_TREE | L_RIVER
                                | L_CRENEL_VARIATIONUnk | L_FARM_FIELD_HOP | L_FARM_FIELD_DAIRY | L_MOAT))
                            != 0
                        || DAT_TileMapState::instance.WalkLayer[_next] == this->searchGeneration) {
                        continue;
                    }
                    int const _unitID = DAT_TileMapState::instance.UnitLayer[_next];
                    DAT_TileMapState::instance.CertainPathLayer[_next] = (short)this->searchQueue.currentDistance + 1;
                    DAT_TileMapState::instance.WalkLayer[_next] = (short)this->searchGeneration;
                    this->searchQueue.yQueue[this->searchQueue.writeIndex]
                        = DAT_TerrainDefinedData::instance.clockwiseCardinalTranslationMatrix[_direction].short_.yOffset
                        + _y;
                    this->searchQueue.tilesQueue[this->searchQueue.writeIndex] = _next;
                    this->searchQueue.writeIndex++;
                    if (this->searchQueue.writeIndex >= MC_MAP_TILES_COUNT) {
                        this->searchQueue.writeIndex = 0;
                    }
                    if (_unitID == 0
                        || DAT_GameState::instance.mapAndTime.playerTeams[playerID]
                            == DAT_GameState::instance.mapAndTime
                                .playerTeams[DAT_UnitsState::instance.units[_unitID].owner]
                        || DAT_UnitsState::instance.units[_unitID].logicalState == ULS_INVISIBLE
                        || DAT_UnitsState::instance.units[_unitID].dying != 0
                        || DAT_UnitsState::instance.units[_unitID].isSelectable_OR_matchTime == 0) {
                        continue;
                    }
                    // the threat of a visible enemy unit; other unit types keep the previous value
                    switch (DAT_UnitsState::instance.units[_unitID].unitType) {
                    case UT_S_MANGONEL:
                    case UT_S_BALLISTA:
                        _threat = 40;
                        break;
                    case UT_S_TREBUCHET:
                        _threat = 30;
                        break;
                    case UT_E_ENGINEER:
                    case UT_S_CATAPULT:
                    case UT_A_FIRETHROWER:
                        _threat = 20;
                        break;
                    case UT_E_ARCHER:
                    case UT_E_XBOW:
                    case UT_A_ARCHER:
                    case UT_A_HARCHER:
                    case UT_S_FBALLISTA:
                        _threat = 12;
                        break;
                    case UT_LORD:
                    case UT_A_SLINGER:
                        _threat = 8;
                        break;
                    case UT_E_SPEAR:
                    case UT_E_LADDER:
                    case UT_S_TOWER:
                    case UT_S_BATTERINGRAM:
                    case UT_S_SHIELD:
                    case UT_A_SLAVE:
                        _threat = 4;
                        break;
                    case UT_E_MACE:
                    case UT_E_MONK:
                        _threat = 2;
                        break;
                    case UT_E_PIKE:
                    case UT_E_SWORD:
                    case UT_E_KNIGHT:
                    case UT_A_ASSASSIN:
                    case UT_A_SWORDSMAN:
                        _threat = 0;
                        break;
                    }
                    _threat = _threat + 1 + this->searchQueue.currentDistance;
                    if (_threat > _bestThreat) {
                        _bestThreat = _threat;
                        _bestUnitID = _unitID;
                    }
                }
                this->searchQueue.readIndex++;
                if (this->searchQueue.readIndex >= MC_MAP_TILES_COUNT) {
                    this->searchQueue.readIndex = 0;
                }
            }
            return _bestUnitID;
        }

    }
}
}
