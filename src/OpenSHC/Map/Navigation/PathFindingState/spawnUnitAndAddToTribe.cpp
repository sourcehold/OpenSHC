#include "../PathFindingState.func.hpp"

#include "OpenSHC/Map/Units/TribesState.func.hpp"
#include "OpenSHC/Map/Units/UnitsState.func.hpp"
#include "OpenSHC/Map/MapConstants.hpp"

#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_TribesState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Navigation {

        // FUNCTION: STRONGHOLDCRUSADER 0x004A67D0
        void PathFindingState::spawnUnitAndAddToTribe(
            int playerID, int displayColor, int count, UnitType unitType, undefined4 tribeID)
        {
            this->calculations++;
            int lastTile = -1;
            int pairIndex = 0;
            this->searchQueue.readIndex = 0;
            while (this->searchQueue.readIndex != this->searchQueue.writeIndex) {
                int const y = this->searchQueue.yQueue[this->searchQueue.readIndex];
                int const tile = this->searchQueue.tilesQueue[this->searchQueue.readIndex];
                int const x = tile - DAT_ViewportRenderState::instance.translationMatrix[y].addXgetTile;
                if (DAT_TileMapState::instance.CertainPathLayer[tile] != 100) {
                    lastTile = tile;
                    // 8 micro units per tile
                    int const unitID = MACRO_CALL_MEMBER(OpenSHC::Map::Units::UnitsState_Func::spawnUnit,
                        DAT_UnitsState::ptr)(playerID, displayColor, x * 8, y * 8, 8, unitType);
                    if (unitID != 0) {
                        count--;
                        MACRO_CALL_MEMBER(OpenSHC::Map::Units::TribesState_Func::addUnitToTribe, DAT_TribesState::ptr)(
                            unitID, tribeID);
                    }
                    if (count <= 0) {
                        return;
                    }
                    MACRO_CALL_MEMBER(
                        OpenSHC::Map::Navigation::PathFindingState_Func::budgetFloodFillOnCertainPathLayer, this)(
                        x, y, 10, 2);
                    DAT_GameState::instance.mapAndTime.somePairArray[pairIndex].x = x;
                    DAT_GameState::instance.mapAndTime.somePairArray[pairIndex].y = y;
                    pairIndex++;
                }
                if (pairIndex >= countof(DAT_GameState::instance.mapAndTime.somePairArray)) {
                    break;
                }
                this->searchQueue.readIndex++;
                if (this->searchQueue.readIndex >= MC_MAP_TILES_COUNT) {
                    this->searchQueue.readIndex = 0;
                }
            }
            if (count > 0 && lastTile != -1) {
                int const y = DAT_ViewportRenderState::instance.tileTranslationMatrix_YComponent[lastTile];
                int const x = lastTile - DAT_ViewportRenderState::instance.translationMatrix[y].addXgetTile;
                do {
                    int const unitID = MACRO_CALL_MEMBER(OpenSHC::Map::Units::UnitsState_Func::spawnUnit,
                        DAT_UnitsState::ptr)(playerID, displayColor, x * 8, y * 8, 8, unitType);
                    if (unitID != 0) {
                        MACRO_CALL_MEMBER(OpenSHC::Map::Units::TribesState_Func::addUnitToTribe, DAT_TribesState::ptr)(
                            unitID, tribeID);
                    }
                    count--;
                } while (count > 0);
            }
        }

    }
}
}
