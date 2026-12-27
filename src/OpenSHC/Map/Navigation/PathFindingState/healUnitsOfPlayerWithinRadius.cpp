#include "../PathFindingState.func.hpp"

#include "OpenSHC/IO/LowLevelMemory.func.hpp"
#include "OpenSHC/Map/LogicHelpers/Logic1.hpp"
#include "OpenSHC/Map/MapConstants.hpp"
#include "OpenSHC/Map/Navigation/Enums/PathFindingConstants.hpp"

#include "OpenSHC/Globals/DAT_LowLevelMemory.hpp"
#include "OpenSHC/Globals/DAT_TerrainDefinedData.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Navigation {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004A3820
        // FUNCTION: STRONGHOLDCRUSADER 0x004A36B0
        BOOLEnum PathFindingState::healUnitsOfPlayerWithinRadius(int param_1, int param_2, int param_3, int param_4)
        {
            ++this->searchGeneration;
            ++this->calculations;
            if (Enums::PFC_SEARCH_GENERATION_LIMIT < this->searchGeneration) {
                this->searchGeneration = 1;
                DAT_LowLevelMemory.fillMemory_ByteValue(
                    sizeof(DAT_TileMapState.WalkLayer), 0, &DAT_TileMapState.WalkLayer[0]);
            }
            int const startY = DAT_ViewportRenderState.tileTranslationMatrix_YComponent[param_1];
            int const startX = param_1 - DAT_ViewportRenderState.translationMatrix[startY].addXgetTile;
            this->searchQueue.yQueue[0] = startY;
            this->searchQueue.tilesQueue[0] = param_1;
            this->searchQueue.readIndex = 0;
            this->searchQueue.writeIndex = 1;
            this->searchQueue.xQueue[0] = startX;
            this->searchQueue.currentDistance = 1;
            DAT_TileMapState.CertainPathLayer[param_1] = this->searchQueue.currentDistance;
            // read back from the queue, as the original does after the first store
            DAT_TileMapState.WalkLayer[this->searchQueue.tilesQueue[0]] = this->searchGeneration;
            // a while: the read index steps and wraps at the end of the body
            while (this->searchQueue.readIndex != this->searchQueue.writeIndex) {
                int const _tile = this->searchQueue.tilesQueue[this->searchQueue.readIndex];
                if (_tile < 0) {
                    break;
                }
                if (_tile >= MC_MAP_TILES_COUNT) {
                    break;
                }
                int const _x = this->searchQueue.xQueue[this->searchQueue.readIndex];
                int const _y = this->searchQueue.yQueue[this->searchQueue.readIndex];
                this->searchQueue.currentDistance = DAT_TileMapState.CertainPathLayer[_tile];
                if (MC_MAP_TILES_COUNT < this->searchQueue.currentDistance) {
                    break;
                }
                if (this->searchQueue.currentDistance > param_2) {
                    break;
                }
                for (int _unit = DAT_TileMapState.UnitLayer[_tile]; _unit != 0;
                    _unit = DAT_UnitsState.units[_unit].nextUnitOnTheSameTile) {
                    if (DAT_UnitsState.units[_unit].owner != param_3) {
                        continue;
                    }
                    DAT_UnitsState.units[_unit].health += param_4;
                    int const _maxHealth = DAT_UnitsState.units[_unit].maxHealth;
                    if (DAT_UnitsState.units[_unit].health > _maxHealth) {
                        DAT_UnitsState.units[_unit].health = _maxHealth;
                    }
                    int _percentage;
                    if (_maxHealth == 0) {
                        _percentage = 100;
                    } else {
                        _percentage = DAT_UnitsState.units[_unit].health * 100 / _maxHealth;
                    }
                    DAT_UnitsState.units[_unit].healthPercentage = _percentage;
                    // read back from the field, as the original does: assigning it in each arm changes the code
                    DAT_UnitsState.units[_unit].healthbar = DAT_UnitsState.units[_unit].healthPercentage / 10;
                }
                for (int _direction = 0; _direction < Enums::PFC_DIRECTIONS; ++_direction) {
                    int const _candidate = DAT_TileMapState.directionTranslationMatrix[_y][_direction] + _tile;
                    if (DAT_TileMapState.WalkLayer[_candidate] == this->searchGeneration) {
                        continue;
                    }
                    if ((DAT_TileMapState.LogicLayer[_candidate]
                            & (LogicHelpers::L_BORDER | LogicHelpers::L_BORDER_EDGE))
                        != 0) {
                        continue;
                    }
                    DAT_TileMapState.CertainPathLayer[_candidate] = this->searchQueue.currentDistance + 1;
                    DAT_TileMapState.WalkLayer[_candidate] = this->searchGeneration;
                    this->searchQueue.xQueue[this->searchQueue.writeIndex]
                        = DAT_TerrainDefinedData.clockwiseCardinalTranslationMatrix[_direction].short_.xOffset + _x;
                    this->searchQueue.yQueue[this->searchQueue.writeIndex]
                        = DAT_TerrainDefinedData.clockwiseCardinalTranslationMatrix[_direction].short_.yOffset + _y;
                    this->searchQueue.tilesQueue[this->searchQueue.writeIndex] = _candidate;
                    ++this->searchQueue.writeIndex;
                    if (MC_MAP_TILES_COUNT <= this->searchQueue.writeIndex) {
                        this->searchQueue.writeIndex = 0;
                    }
                }
                ++this->searchQueue.readIndex;
                if (MC_MAP_TILES_COUNT <= this->searchQueue.readIndex) {
                    this->searchQueue.readIndex = 0;
                }
            }
            return FALSE;
        }

    }
}
}
