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

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004A6940
        // FUNCTION: STRONGHOLDCRUSADER 0x004A67D0
        void PathFindingState::spawnUnitAndAddToTribe(
            int playerID, int displayColor, int count, UnitType unitType, int tribeID)
        {
            this->calculations++;
            int lastTile = -1;
            int pairIndex = 0;
            this->searchQueue.readIndex = 0;
            while (this->searchQueue.readIndex != this->searchQueue.writeIndex) {
                int const y = this->searchQueue.yQueue[this->searchQueue.readIndex];
                int const tile = this->searchQueue.tilesQueue[this->searchQueue.readIndex];
                int const x = tile - DAT_ViewportRenderState.translationMatrix[y].addXgetTile;
                if (DAT_TileMapState.CertainPathLayer[tile] != 100) {
                    lastTile = tile;
                    // 8 micro units per tile
                    int const unitID = DAT_UnitsState.spawnUnit(playerID, displayColor, x * 8, y * 8, 8, unitType);
                    if (unitID != 0) {
                        count--;
                        DAT_TribesState.addUnitToTribe(unitID, tribeID);
                    }
                    if (count <= 0) {
                        return;
                    }
                    this->budgetFloodFillOnCertainPathLayer(x, y, 10, 2);
                    DAT_GameState.mapAndTime.spacedSearchLocations[pairIndex].x = x;
                    DAT_GameState.mapAndTime.spacedSearchLocations[pairIndex].y = y;
                    pairIndex++;
                }
                if (pairIndex >= countof(DAT_GameState.mapAndTime.spacedSearchLocations)) {
                    break;
                }
                this->searchQueue.readIndex++;
                if (this->searchQueue.readIndex >= MC_MAP_TILES_COUNT) {
                    this->searchQueue.readIndex = 0;
                }
            }
            if (count > 0 && lastTile != -1) {
                int const y = DAT_ViewportRenderState.tileTranslationMatrix_YComponent[lastTile];
                int const x = lastTile - DAT_ViewportRenderState.translationMatrix[y].addXgetTile;
                for (; count > 0; count--) {
                    int const unitID = DAT_UnitsState.spawnUnit(playerID, displayColor, x * 8, y * 8, 8, unitType);
                    if (unitID != 0) {
                        DAT_TribesState.addUnitToTribe(unitID, tribeID);
                    }
                }
            }
        }

    }
}
}
